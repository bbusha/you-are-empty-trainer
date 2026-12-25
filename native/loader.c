// ------------------------------------------------------------------------
// trainer_loader.c  (You Are Empty Absolute Edition)
//
// Launches you_are_empty.exe with the given arguments, injects
// trainer_overlay.dll (same directory as this exe) into it via
// VirtualAllocEx + CreateRemoteThread(LoadLibraryA), then waits for
// the game to exit.
//
//   trainer_loader.exe [-startmap med1] [extra args...]
// ------------------------------------------------------------------------
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <string>

static void dir_of(char* out, int out_sz, const char* self_path)
{
    int i;
    for (i = (int)strlen(self_path) - 1; i >= 0; i--) {
        if (self_path[i] == '\\' || self_path[i] == '/') {
            int n = i < out_sz - 1 ? i : out_sz - 1;
            memcpy(out, self_path, n);
            out[n] = 0;
            return;
        }
    }
    out[0] = 0;
}

int main(int argc, char** argv)
{
    char self[MAX_PATH];
    char dir[MAX_PATH];
    char game[MAX_PATH];
    char dll[MAX_PATH];
    char cmdline[2048];
    int  n;
    int  i;
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    LPVOID remote;
    HANDLE rthread;
    FILE* stepf = 0;

    GetModuleFileNameA(0, self, MAX_PATH);
    dir_of(dir, MAX_PATH, self);

    sprintf(game, "%s\\you_are_empty.exe", dir);
    sprintf(dll,  "%s\\trainer_overlay.dll", dir);

    /* build cmdline: "game.exe" arg1 arg2 ... */
    n = sprintf(cmdline, "\"%s\"", game);
    for (i = 1; i < argc; i++) {
        int m;
        if (n + (int)strlen(argv[i]) + 3 >= (int)sizeof(cmdline))
            break;
        m = sprintf(cmdline + n, " %s", argv[i]);
        n += m;
    }

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    /* step log (game root) */
    {
        char lbuf[MAX_PATH];
        char sbuf[MAX_PATH];
        char* lp;
        GetModuleFileNameA(0, lbuf, MAX_PATH);
        lp = strrchr(lbuf, '\\');
        if (lp) *lp = 0;
        sprintf(sbuf, "%s\\trainer_loader_steps.log", lbuf);
        stepf = fopen(sbuf, "w");
    }
#define STEP(s) do { if (stepf) { fprintf(stepf, "%s\n", s); fflush(stepf); } } while (0)
    STEP("start");

    if (!CreateProcessA(game, cmdline, 0, 0, FALSE, 0, 0, dir, &si, &pi)) {
        fprintf(stderr, "trainer_loader: CreateProcess failed (%lu)\n",
                GetLastError());
        STEP("CreateProcess FAILED");
        return 1;
    }
    STEP("CreateProcess ok");

    /* inject: write the dll path into the game process, then
     * run LoadLibraryA on a remote thread (its overlay thread waits
     * for ds2kernel.dll to appear before touching it) */
    remote = VirtualAllocEx(pi.hProcess, 0, MAX_PATH,
                           MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    STEP("VirtualAllocEx done");
    if (remote) {
        WriteProcessMemory(pi.hProcess, remote, dll,
                          (DWORD)strlen(dll) + 1, 0);
        STEP("WriteProcessMemory done");
        rthread = CreateRemoteThread(pi.hProcess, 0, 0,
                    (LPTHREAD_START_ROUTINE)GetProcAddress(
                        GetModuleHandleA("kernel32.dll"), "LoadLibraryA"),
                    remote, 0, 0);
        STEP("CreateRemoteThread done");
        if (rthread) {
            DWORD wr = WaitForSingleObject(rthread, 10000);
            fprintf(stderr, "rthread wait: %lu\n", wr);
            STEP(wr == WAIT_OBJECT_0 ? "remote LoadLibrary ok"
                                     : "remote LoadLibrary TIMEOUT");
            CloseHandle(rthread);
        } else {
            fprintf(stderr, "trainer_loader: CreateRemoteThread failed (%lu)\n",
                    GetLastError());
            STEP("CreateRemoteThread FAILED");
        }
        VirtualAllocEx(pi.hProcess, remote, MAX_PATH, MEM_RELEASE, 0);
    } else {
        fprintf(stderr, "trainer_loader: VirtualAllocEx failed (%lu)\n",
                GetLastError());
        STEP("VirtualAllocEx FAILED");
    }

    STEP("waiting for game");
    WaitForSingleObject(pi.hProcess, INFINITE);
    STEP("game exited");

    {
        DWORD code = 0;
        char lbuf[MAX_PATH];
        char* lp;
        FILE* lf;
        GetModuleFileNameA(0, lbuf, MAX_PATH);
        lp = strrchr(lbuf, '\\');
        if (lp) *lp = 0;
        GetExitCodeProcess(pi.hProcess, &code);
        if (stepf) {
            fprintf(stepf, "game exit code: 0x%08lX (%lu)\n",
                    (unsigned long)code, code);
            fclose(stepf);
        }
        lf = fopen((std::string(lbuf) + "\\trainer_loader.log").c_str(), "w");
        if (lf) {
            fprintf(lf, "game exit code: 0x%08lX (%lu)\n",
                    (unsigned long)code, code);
            fclose(lf);
        }
    }
    return 0;
}