// ------------------------------------------------------------------------
// trainer_external.c  (You Are Empty Absolute Edition)
//
// External Win32 trainer: a plain-GUI process that pokes the game's cvar
// bus directly with ReadProcessMemory / WriteProcessMemory.  No ImGui, no
// OpenGL, no injection -- the classic GTA-trainer model.  It attaches to a
// running you_are_empty.exe (or launches one) and keeps a small control
// panel in sync with the engine's cvars.
//
// CVar node layout (ds2kernel CVar -- confirmed by disassembling
// set_value +0xAE80 / set_int +0xC4A0 / get_var +0x12AD0 and by
// hexdumping a live node):
//   +0x000  name    (inline char[128], NOT a pointer)
//   +0x080  valstr  (char[128], "%f" of the value)
//   +0x100  value    (int mirror  -- the SV "dbg_save_test" main-menu kick
//                     rule in sv_game FUN_1003D2D0 reads THIS one)
//   +0x104  value    (float       -- engine.get_var reads THIS one)
//   +0x108  min     +0x10c max    (float clamp bounds)
//   +0x110  flags   (word; bit1 = clamp, bit3 = readonly)
//   +0x114  next    (char*)
//
// The CVarManager singleton lives at ds2kernel.dll + 0x1271C8 (the
// +0x33DB0 getter just returns that static address), so an external
// process can walk the cvar list without calling into the game.
//
// The kick trick: the SV rule bounces the game to the main menu when the
// INT of dbg_save_test is > 0 (every 5 s: disconnect + smap).  We write
// ONLY the float (+0x104) and the valstr -- never the int -- so the
// trainer's god cheat never kicks, while engine.get_var (float) still sees
// the toggle.  startup_autorun.cmd keeps dbg_save_test = 0, so the boot
// kick is off too.
// ------------------------------------------------------------------------
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <psapi.h>

#define CVAR_NAME    0x000
#define CVAR_VALSTR  0x080
#define CVAR_INT     0x100
#define CVAR_FLOAT   0x104
#define CVAR_NEXT    0x114
#define MGR_OFFSET  0x1271C8

/* ---- cheat / option table (same cvar bus as trainer.lua) ----
   label  : checkbox text
   cvar   : engine cvar name on the bus
   on/off : float value written when the box is checked / unchecked
   kick   : 1 = write float+valstr only (the SV main-menu kick rule in
            sv_game FUN_1003D2D0 reads the INT mirror of dbg_save_test;
            writing int=1 there would bounce the player to the menu)     */
struct trainer_opt {
    const char* label;
    const char* cvar;
    float on;
    float off;
    int   kick;
};
static struct trainer_opt g_opts[8] = {
    { "God mode",       "dbg_save_test",                1.0f,     0.0f, 1 },
    { "Infinite ammo",  "dt_dist_scale",                1.0f,     0.0f, 0 },
    { "Easy kills",     "cm_of_write",                  1.0f,     0.0f, 0 },
    { "Speed x2",       "g_increased_molotov_distance", 1.0f,     0.0f, 0 },
    { "Sprint",         "g_sprinting_enabled",          1.0f,     0.0f, 0 },
    { "Freeze AI",      "ai_disable",                   1.0f,     0.0f, 0 },
    { "Wide FOV",       "ui_fov_multiplier",            1.3f,     1.0f, 0 },
    { "Low gravity",    "ph_gravity",                 -400.0f, -1050.0f, 0 },
};
static const char* CVAR_HP    = "msc_change";   /* published by trainer.lua */
static const char* CVAR_MAXHP = "env_change";
static const char* CVAR_GIVE  = "ui_reduced_camera_bob";  /* action: 1 -> 0 */
static const char* CVAR_KILL  = "rpl_write";               /* action: 1 -> 0 */

static HANDLE g_proc = 0;
static DWORD  g_pid  = 0;
static void*  g_mgr  = 0;
static HWND   g_game = 0;
static int    g_spawned = 0;
static int    g_attached = 0;

static HWND g_chk[8];
static HWND g_hp_text = 0;
static HWND g_status  = 0;
static HWND g_root    = 0;
static HINSTANCE g_inst = 0;

/* ------------------------------------------------------------------------
   memory access
   ------------------------------------------------------------------------ */
static int file_exists_a(const char* p)
{
    DWORD a = GetFileAttributesA(p);
    return (a != INVALID_FILE_ATTRIBUTES) && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static void mkdirs_a(const char* path)
{
    char buf[MAX_PATH];
    int i, n;
    strncpy(buf, path, MAX_PATH - 1);
    buf[MAX_PATH - 1] = 0;
    n = (int)strlen(buf);
    for (i = 0; i < n; i++) {
        if (buf[i] == '\\') {
            buf[i] = 0;
            CreateDirectoryA(buf, 0);
            buf[i] = '\\';
        }
    }
    CreateDirectoryA(buf, 0);
}

/* embedded payload (see trainer_external.rc): 101 = trainer.lua */
static int extract_res(int res_id, const char* dest)
{
    HRSRC r = FindResourceA(g_inst, MAKEINTRESOURCEA(res_id), RT_RCDATA);
    HGLOBAL h;
    const void* p;
    DWORD sz;
    FILE* f;
    if (!r) return 0;
    h = LoadResource(g_inst, r);
    if (!h) return 0;
    p = LockResource(h);
    sz = SizeofResource(g_inst, r);
    if (!p || !sz) return 0;
    f = fopen(dest, "wb");
    if (!f) return 0;
    fwrite(p, 1, sz, f);
    fclose(f);
    return 1;
}

static void game_dir(char* out, int n)
{
    char path[MAX_PATH];
    char* p;
    DWORD sz = MAX_PATH;
    out[0] = 0;
    if (!g_proc) return;
    if (!QueryFullProcessImageNameA(g_proc, 0, path, &sz)) return;
    p = strrchr(path, '\\');
    if (!p) return;
    {
        int k = (int)(p - path);
        if (k > n) k = n;
        memcpy(out, path, k);
        out[k] = 0;
    }
}

/* A vanilla copy of the game has no trainer glue: no trainer.lua in the
   script tree and no include line in scripts_you_are_empty.lua.  Without
   them every cheat that needs a class wrapper (god/ammo/easykill/speed/
   giveall/killall) is inert and nothing publishes health.  Heal it here,
   once, from the embedded copy, so any game folder works.  The game reads
   the scripts at session start, so patched copies take effect on the next
   level / session. */
static void self_heal(void)
{
    char dir[MAX_PATH];
    char p[MAX_PATH];
    static int done = 0;
    static char buf[65536];
    FILE* f;
    int sz;

    if (done) return;
    done = 1;
    game_dir(dir, (int)sizeof(dir) - 1);
    if (!dir[0]) return;

    sprintf(p, "%s\\gameres\\scripts\\you_are_empty\\trainer\\trainer.lua", dir);
    if (!file_exists_a(p)) {
        char d[MAX_PATH];
        sprintf(d, "%s\\gameres\\scripts\\you_are_empty\\trainer", dir);
        mkdirs_a(d);
        sprintf(p, "%s\\trainer.lua", d);
        extract_res(101, p);
    }

    sprintf(p, "%s\\gameres\\scripts\\you_are_empty\\scripts_you_are_empty.lua",
            dir);
    f = fopen(p, "rb");
    if (!f) return;
    sz = (int)fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    buf[sz] = 0;
    if (strstr(buf, "trainer\\\\trainer.lua")) return;   /* already patched */
    f = fopen(p, "ab");
    if (!f) return;
    fputs("\r\ninclude(\"trainer\\\\trainer.lua\");\r\n", f);
    fclose(f);
}

/* ------------------------------------------------------------------------
   memory access (rd / wr)
   ------------------------------------------------------------------------ */
static int rd(void* addr, void* buf, int sz)
{
    SIZE_T got = 0;
    if (!g_proc || !addr || sz <= 0) return 0;
    if (!ReadProcessMemory(g_proc, addr, buf, (SIZE_T)sz, &got)) return 0;
    return (int)got == sz;
}

static int wr(void* addr, const void* buf, int sz)
{
    SIZE_T put = 0;
    if (!g_proc || !addr || sz <= 0) return 0;
    if (!WriteProcessMemory(g_proc, addr, (void*)buf, (SIZE_T)sz, &put))
        return 0;
    return (int)put == sz;
}

/* ------------------------------------------------------------------------
   cvar bus (walk the linked list with caching -- nodes are permanent)
   ------------------------------------------------------------------------ */
#define CVAR_CACHE_MAX 24
static struct { const char* name; void* node; } g_cache[CVAR_CACHE_MAX];
static int g_cache_n = 0;

static void* cvar_find(const char* name)
{
    int i;
    void* head = 0;
    void* node;
    int steps = 0;

    for (i = 0; i < g_cache_n; i++)
        if (_stricmp(g_cache[i].name, name) == 0 && g_cache[i].node)
            return g_cache[i].node;

    if (!g_mgr) return 0;
    if (!rd((char*)g_mgr + 8, &head, 4)) return 0;   /* list head */
    node = head;
    while (node && steps < 4000) {
        char nm[80];
        if (rd(node, nm, sizeof(nm) - 1)) {
            nm[sizeof(nm) - 1] = 0;
            if (_stricmp(nm, name) == 0) {
                if (g_cache_n < CVAR_CACHE_MAX) {
                    g_cache[g_cache_n].name = name;
                    g_cache[g_cache_n].node = node;
                    g_cache_n++;
                }
                return node;
            }
        }
        {
            void* next = 0;
            if (!rd((char*)node + CVAR_NEXT, &next, 4)) break;
            node = next;
        }
        steps++;
    }
    return 0;
}

static float cvar_get(const char* name, float dflt)
{
    void* node = cvar_find(name);
    float v = dflt;
    if (node && rd((char*)node + CVAR_FLOAT, &v, 4)) return v;
    return dflt;
}

/* writes float + "%f" valstr; the int mirror too unless kick_safe
   (dbg_save_test's int is what the SV main-menu kick rule reads) */
static void cvar_set(const char* name, float v, int kick_safe)
{
    void* node = cvar_find(name);
    char s[48];
    int iv;
    if (!node) return;
    if (!kick_safe) {
        iv = (int)v;
        wr((char*)node + CVAR_INT, &iv, 4);
    }
    wr((char*)node + CVAR_FLOAT, &v, 4);
    sprintf(s, "%f", v);
    wr((char*)node + CVAR_VALSTR, s, (int)strlen(s) + 1);
}

/* ------------------------------------------------------------------------
   game discovery
   ------------------------------------------------------------------------ */
static DWORD find_game_pid(void)
{
    HANDLE snap;
    PROCESSENTRY32 pe;

    snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    pe.dwSize = sizeof(pe);
    if (Process32First(snap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, "you_are_empty.exe") == 0) {
                CloseHandle(snap);
                return pe.th32ProcessID;
            }
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    return 0;
}

static void* find_manager(void)
{
    HANDLE snap;
    MODULEENTRY32 me;

    if (!g_pid) return 0;
    snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE |
                                   TH32CS_SNAPMODULE32, g_pid);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    me.dwSize = sizeof(me);
    if (Module32First(snap, &me)) {
        do {
            if (_stricmp(me.szModule, "ds2kernel.dll") == 0) {
                void* base = (void*)me.modBaseAddr;
                CloseHandle(snap);
                return (char*)base + MGR_OFFSET;
            }
        } while (Module32Next(snap, &me));
    }
    CloseHandle(snap);
    return 0;
}

struct enum_ctx { DWORD pid; HWND best; LONG best_area; };

static BOOL CALLBACK enum_win_proc(HWND h, LPARAM lp)
{
    struct enum_ctx* c = (struct enum_ctx*)lp;
    DWORD wpid = 0;
    RECT  r;
    GetWindowThreadProcessId(h, &wpid);
    if (wpid != c->pid) return TRUE;
    if (!IsWindowVisible(h)) return TRUE;
    if (!GetWindowRect(h, &r)) return TRUE;
    {
        LONG area = (r.right - r.left) * (long)(r.bottom - r.top);
        if (area > c->best_area) { c->best_area = area; c->best = h; }
    }
    return TRUE;
}

static HWND find_game_window(DWORD pid)
{
    struct enum_ctx c;
    c.pid = pid; c.best = 0; c.best_area = 0;
    EnumWindows(enum_win_proc, (LPARAM)&c);
    return c.best;
}

/* ------------------------------------------------------------------------
   attach / detach
   ------------------------------------------------------------------------ */
static void set_status(const char* fmt, ...)
{
    char buf[128];
    va_list ap;
    va_start(ap, fmt);
    _vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
    buf[sizeof(buf) - 1] = 0;
    va_end(ap);
    if (g_status) SetWindowTextA(g_status, buf);
}

static void detach(void)
{
    if (g_proc) { CloseHandle(g_proc); g_proc = 0; }
    g_pid = 0;
    g_mgr = 0;
    g_game = 0;
    g_cache_n = 0;
    g_attached = 0;
}

static void ensure_attached(void)
{
    DWORD pid;
    int stage;

    if (g_attached && g_proc && g_game && IsWindow(g_game))
        return;                       /* happy path */

    detach();
    pid = find_game_pid();
    if (!pid) {
        g_spawned = 0;                /* game exited -> allow relaunch */
        stage = 0;
    } else {
        g_proc = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE |
                            PROCESS_QUERY_INFORMATION, FALSE, pid);
        if (!g_proc) {
            stage = 1;
        } else {
            g_pid = pid;
            g_mgr = find_manager();
            if (!g_mgr) {
                stage = 2;
            } else {
                g_game = find_game_window(pid);
                if (!g_game) {
                    stage = 3;
                } else {
                    g_attached = 1;
                    stage = 4;
                    self_heal();      /* vanilla copies get the glue here */
                }
            }
        }
    }

    switch (stage) {
    case 0: set_status("game not running"); break;
    case 1: set_status("open failed"); break;
    case 2: set_status("waiting for ds2kernel..."); break;
    case 3: set_status("waiting for game window..."); break;
    default: {
        char s[48];
        sprintf(s, "attached (pid %lu)", (unsigned long)pid);
        set_status(s);
        break;
    }
    }
}

/* command-line args (minus the program name) forwarded to the game */
static char g_extra[900] = "";

static void build_extra_args(LPSTR cmd)
{
    /* skip the program token, copy the rest verbatim */
    char* p = cmd;
    char* q;
    int n = 0;
    while (*p && *p != ' ' && n < (int)sizeof(g_extra) - 1) g_extra[n++] = *p++;
    while (*p == ' ' && n < (int)sizeof(g_extra) - 1) g_extra[n++] = *p++;
    q = p;
    while (*q && n < (int)sizeof(g_extra) - 1) g_extra[n++] = *q++;
    g_extra[n] = 0;
}

/* launch you_are_empty.exe next to this exe when nothing is running */
static void maybe_spawn_game(void)
{
    char self[MAX_PATH], dir[MAX_PATH], game[MAX_PATH];
    char cmdline[1024];
    int n;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    if (g_spawned || g_attached || g_proc) return;
    GetModuleFileNameA(0, self, MAX_PATH);
    {
        char* p = strrchr(self, '\\');
        if (p) { int k = (int)(p - self); memcpy(dir, self, k); dir[k] = 0; }
        else dir[0] = 0;
    }
    sprintf(game, "%s\\you_are_empty.exe", dir);
    n = sprintf(cmdline, "\"%s\"", game);
    if (g_extra[0]) {
        int m = sprintf(cmdline + n, " %s", g_extra);
        n += m;
    }
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    if (CreateProcessA(game, cmdline, 0, 0, FALSE, 0, 0, dir, &si, &pi)) {
        g_spawned = 1;
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        set_status("launching game...");
    } else {
        set_status("launch failed");
    }
}

/* ------------------------------------------------------------------------
   UI sync
   ------------------------------------------------------------------------ */
static void sync_ui(void)
{
    int i;
    float hp, mh;
    char buf[80];

    for (i = 0; i < 8; i++) {
        float v = cvar_get(g_opts[i].cvar, g_opts[i].off);
        /* checked when the live value is nearer its ON value */
        int want = ((v - g_opts[i].on) * (v - g_opts[i].on) <=
                    (v - g_opts[i].off) * (v - g_opts[i].off)) ? 1 : 0;
        int have = (int)SendMessageA(g_chk[i], BM_GETCHECK, 0, 0);
        if (want != have)
            SendMessageA(g_chk[i], BM_SETCHECK, want ? 1 : 0, 0);
    }

    hp = cvar_get(CVAR_HP, -1.0f);
    mh = cvar_get(CVAR_MAXHP, -1.0f);
    if (hp >= 0 && mh >= 0)
        sprintf(buf, "Health: %.0f / %.0f", hp, mh);
    else
        strcpy(buf, "Health: ?");
    SetWindowTextA(g_hp_text, buf);
}

/* keep the panel docked over the game window's client area */
static void sync_position(void)
{
    static DWORD last = 0;
    POINT o;
    RECT  r;
    if (!g_game || !g_root) return;
    if (GetTickCount() - last < 500) return;
    last = GetTickCount();
    o.x = 0; o.y = 0;
    ClientToScreen(g_game, &o);
    GetWindowRect(g_root, &r);
    if (r.left != o.x + 16 || r.top != o.y + 16)
        /* HWND_TOPMOST, not HWND_TOP: a plain SetWindowPos(…, 0, …)
           would demote the panel out of the topmost band and the game
           (which raises itself on level load) would eat the clicks */
        SetWindowPos(g_root, HWND_TOPMOST, o.x + 16, o.y + 16, 0, 0,
                     SWP_NOSIZE | SWP_NOACTIVATE);
}

/* ------------------------------------------------------------------------
   window
   ------------------------------------------------------------------------ */
static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_CREATE: {
        CREATESTRUCTA* cs = (CREATESTRUCTA*)l;
        int y = 12;
        int i;
        g_inst = (HINSTANCE)cs->hInstance;
        for (i = 0; i < 8; i++) {
            g_chk[i] = CreateWindowExA(0, "BUTTON", g_opts[i].label,
                WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                16, y, 268, 22, h, (HMENU)(INT_PTR)(100 + i), g_inst, 0);
            y += 26;
        }
        y += 8;
        CreateWindowExA(0, "BUTTON", "Give all weapons",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            16, y, 150, 26, h, (HMENU)200, g_inst, 0);
        CreateWindowExA(0, "BUTTON", "Kill all",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            176, y, 108, 26, h, (HMENU)201, g_inst, 0);
        y += 38;
        g_hp_text = CreateWindowExA(0, "STATIC", "Health: ?",
            WS_CHILD | WS_VISIBLE, 16, y, 268, 20, h, 0, g_inst, 0);
        y += 24;
        g_status = CreateWindowExA(0, "STATIC", "Status: ...",
            WS_CHILD | WS_VISIBLE, 16, y, 268, 20, h, 0, g_inst, 0);
        y += 30;
        CreateWindowExA(0, "BUTTON", "Close",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            16, y, 100, 26, h, (HMENU)202, g_inst, 0);
        SetTimer(h, 1, 250, 0);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(w);
        if (id >= 100 && id < 108) {
            int i = id - 100;
            int checked = (int)SendMessageA(g_chk[i], BM_GETCHECK, 0, 0);
            cvar_set(g_opts[i].cvar,
                     checked ? g_opts[i].on : g_opts[i].off,
                     g_opts[i].kick);
            return 0;
        }
        if (id == 200) { cvar_set(CVAR_GIVE, 1.0f, 0); return 0; }
        if (id == 201) { cvar_set(CVAR_KILL, 1.0f, 0); return 0; }
        if (id == 202) { DestroyWindow(h); return 0; }
        break;
    }
    case WM_TIMER:
        ensure_attached();
        if (g_attached) {
            sync_ui();
            sync_position();
        } else {
            maybe_spawn_game();
        }
        return 0;
    case WM_CLOSE:
        DestroyWindow(h);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(h, msg, w, l);
}

int WINAPI WinMain(HINSTANCE inst, HINSTANCE, LPSTR cmd, int)
{
    WNDCLASSA wc;
    HWND h;
    MSG msg;

    g_inst = inst;
    if (cmd)
        build_extra_args(cmd);
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = wndproc;
    wc.hInstance      = inst;
    wc.lpszClassName  = "YaETrainerExt";
    wc.hCursor        = LoadCursor(0, IDC_ARROW);
    if (!RegisterClassA(&wc))
        return 1;

    h = CreateWindowExA(0, "YaETrainerExt", "You Are Empty Trainer",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        60, 60, 300, 490, 0, 0, inst, 0);
    if (!h) return 1;
    g_root = h;
    /* keep the panel above the game window: the game raises itself on
       level load / activation, which would otherwise swallow the clicks */
    SetWindowLongA(h, GWL_EXSTYLE,
                   GetWindowLongA(h, GWL_EXSTYLE) | WS_EX_TOPMOST);
    SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    ShowWindow(h, SW_SHOW);
    UpdateWindow(h);

    /* initial attach attempt (before the first timer tick) */
    ensure_attached();
    if (!g_attached) maybe_spawn_game();

    for (;;) {
        if (!GetMessageA(&msg, 0, 0, 0)) break;
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return (int)msg.wParam;
}