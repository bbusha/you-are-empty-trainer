// ------------------------------------------------------------------------
// setup.c  (You Are Empty — external trainer installer)
//
// One-dialog Win32 installer: pick the game folder, press Install.  Copies
// the trainer panel exe into the game root, trainer.lua + docs into the
// game's script tree, drops a desktop shortcut ("launcher"), optionally
// launches the trainer.  Payload is embedded as RCDATA resources, so this
// exe is fully self-contained.
//
//   windres setup.rc setup.res
//   gcc -m32 -O2 -o YouAreEmptyTrainerSetup.exe setup.c setup.res \
//       -lshell32 -lole32
//
// Silent mode:  YouAreEmptyTrainerSetup.exe -silent
// ------------------------------------------------------------------------
#define WIN32_LEAN_AND_MEAN
#define INITGUID
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlguid.h>
#include <stdio.h>
#include <string.h>

/* payload: everything in the trainer folder, packed as RCDATA
   (ids match setup.rc).  rel = path inside the game root that the
   installer unpacks it to. */
static const struct { int id; const char* rel; } PAYLOAD[] = {
    { 101, "trainer_external.exe" },
    { 102, "gameres\\scripts\\you_are_empty\\trainer\\trainer.lua" },
    { 103, "gameres\\scripts\\you_are_empty\\trainer\\SHIP.md" },
    { 104, "gameres\\scripts\\you_are_empty\\trainer\\REFERENCE.md" },
    { 105, "gameres\\scripts\\you_are_empty\\trainer\\LUA.md" },
    { 106, "gameres\\scripts\\you_are_empty\\trainer\\INDEX.md" },
    { 107, "gameres\\scripts\\you_are_empty\\trainer\\README.md" },
    { 108, "gameres\\scripts\\you_are_empty\\trainer\\probe.lua" },
    { 109, "gameres\\scripts\\you_are_empty\\trainer\\native\\build.cmd" },
    { 110, "gameres\\scripts\\you_are_empty\\trainer\\native\\trainer_external.c" },
    { 111, "gameres\\scripts\\you_are_empty\\trainer\\native\\loader.c" },
    { 112, "gameres\\scripts\\you_are_empty\\trainer\\native\\overlay.cpp" },
    { 113, "gameres\\scripts\\you_are_empty\\trainer\\native\\trainer_loader.exe" },
    { 114, "gameres\\scripts\\you_are_empty\\trainer\\native\\trainer_overlay.dll" },
    { 115, "gameres\\scripts\\you_are_empty\\trainer\\native\\trainer_external.exe" },
    { 116, "gameres\\scripts\\you_are_empty\\trainer\\installer\\build_installer.cmd" },
    { 117, "gameres\\scripts\\you_are_empty\\trainer\\installer\\setup.c" },
    { 118, "gameres\\scripts\\you_are_empty\\trainer\\installer\\setup.rc" },
};
#define PAYLOAD_N ((int)(sizeof(PAYLOAD) / sizeof(PAYLOAD[0])))

static HINSTANCE g_inst;
static HWND g_edit, g_status, g_chk_desk, g_chk_launch;

static const char* DEFAULT_GAME =
    "C:\\Games\\AnkerGames\\Games\\You Are Empty  Absolute Edition-4025"
    "\\You Are Empty Absolute Edition";

/* ---------------------------------------------------------------- */
static int file_exists(const char* p)
{
    DWORD a = GetFileAttributesA(p);
    return (a != INVALID_FILE_ATTRIBUTES) && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

static void trim(char* s)
{
    int n = (int)strlen(s);
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\\')) s[--n] = 0;
}

static void mkdirs(const char* path)
{
    char buf[MAX_PATH];
    int i, n = 0;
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

static int extract(int res_id, const char* dest)
{
    HRSRC r;
    HGLOBAL h;
    const void* p;
    DWORD sz;
    FILE* f;
    r = FindResourceA(g_inst, MAKEINTRESOURCEA(res_id), RT_RCDATA);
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

static int make_shortcut(const char* lnk, const char* target,
                         const char* workdir, const char* desc)
{
    IShellLinkA* sl = 0;
    IPersistFile* pf = 0;
    int ok = 0;
    if (FAILED(CoCreateInstance(&CLSID_ShellLink, 0, CLSCTX_INPROC_SERVER,
                                &IID_IShellLinkA, (void**)&sl)))
        return 0;
    sl->lpVtbl->SetPath(sl, target);
    sl->lpVtbl->SetWorkingDirectory(sl, workdir);
    sl->lpVtbl->SetDescription(sl, desc);
    if (SUCCEEDED(sl->lpVtbl->QueryInterface(sl, &IID_IPersistFile,
                                             (void**)&pf))) {
        wchar_t w[MAX_PATH];
        MultiByteToWideChar(CP_ACP, 0, lnk, -1, w, MAX_PATH);
        ok = SUCCEEDED(pf->lpVtbl->Save(pf, w, FALSE));
        pf->lpVtbl->Release(pf);
    }
    sl->lpVtbl->Release(sl);
    return ok;
}

/* ---------------------------------------------------------------- */
static void set_status(const char* s)
{
    SetWindowTextA(g_status, s);
}

static void do_install(void)
{
    char game[MAX_PATH];
    char script_dir[MAX_PATH];
    char trainer_exe[MAX_PATH];
    char lnk[MAX_PATH];
    int n;

    GetWindowTextA(g_edit, game, MAX_PATH);
    trim(game);
    if (!game[0]) { set_status("pick the game folder first"); return; }
    {
        DWORD a = GetFileAttributesA(game);
        if (a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY)) {
            sprintf(lnk, "no such folder: %s", game);
            set_status(lnk);
            return;
        }
    }
    sprintf(script_dir, "%s\\gameres\\scripts\\you_are_empty\\trainer", game);
    sprintf(trainer_exe, "%s\\trainer_external.exe", game);
    sprintf(lnk, "%s\\you_are_empty.exe", game);
    if (!file_exists(lnk)) {
        set_status("you_are_empty.exe not found there - wrong folder?");
        return;
    }

    mkdirs(script_dir);
    n = 0;
    {
        int k;
        for (k = 0; k < PAYLOAD_N; k++) {
            char dest[MAX_PATH];
            char* p;
            sprintf(dest, "%s\\%s", game, PAYLOAD[k].rel);
            p = strrchr(dest, '\\');
            if (p) { *p = 0; mkdirs(dest); *p = '\\'; }
            if (extract(PAYLOAD[k].id, dest)) n++;
        }
    }
    if (!n) {
        set_status("install failed (no payload extracted)");
        return;
    }

    /* vanilla script tree: add the trainer include line if missing */
    {
        char sp[MAX_PATH];
        FILE* f;
        static char buf[65536];
        int sz;
        sprintf(sp, "%s\\gameres\\scripts\\you_are_empty"
                    "\\scripts_you_are_empty.lua", game);
        f = fopen(sp, "rb");
        if (f) {
            sz = (int)fread(buf, 1, sizeof(buf) - 1, f);
            fclose(f);
            buf[sz] = 0;
            if (!strstr(buf, "trainer\\\\trainer.lua")) {
                f = fopen(sp, "ab");
                if (f) {
                    fputs("\r\ninclude(\"trainer\\\\trainer.lua\");\r\n", f);
                    fclose(f);
                }
            }
        }
    }

    /* launcher: desktop shortcut (option) + a shortcut in the game root */
    {
        char desk[MAX_PATH];
        if ((int)SendMessageA(g_chk_desk, BM_GETCHECK, 0, 0) == BST_CHECKED &&
            SUCCEEDED(SHGetFolderPathA(0, CSIDL_DESKTOPDIRECTORY, 0, 0, desk))) {
            sprintf(lnk, "%s\\You Are Empty Trainer.lnk", desk);
            make_shortcut(lnk, trainer_exe, game,
                         "You Are Empty trainer (launches / attaches the game)");
        }
        sprintf(lnk, "%s\\Trainer.lnk", game);
        make_shortcut(lnk, trainer_exe, game,
                     "You Are Empty trainer (launches / attaches the game)");
    }

    {
        char s[128];
        sprintf(s, "installed %d files - double-click \"You Are Empty "
                   "Trainer\" to play", n);
        set_status(s);
    }

    if ((int)SendMessageA(g_chk_launch, BM_GETCHECK, 0, 0) == BST_CHECKED) {
        STARTUPINFOA si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        ZeroMemory(&pi, sizeof(pi));
        CreateProcessA(trainer_exe, trainer_exe, 0, 0, FALSE, 0, 0, game,
                       &si, &pi);
    }
}

/* ---------------------------------------------------------------- */
static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM w, LPARAM l)
{
    switch (msg) {
    case WM_CREATE: {
        CREATESTRUCTA* cs = (CREATESTRUCTA*)l;
        g_inst = (HINSTANCE)cs->hInstance;
        CreateWindowExA(0, "STATIC",
            "Install the You Are Empty trainer into the game folder:",
            WS_CHILD | WS_VISIBLE, 16, 14, 420, 18, h, 0, g_inst, 0);
        g_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", DEFAULT_GAME,
            WS_CHILD | WS_VISIBLE, 16, 36, 340, 24, h, (HMENU)10,
            g_inst, 0);
        CreateWindowExA(0, "BUTTON", "Browse...",
            WS_CHILD | WS_VISIBLE,
            366, 35, 78, 26, h, (HMENU)11, g_inst, 0);
        g_chk_desk = CreateWindowExA(0, "BUTTON",
            "Desktop shortcut (\"You Are Empty Trainer\")",
            WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
            16, 72, 420, 22, h, (HMENU)12, g_inst, 0);
        SendMessageA(g_chk_desk, BM_SETCHECK, BST_CHECKED, 0);
        g_chk_launch = CreateWindowExA(0, "BUTTON",
            "Launch the trainer after install",
            WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
            16, 96, 420, 22, h, (HMENU)13, g_inst, 0);
        SendMessageA(g_chk_launch, BM_SETCHECK, BST_CHECKED, 0);
        g_status = CreateWindowExA(0, "STATIC", "",
            WS_CHILD | WS_VISIBLE, 16, 126, 428, 18, h, 0, g_inst, 0);
        CreateWindowExA(0, "BUTTON", "Install",
            WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
            16, 150, 110, 30, h, (HMENU)14, g_inst, 0);
        CreateWindowExA(0, "BUTTON", "Close",
            WS_CHILD | WS_VISIBLE,
            326, 150, 110, 30, h, (HMENU)15, g_inst, 0);
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(w);
        if (id == 11) {                       /* Browse... */
            BROWSEINFOA bi;
            LPITEMIDLIST pidl;
            char path[MAX_PATH];
            memset(&bi, 0, sizeof(bi));
            bi.hwndOwner = h;
            bi.lpfn = 0;
            bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_STATUSTEXT;
            bi.pszDisplayName = path;
            pidl = SHBrowseForFolderA(&bi);
            if (pidl) {
                if (SHGetPathFromIDListA(pidl, path)) {
                    trim(path);
                    SetWindowTextA(g_edit, path);
                }
                CoTaskMemFree(pidl);
            }
            return 0;
        }
        if (id == 14) { do_install(); return 0; }
        if (id == 15) { DestroyWindow(h); return 0; }
        break;
    }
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
    CoInitialize(0);
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = wndproc;
    wc.hInstance      = inst;
    wc.lpszClassName  = "YaETrainerSetup";
    wc.hCursor        = LoadCursor(0, IDC_ARROW);
    if (!RegisterClassA(&wc))
        return 1;

    h = CreateWindowExA(0, "YaETrainerSetup", "You Are Empty Trainer Setup",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        0, 0, 470, 230, 0, 0, inst, 0);
    if (!h) return 1;
    ShowWindow(h, SW_SHOW);
    UpdateWindow(h);
    SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

    if (cmd && strstr(cmd, "-silent")) {
        /* silent: default folder, no dialog */
        g_edit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", DEFAULT_GAME,
            WS_CHILD, 0, 0, 10, 10, h, (HMENU)10, inst, 0);
        g_chk_desk = CreateWindowExA(0, "BUTTON", "",
            WS_CHILD | BS_AUTOCHECKBOX, 0, 0, 10, 10, h, (HMENU)12,
            inst, 0);
        SendMessageA(g_chk_desk, BM_SETCHECK, BST_CHECKED, 0);
        g_chk_launch = CreateWindowExA(0, "BUTTON", "",
            WS_CHILD | BS_AUTOCHECKBOX, 0, 0, 10, 10, h, (HMENU)13,
            inst, 0);
        g_status = CreateWindowExA(0, "STATIC", "",
            WS_CHILD, 0, 0, 10, 10, h, 0, inst, 0);
        do_install();
        return 0;
    }

    for (;;) {
        if (!GetMessageA(&msg, 0, 0, 0)) break;
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    CoUninitialize();
    return (int)msg.wParam;
}