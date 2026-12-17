// Virtual Specs - process watcher shared by the 64-bit app and the 32-bit helper.
// Polls for newly started processes of the SAME bitness as the watcher and loads the matching hook DLL into them
// (CreateRemoteThread + LoadLibraryW). Catches console/background programs and 32-bit programs that the
// window-message hook never reaches. Only acts while Virtual Specs is ON.
#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include "shared.h"

static const wchar_t *kWatchSkip[] = {
    L"explorer.exe", L"dwm.exe", L"winlogon.exe", L"wininit.exe", L"csrss.exe", L"services.exe", L"lsass.exe",
    L"smss.exe", L"svchost.exe", L"fontdrvhost.exe", L"sihost.exe", L"ctfmon.exe", L"taskmgr.exe", L"taskhostw.exe",
    L"conhost.exe", L"RuntimeBroker.exe", L"ShellExperienceHost.exe", L"ShellHost.exe", L"StartMenuExperienceHost.exe",
    L"SearchHost.exe", L"SearchApp.exe", L"TextInputHost.exe", L"ApplicationFrameHost.exe", L"SystemSettings.exe",
    L"LockApp.exe", L"dllhost.exe", L"spoolsv.exe", L"audiodg.exe", L"VirtualSpecs.exe", L"VirtualSpecsHelper32.exe",
    L"MsMpEng.exe", L"NisSrv.exe", L"SecurityHealthService.exe", L"SearchIndexer.exe", L"WmiPrvSE.exe", L"System", NULL
};
static int watch_skip(const wchar_t *exe) {
    for (int i = 0; kWatchSkip[i]; i++) if (!lstrcmpiW(exe, kWatchSkip[i])) return 1;
    return 0;
}
#define WATCH_MAXPID 65536
static void inject_pid(DWORD pid, const wchar_t *dllpath) {
    HANDLE p = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ, FALSE, pid);
    if (!p) return;
    BOOL wow = FALSE, selfwow = FALSE;
    IsWow64Process(p, &wow); IsWow64Process(GetCurrentProcess(), &selfwow);
    if (wow == selfwow) {                      // same bitness as this watcher (a 32-bit OS always matches)
        SIZE_T bytes = (lstrlenW(dllpath) + 1) * sizeof(wchar_t);
        LPVOID mem = VirtualAllocEx(p, NULL, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (mem) {
            FARPROC ll = GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW");
            HANDLE t = (ll && WriteProcessMemory(p, mem, dllpath, bytes, NULL))
                     ? CreateRemoteThread(p, NULL, 0, (LPTHREAD_START_ROUTINE)ll, mem, 0, NULL) : NULL;
            if (t) CloseHandle(t); else VirtualFreeEx(p, mem, 0, MEM_RELEASE);
        }
    }
    CloseHandle(p);
}
// loops forever; stop by terminating the process/thread
static void watch_loop(VS_STATE *st, const wchar_t *dllpath) {
    static unsigned char seen[WATCH_MAXPID / 4];            // pid is a multiple of 4
    #define SEEN(pid) seen[((pid) / 4) >> 3] & (1 << (((pid) / 4) & 7))
    #define MARK(pid) seen[((pid) / 4) >> 3] |= (1 << (((pid) / 4) & 7))
    int first = 1;
    for (;; Sleep(10)) {
        HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) continue;
        PROCESSENTRY32W e; e.dwSize = sizeof e;
        static unsigned char live[WATCH_MAXPID / 4]; ZeroMemory(live, sizeof live);
        if (Process32FirstW(snap, &e)) do {
            DWORD pid = e.th32ProcessID; if (pid == 0 || pid >= WATCH_MAXPID) continue;
            live[(pid / 4) >> 3] |= (1 << ((pid / 4) & 7));
            if (SEEN(pid)) continue;
            MARK(pid);
            if (first || !st->enabled || pid == GetCurrentProcessId() || watch_skip(e.szExeFile)) continue;
            inject_pid(pid, dllpath);
        } while (Process32NextW(snap, &e));
        CloseHandle(snap);
        for (unsigned i = 0; i < sizeof seen; i++) seen[i] &= live[i];   // forget exited pids so reuse is seen as new
        first = 0;
    }
}
