// ------------------------------------------------------------------------
// trainer_overlay.cpp  (You Are Empty Absolute Edition)
// --
// Native Dear ImGui trainer overlay, injected into the game process by
// trainer_loader.exe.  The panel is a frameless topmost layered popup that
// tracks the game window's client area (docked top-left), presented with
// UpdateLayeredWindow from a SOFTWARE rasterizer of ImGui's draw data --
// no OpenGL at all (the game's NVIDIA driver crashed whenever the overlay
// created a second GL context).  Per-pixel alpha gives clean rounded edges
// over the game scene.  INSERT/DELETE hotkeys show/hide it; the game window
// keeps keyboard focus (WS_EX_NOACTIVATE) so gameplay never loses input.
// --
// BRIDGE = 100% NATIVE (no Lua calls from this thread -> no reentrancy
// races with the game's Lua states):
// --
//   ds2kernel.dll + 0x33db0 : CVarManager* __cdecl(void)   [singleton]
//       CVarManager: head = *(int**)(mgr + 8)
//       CVar nodes : name  = *(char**)(c + 0x0)
//                    next  = *(int *)(c + 0x114)
//                    value = *(float *)(c + 0x104)
//                    valstr=  char[128] at c + 0x80
//   ds2kernel.dll + 0xae80  : CVar::set_value(float) thiscall
// --
//   Cheat state channel = engine cvars (same bus the Lua trainer uses).
//   HP snapshot published by trainer.lua (CL on_update) into the two
//   unused float cvars msc_change / env_change.
// --
//   CL machine (for reference) = cl_game.dll + 0x11b10
//   SV machine (for reference) = sv_game.dll + 0x100ffb0
// ------------------------------------------------------------------------
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <string>
#include <math.h>
#include <psapi.h>
#include "imgui.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND, UINT, WPARAM, LPARAM);

typedef void* (*MgrGetterFn)(void);
typedef void  (__thiscall *SetFloatFn)(void*, float);  /* MSVC thiscall */

static MgrGetterFn g_mgr_getter = 0;
static SetFloatFn  g_set_float  = 0;
static void*       g_mgr         = 0;
static bool        g_bridge_ok   = false;

struct cheat_slot {
    const char* name;
    const char* cvar;
    bool       on;
};

static cheat_slot g_cheats[6] = {
    { "God mode",       "dbg_save_test",                    false },
    { "Infinite ammo",  "dt_dist_scale",                    false },
    { "Easy kills",      "cm_of_write",                      false },
    { "Speed x2",       "g_increased_molotov_distance",      false },
    { "CL text menu",   "dt_draw",                          false },
    { "Debug draw",     "anim_scene_record_mode",            false },
};

/* action cvars (transient 1 -> SV edge -> reset to 0) */
static const char* CVAR_GIVE = "ui_reduced_camera_bob";
static const char* CVAR_KILL = "rpl_write";
/* hp display cvars published by trainer.lua */
static const char* CVAR_HP    = "msc_change";
static const char* CVAR_MAXHP = "env_change";

static char g_snap_hp[64]    = "?";
static char g_snap_level[64] = "?";
static bool g_pending_give = false;
static bool g_pending_kill = false;
static bool g_want_close  = false;

/* dirty-flag rendering: the overlay only redraws while something actually
 * changed (input event, cvar change, show/hide).  While idle its cost is one
 * Sleep; all GL calls are gone entirely (software rasterizer +
 * UpdateLayeredWindow), so the overlay cannot race the NVIDIA driver. */
static DWORD g_dirty_until = 0;
static void mark_dirty(DWORD ms) { g_dirty_until = GetTickCount() + ms; }

static HWND g_hwnd = 0;
static HWND g_game = 0;        /* the game window we dock into */
static bool g_embedded = false;

/* debug log next to the game exe (game root) */
static FILE* g_log = 0;
static void dbg_log(const char* fmt, ...)
{
    va_list ap;
    if (!g_log) {
        char self[MAX_PATH];
        char* p;
        GetModuleFileNameA(0, self, MAX_PATH);
        p = strrchr(self, '\\');
        if (p) *p = 0;
        g_log = fopen((std::string(self) + "\\trainer_overlay.log").c_str(), "w");
        if (!g_log) return;
    }
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    fputc('\n', g_log);
    fflush(g_log);
    va_end(ap);
}

/* stage breadcrumb + crash dump (any thread's unhandled exception) */
static const char* g_stage = "init";

/* stage breadcrumb: logs once per stage so the last logged line marks the
 * exact crash site in trainer_overlay.log */
static void set_stage(const char* s)
{
    if (g_stage != s) {
        g_stage = s;
        dbg_log("stage: %s", s);
    }
}

/* previous top-level filter (the exe's own dump writer, FUN_0044ff20, when
 * it was installed before us). Chained at the end so a crash always yields
 * BOTH trainer_overlay_crash.log AND the exe's yae_crash_*.dmp, whichever
 * filter won the SetUnhandledExceptionFilter race. */
static LPTOP_LEVEL_EXCEPTION_FILTER g_prev_filter = 0;

static void dump_module_map(void);

/* VirtualQuery one address: region base/size/protect/type/allocation-base */
static void log_region(FILE* f, const char* label, void* addr)
{
    MEMORY_BASIC_INFORMATION mbi;
    char aname[MAX_PATH] = "?";
    HMODULE am = 0;
    if (!VirtualQuery(addr, &mbi, sizeof(mbi))) {
        fprintf(f, "%s: %p VirtualQuery failed (%lu)\n",
                label, addr, GetLastError());
        return;
    }
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            (LPCSTR)mbi.AllocationBase, &am)) {
        GetModuleFileNameA(am, aname, MAX_PATH);
        char* q = strrchr(aname, '\\');
        if (q) strcpy(aname, q + 1);
    }
    fprintf(f, "%s: %p region %p+%X prot=%X type=%X allocbase=%s\n",
            label, addr, mbi.BaseAddress, mbi.RegionSize,
            (unsigned)mbi.Protect, (unsigned)mbi.Type, aname);
}

static LONG WINAPI crash_filter(EXCEPTION_POINTERS* ep)
{
    char self[MAX_PATH];
    char* p;
    FILE* f;
    HMODULE fm = 0;
    char fmname[MAX_PATH] = "?";
    DWORD tid = GetCurrentThreadId();
    dump_module_map();   /* refresh the module map at crash time */
    GetModuleFileNameA(0, self, MAX_PATH);
    p = strrchr(self, '\\');
    if (p) *p = 0;
    f = fopen((std::string(self) + "\\trainer_overlay_crash.log").c_str(), "w");
    if (f) {
        char mself[MAX_PATH];
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                (LPCSTR)ep->ExceptionRecord->ExceptionAddress, &fm)) {
            GetModuleFileNameA(fm, mself, MAX_PATH);
            p = strrchr(mself, '\\');
            if (p) strcpy(fmname, p + 1);
        }
        fprintf(f, "stage: %s\n", g_stage);
        fprintf(f, "thread: %lu\n", tid);
        fprintf(f, "code: 0x%08lX addr: %p\n",
                (unsigned long)ep->ExceptionRecord->ExceptionCode,
                ep->ExceptionRecord->ExceptionAddress);
        fprintf(f, "module: %s + 0x%lX\n", fmname,
                (unsigned long)((char*)ep->ExceptionRecord->ExceptionAddress -
                                (char*)fm));
        {
            CONTEXT* cx = ep->ContextRecord;
            fprintf(f, "eip: %p esp: %p ebp: %p\n",
                    cx->Eip, cx->Esp, cx->Ebp);
            fprintf(f, "eax: %p ebx: %p ecx: %p edx: %p\n",
                    cx->Eax, cx->Ebx, cx->Ecx, cx->Edx);
            fprintf(f, "esi: %p edi: %p\ncs: %04X eflags: %08X\n",
                    cx->Esi, cx->Edi, cx->SegCs, cx->EFlags);
            /* first bytes at the fault address (if readable) */
            unsigned char* ip = (unsigned char*)ep->ExceptionRecord->ExceptionAddress;
            fprintf(f, "ip bytes:");
            for (int k = 0; k < 12; k++)
                fprintf(f, " %02X", ip[k]);
            fprintf(f, "\n");
            /* first 16 stack dwords */
            fprintf(f, "stack:");
            for (int k = 0; k < 16; k++)
                fprintf(f, " %08X", ((unsigned int*)cx->Esp)[k]);
            fprintf(f, "\n");
            /* where do the interesting addresses live? (module or heap gap) */
            log_region(f, "region-eip", ep->ExceptionRecord->ExceptionAddress);
            log_region(f, "region-ebx", (void*)(uintptr_t)cx->Ebx);
            log_region(f, "region-eax", (void*)(uintptr_t)cx->Eax);
            log_region(f, "region-stack0", (void*)cx->Esp);
        }
        fprintf(f, "prev-filter: %p\n", (void*)g_prev_filter);
        fclose(f);
    }
    /* chain to the exe's own handler so yae_crash_*.dmp still gets written */
    if (g_prev_filter)
        return g_prev_filter(ep);
    return EXCEPTION_EXECUTE_HANDLER;
}

// ------------------------------------------------------------------------
// one-shot module map: base+size+name for every module in the process, so
// crash addresses in the "gap" between modules can be attributed definitively
// ------------------------------------------------------------------------
static void dump_module_map(void)
{
    HANDLE hProc = GetCurrentProcess();
    HMODULE mods[512];
    DWORD cb = 0, i;
    FILE* f;
    char self[MAX_PATH];
    char* p;
    if (!EnumProcessModulesEx(hProc, mods, sizeof(mods), &cb,
            LIST_MODULES_ALL))
        return;
    GetModuleFileNameA(0, self, MAX_PATH);
    p = strrchr(self, '\\');
    if (p) *p = 0;
    f = fopen((std::string(self) + "\\trainer_overlay_modules.log").c_str(), "w");
    if (!f) return;
    for (i = 0; i < cb / sizeof(HMODULE); i++) {
        char name[MAX_PATH];
        MODULEINFO mi;
        GetModuleBaseNameA(hProc, mods[i], name, MAX_PATH);
        if (!GetModuleInformation(hProc, mods[i], &mi, sizeof(mi)))
            ZeroMemory(&mi, sizeof(mi));
        fprintf(f, "mod: %p + %X  %s\n", mods[i],
                (unsigned)mi.SizeOfImage, name);
    }
    fclose(f);
}

// ------------------------------------------------------------------------
// native cvar access
//
// The game registers cvars lazily (module init + first SV tick), so the
// overlay thread can walk the list WHILE the game thread extends it.
// Guard with SEH + cache found nodes (cvar objects are permanent).
// ------------------------------------------------------------------------
#define CVAR_CACHE_MAX 16

struct cvar_entry {
    const char* name;
    void*       node;
};

static cvar_entry g_cache[CVAR_CACHE_MAX];
static int         g_cache_n = 0;
static DWORD       g_last_walk = 0;
static void*       g_walk_result = 0;
static const char* g_walk_name = 0;
static bool        g_trace = true;
static int         g_walks = 0;

static void* cvar_walk(const char* name)
{
    void* result = 0;
    char* node;
    int steps = 0;
    bool trace;
    if (!g_mgr) return 0;
    trace = g_trace && (++g_walks <= 60);
    node = *(char**)((char*)g_mgr + 8);
    while (node) {
        /* guard: a torn/garbage next pointer must not kill us */
        unsigned u = (unsigned)(size_t)node;
        char* next;
        if (u < 0x10000 || u >= 0x7FFF0000 || (u & 3) != 0) {
            if (trace) dbg_log("walk: BAD node %p (step %d)", node, steps);
            break;
        }
        if (trace && steps < 40) {
            char hx[96];
            int k;
            for (k = 0; k < 32; k++)
                sprintf(hx + k * 3, "%02X ", (unsigned char)node[k]);
            dbg_log("walk: node %p bytes[0..32]: %s | name '%s' "
                    "val '%s' f104=%f flags=%02X",
                    node, hx, node, node + 0x80,
                    *(float*)(node + 0x104),
                    (unsigned char)node[0x110]);
        }
        if (_stricmp(node, name) == 0) {
            result = node;
            break;
        }
        next = *(char**)(node + 0x114);
        node = next;
        steps++;
        if (steps > 4000) {
            if (trace) dbg_log("walk: STEP LIMIT");
            break;
        }
    }
    if (trace && steps > 40)
        dbg_log("walk: %s -> %s (steps %d)", name,
                result ? "found" : "NOT FOUND", steps);
    return result;
}

static void* cvar_find(const char* name)
{
    int i;
    DWORD now;
    /* cached hit? */
    for (i = 0; i < g_cache_n; i++) {
        if (_stricmp(g_cache[i].name, name) == 0 && g_cache[i].node)
            return g_cache[i].node;
    }
    /* throttle the walk to ~3 Hz; re-walk until found */
    now = GetTickCount();
    if (g_walk_name && _stricmp(g_walk_name, name) == 0) {
        if (now - g_last_walk > 333) {
            g_last_walk = now;
            g_walk_result = cvar_walk(name);
        }
    } else {
        g_last_walk = now;
        g_walk_name = name;
        g_walk_result = cvar_walk(name);
    }
    if (g_walk_result && g_cache_n < CVAR_CACHE_MAX) {
        g_cache[g_cache_n].name = name;
        g_cache[g_cache_n].node = g_walk_result;
        g_cache_n++;
    }
    return g_walk_result;
}

static float cvar_get(const char* name, float dflt)
{
    void* c = cvar_find(name);
    if (!c) return dflt;
    return *(float*)((char*)c + 0x104);
}

static void cvar_set(const char* name, float v)
{
    void* c = cvar_find(name);
    if (c && g_set_float)
        g_set_float(c, v);
}

// ------------------------------------------------------------------------
// module wait: the overlay thread may start before ds2kernel is mapped
// ------------------------------------------------------------------------
static bool resolve_bridge(void)
{
    HMODULE k;
    int spins = 0;
    for (;;) {
        k = GetModuleHandleA("ds2kernel.dll");
        if (k) break;
        if (++spins > 1200) return false;   /* 60 s */
        Sleep(50);
    }
    g_mgr_getter = (MgrGetterFn)((char*)k + 0x33db0);
    g_set_float  = (SetFloatFn)((char*)k + 0xae80);
    g_mgr       = g_mgr_getter ? g_mgr_getter() : 0;
    g_bridge_ok = (g_mgr != 0);
    return g_bridge_ok;
}

// ------------------------------------------------------------------------
// menu
// ------------------------------------------------------------------------
// ------------------------------------------------------------------------
// SOFTWARE PRESENTATION  (no OpenGL in the overlay at all)
//
// The game's NVIDIA driver crashes when a SECOND GL context (ours) does
// vertex/texture work, so we rasterize ImGui's draw data ourselves into a
// premultiplied-BGRA canvas and push it with UpdateLayeredWindow.  That gives
// per-pixel alpha (clean rounded edges, true transparency over the game) and
// keeps the overlay completely out of the GL driver.
// ------------------------------------------------------------------------
static uint32_t* g_sw_buf  = 0;   // W*H premultiplied BGRA
static int       g_sw_w    = 0;
static int       g_sw_h    = 0;
static uint8_t*  g_atlas  = 0;   // font atlas RGBA32
static int       g_atlas_w = 0;
static int       g_atlas_h = 0;
static HDC       g_sw_memdc = 0;
static HBITMAP   g_sw_dib   = 0;
static uint32_t* g_sw_dibbits = 0;
static HDC       g_sw_screendc = 0;

static void sw_alloc_canvas(int w, int h)
{
    if (g_sw_buf && g_sw_w == w && g_sw_h == h) return;
    if (g_sw_memdc) { DeleteDC(g_sw_memdc); g_sw_memdc = 0; }
    if (g_sw_dib)   { DeleteObject(g_sw_dib); g_sw_dib = 0; }
    free(g_sw_buf);
    g_sw_buf = (uint32_t*)calloc((size_t)w * h, sizeof(uint32_t));
    g_sw_w = w; g_sw_h = h;
    BITMAPINFO bi;
    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize     = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth    = w;
    bi.bmiHeader.biHeight   = -h;          /* top-down */
    bi.bmiHeader.biPlanes  = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    g_sw_memdc = CreateCompatibleDC(0);
    g_sw_dib   = CreateDIBSection(g_sw_memdc, &bi, DIB_RGB_COLORS,
                                  (void**)&g_sw_dibbits, 0, 0);
    SelectObject(g_sw_memdc, g_sw_dib);
    if (!g_sw_screendc) g_sw_screendc = GetDC(0);
}

/* src-over blend, both sides premultiplied */
static inline void sw_blend(uint32_t* dst, uint32_t sr, uint32_t sg,
                            uint32_t sb, uint32_t sa)
{
    uint32_t d  = *dst;
    uint32_t da = (d >> 24) & 0xFF;
    uint32_t ia = 255 - sa;
    uint32_t oa = sa + (da * ia) / 255;
    uint32_t or_ = sr + (((d >> 16) & 0xFF) * ia) / 255;
    uint32_t og = sg + (((d >> 8)  & 0xFF) * ia) / 255;
    uint32_t ob = sb + ((d & 0xFF)        * ia) / 255;
    *dst = (oa << 24) | (or_ << 16) | (og << 8) | ob;
}

static void tri(ImDrawVert& a, ImDrawVert& b, ImDrawVert& c,
                bool textured, int clipx0, int clipy0, int clipx1, int clipy1)
{
    float ax = a.pos.x, ay = a.pos.y;
    float area = (b.pos.x - ax) * (c.pos.y - ay) - (c.pos.x - ax) * (b.pos.y - ay);
    if (area > -0.0001f && area < 0.0001f) return;
    float inv = 1.0f / area;
    int x0 = (int)floor(fmin(ax, fmin(b.pos.x, c.pos.x)));
    int y0 = (int)floor(fmin(ay, fmin(b.pos.y, c.pos.y)));
    int x1 = (int)ceil (fmax(ax, fmax(b.pos.x, c.pos.x)));
    int y1 = (int)ceil (fmax(ay, fmax(b.pos.y, c.pos.y)));
    if (x0 < clipx0) x0 = clipx0; if (y0 < clipy0) y0 = clipy0;
    if (x1 > clipx1) x1 = clipx1; if (y1 > clipy1) y1 = clipy1;
    if (x0 >= x1 || y0 >= y1) return;

    float ar = (float)((a.col >> 16) & 0xFF), ag = (float)((a.col >> 8) & 0xFF),
          ab = (float)(a.col & 0xFF),        aa = (float)((a.col >> 24) & 0xFF);
    float br = (float)((b.col >> 16) & 0xFF), bg = (float)((b.col >> 8) & 0xFF),
          bb = (float)(b.col & 0xFF),        ba = (float)((b.col >> 24) & 0xFF);
    float cr = (float)((c.col >> 16) & 0xFF), cg = (float)((c.col >> 8) & 0xFF),
          cb = (float)(c.col & 0xFF),        ca = (float)((c.col >> 24) & 0xFF);

    for (int y = y0; y < y1; y++) {
        float py = y + 0.5f;
        for (int x = x0; x < x1; x++) {
            float px = x + 0.5f;
            float w1 = ((b.pos.x - px) * (c.pos.y - py) - (c.pos.x - px) * (b.pos.y - py)) * inv;
            float w2 = ((c.pos.x - px) * (a.pos.y - py) - (a.pos.x - px) * (c.pos.y - py)) * inv;
            float w0 = 1.0f - w1 - w2;
            if (w0 < 0 || w1 < 0 || w2 < 0) continue;
            float r = w0 * ar + w1 * br + w2 * cr;
            float g = w0 * ag + w1 * bg + w2 * cg;
            float bl = w0 * ab + w1 * bb + w2 * cb;
            float al = w0 * aa + w1 * ba + w2 * ca;
            uint8_t cov = 255;
            if (textured && g_atlas) {
                float u = w0 * a.uv.x + w1 * b.uv.x + w2 * c.uv.x;
                float v = w0 * a.uv.y + w1 * b.uv.y + w2 * c.uv.y;
                int tu = (int)(u * g_atlas_w); if (tu < 0) tu = 0; if (tu >= g_atlas_w) tu = g_atlas_w - 1;
                int tv = (int)(v * g_atlas_h); if (tv < 0) tv = 0; if (tv >= g_atlas_h) tv = g_atlas_h - 1;
                cov = g_atlas[(tv * g_atlas_w + tu) * 4 + 3];
            }
            uint32_t sa = (uint32_t)(al * cov / 255.0f);
            if (sa == 0) continue;
            uint32_t sr = (uint32_t)(r * sa / 255.0f);
            uint32_t sg = (uint32_t)(g * sa / 255.0f);
            uint32_t sb = (uint32_t)(bl * sa / 255.0f);
            sw_blend(&g_sw_buf[y * g_sw_w + x], sr, sg, sb, sa);
        }
    }
}

static void sw_render(ImDrawData* dd)
{
    /* font atlas (built on demand) */
    if (!g_atlas) {
        ImGuiIO& io = ImGui::GetIO();
        io.Fonts->GetTexDataAsRGBA32(&g_atlas, &g_atlas_w, &g_atlas_h);
    }
    for (int x = 0; x < g_sw_w * g_sw_h; x++) g_sw_buf[x] = 0;

    for (int n = 0; n < dd->CmdListsCount; n++) {
        ImDrawList* dl = dd->CmdLists[n];
        ImDrawVert* vtx = dl->VtxBuffer.Data;
        ImDrawIdx*  idx = dl->IdxBuffer.Data;
        for (int ci = 0; ci < dl->CmdBuffer.Size; ci++) {
            ImDrawCmd* pcmd = &dl->CmdBuffer[ci];
            if (pcmd->UserCallback) continue;
            int cx0 = (int)floor(pcmd->ClipRect.x);
            int cy0 = (int)floor(pcmd->ClipRect.y);
            int cx1 = (int)ceil (pcmd->ClipRect.z);
            int cy1 = (int)ceil (pcmd->ClipRect.w);
            if (cx0 < 0) cx0 = 0; if (cy0 < 0) cy0 = 0;
            if (cx1 > g_sw_w) cx1 = g_sw_w; if (cy1 > g_sw_h) cy1 = g_sw_h;
            if (cx0 >= cx1 || cy0 >= cy1) continue;
            bool textured = pcmd->GetTexID() != ImTextureID(0) && g_atlas != 0;
            for (int e = 0; e + 2 < pcmd->ElemCount; e += 3) {
                ImDrawIdx i0 = idx[pcmd->IdxOffset + e];
                ImDrawIdx i1 = idx[pcmd->IdxOffset + e + 1];
                ImDrawIdx i2 = idx[pcmd->IdxOffset + e + 2];
                tri(vtx[i0], vtx[i1], vtx[i2], textured, cx0, cy0, cx1, cy1);
            }
        }
    }
}

static void sw_present(HWND hwnd)
{
    POINT  zero = { 0, 0 };
    SIZE   sz   = { g_sw_w, g_sw_h };
    BLENDFUNCTION bf;
    bf.BlendOp    = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;
    memcpy(g_sw_dibbits, g_sw_buf, (size_t)g_sw_w * g_sw_h * sizeof(uint32_t));
    UpdateLayeredWindow(hwnd, g_sw_screendc, &zero, &sz,
                       g_sw_memdc, &zero, 0, &bf, ULW_ALPHA);
}

// ------------------------------------------------------------------------
static void build_menu(void)
{
    RECT rc;
    float w, h;
    GetClientRect(g_hwnd, &rc);
    w = (float)(rc.right - rc.left);
    h = (float)(rc.bottom - rc.top);

    /* the ImGui window fills the whole panel (no dead margins / edge
     * garbage); the popup itself is exactly panel-sized */
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(w, h), ImGuiCond_Always);
    ImGui::Begin("TRAINER", 0,
        ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    ImGui::Text("You Are Empty - trainer");
    ImGui::Separator();

    for (int i = 0; i < 6; i++) {
        bool v = g_cheats[i].on;
        if (ImGui::Checkbox(g_cheats[i].name, &v)) {
            g_cheats[i].on = v;
            cvar_set(g_cheats[i].cvar, v ? 1.0f : 0.0f);
        }
    }

    ImGui::Separator();
    if (ImGui::Button("Give all weapons")) g_pending_give = true;
    ImGui::SameLine();
    if (ImGui::Button("Kill all")) g_pending_kill = true;

    ImGui::Separator();
    ImGui::Text("bridge   : %s", g_bridge_ok ? "ok" : "waiting");
    ImGui::Text("health   : %s", g_snap_hp);
    ImGui::Text("cvars    : god=%d ammo=%d easy=%d",
        (int)cvar_get("dbg_save_test", -1),
        (int)cvar_get("dt_dist_scale", -1),
        (int)cvar_get("cm_of_write", -1));
    ImGui::Text("INSERT   : show/hide menu");
    if (ImGui::Button("Close")) g_want_close = true;

    ImGui::End();

    if (g_pending_give) {
        g_pending_give = false;
        cvar_set(CVAR_GIVE, 1.0f);
    }
    if (g_pending_kill) {
        g_pending_kill = false;
        cvar_set(CVAR_KILL, 1.0f);
    }
}

// ------------------------------------------------------------------------
// window proc
// ------------------------------------------------------------------------
static LRESULT CALLBACK overlay_proc(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    /* any input wakes the renderer for a short while */
    switch (msg) {
    case WM_MOUSEMOVE: case WM_LBUTTONDOWN: case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN: case WM_MOUSEWHEEL: case WM_HOTKEY:
    case WM_KEYDOWN: case WM_CHAR:
        mark_dirty(400);
        break;
    default: break;
    }
    if (ImGui_ImplWin32_WndProcHandler(h, msg, w, l))
        return true;
    if (msg == WM_HOTKEY && ((int)w == 1 || (int)w == 2)) {
        ShowWindow(h, IsWindowVisible(h) ? SW_HIDE : SW_SHOW);
        if (IsWindowVisible(h) && !g_embedded) SetForegroundWindow(h);
        return true;
    }
    if (msg == WM_ERASEBKGND) return 1;   /* GL covers everything */
    if (msg == WM_CLOSE) {
        PostQuitMessage(0);
        return true;
    }
    return DefWindowProcA(h, msg, w, l);
}

// ------------------------------------------------------------------------
// find the game window: the overlay runs INSIDE the game process, so the
// game window is simply the largest visible top-level window of this
// process (our own popup is excluded by class name).  Robust against any
// window title / class naming.
// ------------------------------------------------------------------------
struct enum_ctx { DWORD pid; HWND best; LONG best_area; };

static BOOL CALLBACK enum_win_proc(HWND h, LPARAM lp)
{
    enum_ctx* c = (enum_ctx*)lp;
    DWORD wpid = 0;
    char  cls[64];
    RECT  r;
    GetWindowThreadProcessId(h, &wpid);
    if (wpid != c->pid) return TRUE;
    if (!IsWindowVisible(h)) return TRUE;
    if (GetClassNameA(h, cls, 64) &&
        _stricmp(cls, "YaETrainerOverlay") == 0) return TRUE;  /* ours */
    if (!GetWindowRect(h, &r)) return TRUE;
    {
        LONG area = (r.right - r.left) * (long)(r.bottom - r.top);
        if (area > c->best_area) { c->best_area = area; c->best = h; }
    }
    return TRUE;
}

static HWND find_game_window(void)
{
    enum_ctx c;
    c.pid       = GetCurrentProcessId();
    c.best      = 0;
    c.best_area = 0;
    EnumWindows(enum_win_proc, (LPARAM)&c);
    return c.best;
}

// ------------------------------------------------------------------------
// main thread
// ------------------------------------------------------------------------
static DWORD WINAPI overlay_thread(LPVOID)
{
    bool was_visible = true;

    g_prev_filter = SetUnhandledExceptionFilter(crash_filter);
    dbg_log("overlay thread %lu started (prev-filter %p)",
            GetCurrentThreadId(), (void*)g_prev_filter);

    if (!resolve_bridge()) {
        /* kernel never showed up; keep window alive anyway */
        g_bridge_ok = false;
        dbg_log("resolve_bridge: FAILED");
    } else {
        dbg_log("resolve_bridge: ok (mgr=%p)", g_mgr);
    }
    set_stage("resolved");

    HINSTANCE inst = (HINSTANCE)GetModuleHandleA(0);
    WNDCLASSA wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = overlay_proc;
    wc.hInstance      = inst;
    wc.lpszClassName  = "YaETrainerOverlay";
    wc.hCursor        = LoadCursor(0, IDC_ARROW);
    if (!RegisterClassA(&wc))
        dbg_log("RegisterClassA failed (%lu)", GetLastError());

    /* find the game window (same process) and dock the panel inside its
     * client area; fall back to a standalone captioned window */
    g_game = 0;
    for (int i = 0; i < 240 && !g_game; i++) {
        g_game = find_game_window();
        if (!g_game) Sleep(250);
    }
    g_embedded = (g_game != 0);
    if (g_game) dbg_log("game window: %p (docking panel)", g_game);
    else        dbg_log("game window: NOT FOUND (standalone fallback)");

    int px = 20, py = 20;
    if (g_game) {
        POINT o;
        o.x = 0; o.y = 0;
        ClientToScreen(g_game, &o);
        px = o.x + 16;
        py = o.y + 16;
    }
    g_hwnd = CreateWindowExA(
        WS_EX_LAYERED | WS_EX_TOPMOST |
        (g_embedded ? (WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW) : 0),
        "YaETrainerOverlay", "Trainer",
        WS_POPUP | WS_VISIBLE,
        px, py, 360, 460, 0, 0, inst, 0);
    if (!g_hwnd) {
        dbg_log("CreateWindowExA FAILED (%lu)", GetLastError());
        return 1;
    }
    dbg_log("window created: %p (%s %dx%d @ %d,%d)", g_hwnd,
            g_embedded ? "embedded" : "standalone", 360, 460, px, py);
    set_stage("window");

    RegisterHotKey(g_hwnd, 1, 0, VK_INSERT);
    RegisterHotKey(g_hwnd, 2, 0, VK_DELETE);
    dbg_log("hotkeys registered (INSERT/DELETE)");

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = 0;
    {
        ImGuiStyle& st = ImGui::GetStyle();
        st.WindowRounding  = 10.0f;
        st.WindowPadding  = ImVec2(14, 14);
        st.FrameRounding  = 4.0f;
        st.FramePadding   = ImVec2(6, 3);
        st.ItemSpacing    = ImVec2(8, 6);
        st.WindowBorderSize = 1.0f;
        st.Colors[ImGuiCol_WindowBg] = ImVec4(0.07f, 0.08f, 0.10f, 0.93f);
        st.Colors[ImGuiCol_Border]   = ImVec4(0.40f, 0.50f, 0.65f, 0.60f);
        st.Colors[ImGuiCol_TitleBg]       = ImVec4(0.10f, 0.12f, 0.16f, 1.00f);
        st.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.12f, 0.15f, 0.20f, 1.00f);
    }
    ImGui_ImplWin32_Init(g_hwnd);
    dbg_log("win32 backend initialized");
    /* give our filter a head start for early-loop crashes (the exe installs
     * its own late in startup; the 300-frame beat re-asserts it afterwards) */
    {
        LPTOP_LEVEL_EXCEPTION_FILTER cur =
            SetUnhandledExceptionFilter(crash_filter);
        if (cur != crash_filter) g_prev_filter = cur;
    }

    MSG msg;
    int hp_tick = 0;
    int frame_beat = 0;
    bool first_frame = true;
    DWORD last_sync = 0;
    /* render the first frame unconditionally, then only while dirty */
    mark_dirty(1000);
    for (;;) {
        while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) goto done;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }

        bool vis = IsWindowVisible(g_hwnd);
        if (!vis) {
            was_visible = false;
            Sleep(60);
            continue;
        }
        if (!was_visible) was_visible = true;

        /* keep the panel docked over the game window's client area */
        if (GetTickCount() - last_sync > 250) {
            last_sync = GetTickCount();
            if (g_game && !IsWindow(g_game)) g_game = find_game_window();
            if (g_game) {
                POINT o;
                RECT  r;
                o.x = 0; o.y = 0;
                ClientToScreen(g_game, &o);
                GetWindowRect(g_hwnd, &r);
                if (r.left != o.x + 16 || r.top != o.y + 16)
                    SetWindowPos(g_hwnd, HWND_TOPMOST,
                                 o.x + 16, o.y + 16, 360, 460,
                                 SWP_NOACTIVATE);
            }
        }

        /* snapshot (~10 Hz) with change detection: only mark dirty when a
         * displayed value actually changed (hp string / cheat cvars) */
        set_stage("snapshot");
        if (++hp_tick >= 6) {
            hp_tick = 0;
            float hp  = cvar_get(CVAR_HP, -1.0f);
            float mh  = cvar_get(CVAR_MAXHP, -1.0f);
            char  nh[64];
            if (hp >= 0 && mh >= 0)
                sprintf(nh, "%.0f / %.0f", hp, mh);
            else
                strcpy(nh, "?");
            if (strcmp(nh, g_snap_hp) != 0) {
                strcpy(g_snap_hp, nh);
                mark_dirty(500);
            }
            /* sync checkbox states from cvars (authoritative) */
            for (int i = 0; i < 6; i++) {
                bool v = cvar_get(g_cheats[i].cvar, 0) != 0;
                if (v != g_cheats[i].on) {
                    g_cheats[i].on = v;
                    mark_dirty(500);
                }
            }
        }

        /* IDLE GATE: nothing changed -> stop re-rendering.  The overlay
         * makes ZERO GL calls now, so it cannot crash the NVIDIA driver;
         * while idle its whole cost is one Sleep. */
        if (GetTickCount() >= g_dirty_until && !first_frame) {
            Sleep(40);
            continue;
        }

        /* SOFTWARE RENDER: ImGui draw data -> software rasterizer ->
         * UpdateLayeredWindow (per-pixel alpha, no GL driver involvement) */
        {
            RECT rc;
            GetClientRect(g_hwnd, &rc);
            sw_alloc_canvas(rc.right - rc.left, rc.bottom - rc.top);
        }
        set_stage("canvas");

        ImGui_ImplWin32_NewFrame();
        set_stage("newframe");
        ImGui::NewFrame();
        set_stage("menu");
        build_menu();
        ImGui::Render();
        set_stage("render");
        sw_render(ImGui::GetDrawData());
        sw_present(g_hwnd);
        set_stage("present");
        if (first_frame) {
            first_frame = false;
            dbg_log("first frame rendered");
            dump_module_map();
            /* re-assert our filter now that the exe has installed its own
             * (the exe's SetUnhandledExceptionFilter runs late in startup and
             * would otherwise clobber ours). Capture it for chaining. */
            {
                LPTOP_LEVEL_EXCEPTION_FILTER cur =
                    SetUnhandledExceptionFilter(crash_filter);
                if (cur != crash_filter) {
                    g_prev_filter = cur;
                    dbg_log("filter re-asserted (prev %p)", (void*)cur);
                }
            }
        }
        if ((frame_beat++ % 300) == 299) {
            dbg_log("alive: frame %d", frame_beat);
            /* keep our filter on top if the exe re-installed its own */
            {
                LPTOP_LEVEL_EXCEPTION_FILTER cur =
                    SetUnhandledExceptionFilter(crash_filter);
                if (cur != crash_filter && cur != g_prev_filter)
                    g_prev_filter = cur;
            }
        }
        if (g_want_close) { g_want_close = false; PostQuitMessage(0); }
        Sleep(10);
    }
done:
    dbg_log("overlay thread done");
    UnregisterHotKey(g_hwnd, 1);
    UnregisterHotKey(g_hwnd, 2);
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    DestroyWindow(g_hwnd);
    return 0;
}

// ------------------------------------------------------------------------
BOOL APIENTRY DllMain(HINSTANCE h, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        CreateThread(0, 0, overlay_thread, 0, 0, 0);
    }
    return true;
}