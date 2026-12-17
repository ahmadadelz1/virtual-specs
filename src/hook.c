// Virtual Specs - hook DLL. Loaded into GUI apps by a global WH_GETMESSAGE hook.
// Raises (never lowers) the RAM / GPU-memory numbers that an app reads, only while the widget
// is ON. Skips the shell and system processes. Pins itself; every hook falls back to the real value.
#include <windows.h>
#include "MinHook.h"
#include "shared.h"

typedef BOOL (WINAPI *GetPhysInstalled_t)(PULONGLONG);
typedef BOOL (WINAPI *GlobalMemStatusEx_t)(LPMEMORYSTATUSEX);
typedef struct { unsigned long long total, free_, used; } NVML_MEM;
typedef int (*nvmlGetMemInfo_t)(void *dev, NVML_MEM *mem);
typedef int (*nvmlGetName_t)(void *dev, char *name, unsigned int length);
typedef int (*cuDevTotalMem_t)(size_t *bytes, int dev);
typedef int (*cuMemGetInfo_t)(size_t *free_, size_t *total);

static GetPhysInstalled_t  oPhys;
static GlobalMemStatusEx_t oGMS;
static nvmlGetMemInfo_t    oNvml;
static nvmlGetName_t       oNvmlName;
static cuDevTotalMem_t     oCuTotal;
static cuMemGetInfo_t      oCuInfo;
static VS_STATE *g_state;
static HINSTANCE g_hinst;
static HHOOK g_wh;
static volatile LONG g_inited, g_nvml, g_cuda;

static const wchar_t *kSkip[] = {
    L"explorer.exe", L"dwm.exe", L"winlogon.exe", L"wininit.exe", L"csrss.exe",
    L"services.exe", L"lsass.exe", L"smss.exe", L"svchost.exe", L"fontdrvhost.exe",
    L"sihost.exe", L"ctfmon.exe", L"taskmgr.exe", L"taskhostw.exe", L"conhost.exe",
    L"RuntimeBroker.exe", L"ShellExperienceHost.exe", L"ShellHost.exe",
    L"StartMenuExperienceHost.exe", L"SearchHost.exe", L"SearchApp.exe",
    L"TextInputHost.exe", L"ApplicationFrameHost.exe", L"SystemSettings.exe",
    L"LockApp.exe", L"dllhost.exe", L"spoolsv.exe", L"audiodg.exe",
    L"VirtualSpecs.exe", NULL
};
static int should_skip(const wchar_t *exe) {
    for (int i = 0; kSkip[i]; i++) if (!lstrcmpiW(exe, kSkip[i])) return 1;
    return 0;
}
static int on(void) { if (!g_state) return 0; InterlockedIncrement(&g_state->hits); return g_state->enabled != 0; }

static BOOL WINAPI hkPhys(PULONGLONG kb) {
    ULONGLONG real = 0;
    BOOL r = oPhys(&real);
    if (!r) real = 0;                       // some PCs fail this call (the app then shows -1 GB)
    if (kb && on()) {
        ULONGLONG want = g_state->ram_bytes / 1024;
        *kb = real < want ? want : real;    // raise, never lower; also covers the failing case
        return TRUE;
    }
    if (kb) *kb = real;
    return r;
}
static BOOL WINAPI hkGMS(LPMEMORYSTATUSEX m) {
    BOOL r = oGMS(m);
    if (r && m && m->dwLength >= sizeof(MEMORYSTATUSEX) && on() && m->ullTotalPhys < g_state->ram_bytes) {
        ULONGLONG add = g_state->ram_bytes - m->ullTotalPhys;
        m->ullTotalPhys += add; m->ullAvailPhys += add;
        m->ullTotalPageFile += add; m->ullAvailPageFile += add;
        m->dwMemoryLoad = (DWORD)((m->ullTotalPhys - m->ullAvailPhys) * 100 / m->ullTotalPhys);
    }
    return r;
}
static int hkNvml(void *dev, NVML_MEM *mem) {
    int r = oNvml(dev, mem);
    if (r == 0 && mem && on() && mem->total < g_state->vram_bytes) {
        unsigned long long add = g_state->vram_bytes - mem->total;
        mem->total += add; mem->free_ += add;
    }
    return r;
}
static int hkNvmlName(void *dev, char *name, unsigned int length) {
    int r = oNvmlName(dev, name, length);
    if (r == 0 && name && length && on() && g_state->gpu_name[0]) {
        unsigned int n = 0;
        unsigned int cap = (length - 1 < 95) ? length - 1 : 95;
        for (; n < cap && g_state->gpu_name[n]; n++) name[n] = (char)g_state->gpu_name[n];
        name[n] = 0;
    }
    return r;
}
static int hkCuTotal(size_t *b, int d) {
    int r = oCuTotal(b, d);
    if (r == 0 && b && on() && (ULONGLONG)*b < g_state->vram_bytes) *b = (size_t)g_state->vram_bytes;
    return r;
}
static int hkCuInfo(size_t *f, size_t *t) {
    int r = oCuInfo(f, t);
    if (r == 0 && f && t && on() && (ULONGLONG)*t < g_state->vram_bytes) {
        size_t add = (size_t)(g_state->vram_bytes - *t); *t += add; *f += add;
    }
    return r;
}

// GPU libraries load late, so retry for a while.
static void try_gpu_hooks(void) {
    if (!g_nvml && GetModuleHandleW(L"nvml.dll")) {
        int ok1 = MH_CreateHookApi(L"nvml", "nvmlDeviceGetMemoryInfo", (LPVOID)hkNvml, (LPVOID *)&oNvml) == MH_OK;
        int ok2 = MH_CreateHookApi(L"nvml", "nvmlDeviceGetName", (LPVOID)hkNvmlName, (LPVOID *)&oNvmlName) == MH_OK;
        if ((ok1 || ok2) && MH_EnableHook(MH_ALL_HOOKS) == MH_OK) g_nvml = 1;
    }
    if (!g_cuda && GetModuleHandleW(L"nvcuda.dll")) {
        MH_CreateHookApi(L"nvcuda", "cuDeviceTotalMem_v2", (LPVOID)hkCuTotal, (LPVOID *)&oCuTotal);
        MH_CreateHookApi(L"nvcuda", "cuMemGetInfo_v2", (LPVOID)hkCuInfo, (LPVOID *)&oCuInfo);
        MH_EnableHook(MH_ALL_HOOKS); g_cuda = 1;
    }
}
static DWORD WINAPI init_thread(LPVOID p) {
    (void)p;
    if (InterlockedExchange(&g_inited, 1)) return 0;
    wchar_t path[MAX_PATH]; GetModuleFileNameW(NULL, path, MAX_PATH);
    wchar_t *base = wcsrchr(path, L'\\'); base = base ? base + 1 : path;
    if (should_skip(base)) return 0;
    HANDLE h = OpenFileMappingW(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, VS_MAPPING_NAME);
    if (!h) return 1;
    g_state = (VS_STATE *)MapViewOfFile(h, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(VS_STATE));
    if (!g_state || MH_Initialize() != MH_OK) return 1;
    if (MH_CreateHookApi(L"kernelbase", "GetPhysicallyInstalledSystemMemory", (LPVOID)hkPhys, (LPVOID *)&oPhys) != MH_OK)
        MH_CreateHookApi(L"kernel32", "GetPhysicallyInstalledSystemMemory", (LPVOID)hkPhys, (LPVOID *)&oPhys);
    if (MH_CreateHookApi(L"kernelbase", "GlobalMemoryStatusEx", (LPVOID)hkGMS, (LPVOID *)&oGMS) != MH_OK)
        MH_CreateHookApi(L"kernel32", "GlobalMemoryStatusEx", (LPVOID)hkGMS, (LPVOID *)&oGMS);
    MH_EnableHook(MH_ALL_HOOKS);
    for (int i = 0; i < 240 && !(g_nvml && g_cuda); i++) { try_gpu_hooks(); Sleep(500); }
    return 0;
}

__declspec(dllexport) LRESULT CALLBACK VsGetMsgProc(int c, WPARAM w, LPARAM l) { return CallNextHookEx(g_wh, c, w, l); }
__declspec(dllexport) BOOL VsInstallHook(void) { if (!g_wh) g_wh = SetWindowsHookExW(WH_GETMESSAGE, VsGetMsgProc, g_hinst, 0); return g_wh != NULL; }
__declspec(dllexport) void VsRemoveHook(void) { if (g_wh) { UnhookWindowsHookEx(g_wh); g_wh = NULL; } }

BOOL WINAPI DllMain(HINSTANCE h, DWORD reason, LPVOID r) {
    (void)r;
    if (reason == DLL_PROCESS_ATTACH) {
        g_hinst = h; DisableThreadLibraryCalls(h);
        HMODULE self = NULL;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCWSTR)&DllMain, &self);
        HANDLE t = CreateThread(NULL, 0, init_thread, NULL, 0, NULL);
        if (t) CloseHandle(t);
    }
    return TRUE;
}
