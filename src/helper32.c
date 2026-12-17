// Virtual Specs - 32-bit helper. Installs the window-message hook for 32-bit programs and watches for new 32-bit
// processes (installers such as NSIS/Inno are usually 32-bit). Started by VirtualSpecs.exe; exits when it exits.
#include "inject.h"
typedef BOOL (*Inst_t)(void);
static VS_STATE *g_st; static wchar_t g_dll[MAX_PATH];
static DWORD WINAPI watch_thread(LPVOID p) { (void)p; watch_loop(g_st, g_dll); return 0; }
int WINAPI WinMain(HINSTANCE h, HINSTANCE hp, LPSTR cmd, int show) {
    (void)h; (void)hp; (void)show;
    DWORD ppid = (DWORD)atoi(cmd);
    HANDLE parent = ppid ? OpenProcess(SYNCHRONIZE, FALSE, ppid) : NULL;
    HANDLE m = OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, VS_MAPPING_NAME);
    if (!m) return 1;
    g_st = (VS_STATE *)MapViewOfFile(m, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(VS_STATE));
    if (!g_st) return 1;
    GetModuleFileNameW(NULL, g_dll, MAX_PATH);
    wchar_t *s = wcsrchr(g_dll, L'\\'); if (s) *s = 0;
    lstrcatW(g_dll, L"\\VirtualSpecsHook32.dll");
    HMODULE d = LoadLibraryW(g_dll);
    Inst_t inst = d ? (Inst_t)GetProcAddress(d, "VsInstallHook") : NULL;
    if (inst) inst();
    CreateThread(NULL, 0, watch_thread, NULL, 0, NULL);
    for (;;) {                                  // keep a message pump alive for the hook; quit with the parent app
        MSG msg;
        DWORD r = MsgWaitForMultipleObjects(parent ? 1 : 0, parent ? &parent : NULL, FALSE, 500, QS_ALLINPUT);
        if (parent && r == WAIT_OBJECT_0) break;
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    }
    return 0;
}
