// Virtual Specs - control window. Set the RAM / GPU memory (and GPU name) to report, press ON,
// then run the installer/checker. Adapted from Virtual Laptop Charger: themes, languages, OTA
// updates, WhatsApp support link and developer credit, re-done with plain Win32 controls
// (no GDI+ dependency) since this window is much simpler than the charger's.
#include <windows.h>
#include <wininet.h>
#include <wincrypt.h>
#include <shellapi.h>
#include <string.h>
#include <stdio.h>
#include "shared.h"
#include "i18n.h"

#define APP_TITLE   L"Virtual Specs"
#define APP_VERSTR  L"0.5.5"
#define APP_VERNUM  505                 // 0.5.5 -> major*10000+minor*100+patch
#define CREDIT_URL  L"https://www.facebook.com/AhmadAdelZ1/"
#define WA_PHONE    L"201000225717"
#define MANIFEST_URL_DEFAULT L"https://raw.githubusercontent.com/ahmadadelz1/virtual-specs/main/version.json"

typedef BOOL (*Inst_t)(void); typedef void (*Rem_t)(void);

// ---------- themes ----------
struct Theme {
    const wchar_t *name;
    COLORREF bg, panel, border; int borderW, radius;
    COLORREF btnBg, btnText, btnBorder; int btnRadius; bool btnHardShadow;
    COLORREF textMain, textMuted, linkCol;
    const wchar_t *font; bool bold;
};
static const Theme THEMES[] = {
  // 0 Flat (default)
  { L"Flat", RGB(236,240,241), RGB(255,255,255), RGB(214,221,226), 1, 6,
    RGB(52,152,219), RGB(255,255,255), RGB(41,128,185), 6, false,
    RGB(44,62,80), RGB(127,140,141), RGB(41,128,185), L"Segoe UI", false },
  // 1 Neubrutalism
  { L"Neubrutalism", RGB(255,226,75), RGB(255,255,255), RGB(0,0,0), 3, 0,
    RGB(166,255,0), RGB(0,0,0), RGB(0,0,0), 0, true,
    RGB(20,20,20), RGB(60,60,60), RGB(20,20,200), L"Segoe UI Black", true },
  // 2 Brutalist
  { L"Brutalist", RGB(12,12,12), RGB(26,26,26), RGB(240,240,240), 2, 0,
    RGB(12,12,12), RGB(240,240,240), RGB(240,240,240), 0, false,
    RGB(240,240,240), RGB(170,170,170), RGB(0,255,102), L"Consolas", false },
  // 3 Material
  { L"Material", RGB(24,24,26), RGB(32,32,36), RGB(66,66,72), 1, 10,
    RGB(0,190,100), RGB(18,18,20), RGB(0,190,100), 8, false,
    RGB(240,240,244), RGB(170,174,182), RGB(0,230,170), L"Segoe UI", false },
};
#define NTHEMES ((int)(sizeof(THEMES)/sizeof(THEMES[0])))

static int g_theme = 0, g_lang = 0;
#define T(i) (STR[g_lang][i])
#define TH (THEMES[g_theme])

// ---------- control ids ----------
#define ID_RAM    101
#define ID_VRAM   102
#define ID_TOG    103
#define ID_GPU    104
#define ID_THEMES 105
#define ID_LANG   106
#define ID_UPD    107
#define ID_WA     108
#define ID_CREDIT 109
#define WM_TRAY   (WM_APP + 1)
#define IM_TRAY_SHOW 3200
#define IM_TRAY_QUIT 3201
#define IM_THEME0 3000
#define IM_LANG0  3100

typedef struct { const wchar_t *name; int gb; } GpuChoice;
static const GpuChoice kGpus[] = {
    { L"NVIDIA GeForce RTX 5090", 32 },
    { L"NVIDIA GeForce RTX 5080", 16 },
    { L"NVIDIA GeForce RTX 5070 Ti", 16 },
    { L"NVIDIA GeForce RTX 5070", 12 },
    { L"NVIDIA GeForce RTX 5060 Ti 16GB", 16 },
    { L"NVIDIA GeForce RTX 5060 Ti 8GB", 8 },
    { L"NVIDIA GeForce RTX 5060", 8 },
    { L"NVIDIA GeForce RTX 5050", 8 },
    { L"NVIDIA GeForce RTX 4090 D", 24 },
    { L"NVIDIA GeForce RTX 4090", 24 },
    { L"NVIDIA GeForce RTX 4080 SUPER", 16 },
    { L"NVIDIA GeForce RTX 4080", 16 },
    { L"NVIDIA GeForce RTX 4070 Ti SUPER", 16 },
    { L"NVIDIA GeForce RTX 4070 Ti", 12 },
    { L"NVIDIA GeForce RTX 4070 SUPER", 12 },
    { L"NVIDIA GeForce RTX 4070", 12 },
    { L"NVIDIA GeForce RTX 4060 Ti 16GB", 16 },
    { L"NVIDIA GeForce RTX 4060 Ti 8GB", 8 },
    { L"NVIDIA GeForce RTX 4060", 8 },
    { L"NVIDIA GeForce RTX 3090 Ti", 24 },
    { L"NVIDIA GeForce RTX 3090", 24 },
    { L"NVIDIA GeForce RTX 3080 Ti", 12 },
    { L"NVIDIA GeForce RTX 3080 12GB", 12 },
    { L"NVIDIA GeForce RTX 3080", 10 },
    { L"NVIDIA GeForce RTX 3070 Ti", 8 },
    { L"NVIDIA GeForce RTX 3070", 8 },
    { L"NVIDIA GeForce RTX 3060 Ti", 8 },
    { L"NVIDIA GeForce RTX 3060", 12 },
    { L"NVIDIA GeForce RTX 3050 8GB", 8 },
    { L"NVIDIA GeForce RTX 3050 6GB", 6 },
    { L"NVIDIA GeForce RTX 2080 Ti", 11 },
    { L"NVIDIA GeForce RTX 2080 SUPER", 8 },
    { L"NVIDIA GeForce RTX 2080", 8 },
    { L"NVIDIA GeForce RTX 2070 SUPER", 8 },
    { L"NVIDIA GeForce RTX 2070", 8 },
    { L"NVIDIA GeForce RTX 2060 SUPER", 8 },
    { L"NVIDIA GeForce RTX 2060", 6 },
    { L"NVIDIA TITAN RTX", 24 },
    { L"NVIDIA GeForce GTX 1660 Ti", 6 },
    { L"NVIDIA GeForce GTX 1660 SUPER", 6 },
    { L"NVIDIA GeForce GTX 1660", 6 },
    { L"NVIDIA GeForce GTX 1650 SUPER", 4 },
    { L"NVIDIA GeForce GTX 1650", 4 },
    { L"NVIDIA GeForce GTX 1080 Ti", 11 },
    { L"NVIDIA GeForce GTX 1080", 8 },
    { L"NVIDIA GeForce GTX 1070 Ti", 8 },
    { L"NVIDIA GeForce GTX 1070", 8 },
    { L"NVIDIA GeForce GTX 1060 6GB", 6 },
    { L"NVIDIA GeForce GTX 1060 3GB", 3 },
    { L"NVIDIA GeForce GTX 1050 Ti", 4 },
    { L"NVIDIA GeForce GTX 1050", 2 },
    { L"NVIDIA TITAN Xp", 12 },
    { L"NVIDIA TITAN X (Pascal)", 12 },
    { L"NVIDIA GeForce RTX 5090 Laptop GPU", 24 },
    { L"NVIDIA GeForce RTX 5080 Laptop GPU", 16 },
    { L"NVIDIA GeForce RTX 5070 Ti Laptop GPU", 12 },
    { L"NVIDIA GeForce RTX 5070 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 5060 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 5050 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 4090 Laptop GPU", 16 },
    { L"NVIDIA GeForce RTX 4080 Laptop GPU", 12 },
    { L"NVIDIA GeForce RTX 4070 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 4060 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 4050 Laptop GPU", 6 },
    { L"NVIDIA GeForce RTX 3080 Ti Laptop GPU", 16 },
    { L"NVIDIA GeForce RTX 3080 Laptop GPU 16GB", 16 },
    { L"NVIDIA GeForce RTX 3080 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 3070 Ti Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 3070 Laptop GPU", 8 },
    { L"NVIDIA GeForce RTX 3060 Laptop GPU", 6 },
    { L"NVIDIA GeForce RTX 3050 Ti Laptop GPU", 4 },
    { L"NVIDIA GeForce RTX 3050 Laptop GPU", 4 },
    { L"NVIDIA GeForce RTX 2080 SUPER with Max-Q Design", 8 },
    { L"NVIDIA GeForce RTX 2080 with Max-Q Design", 8 },
    { L"NVIDIA GeForce RTX 2070 with Max-Q Design", 8 },
    { L"NVIDIA GeForce RTX 2060 with Max-Q Design", 6 },
    { L"NVIDIA GeForce GTX 1660 Ti with Max-Q Design", 6 },
    { L"NVIDIA GeForce GTX 1650 Ti", 4 },
    { L"NVIDIA GeForce GTX 1080 with Max-Q Design", 8 },
    { L"NVIDIA GeForce GTX 1070 with Max-Q Design", 8 },
    { L"NVIDIA GeForce GTX 1060 with Max-Q Design", 6 },
    { L"NVIDIA RTX PRO 6000 Blackwell Workstation Edition", 96 },
    { L"NVIDIA RTX PRO 5000 Blackwell", 48 },
    { L"NVIDIA RTX PRO 4500 Blackwell", 32 },
    { L"NVIDIA RTX PRO 4000 Blackwell", 24 },
    { L"NVIDIA RTX 6000 Ada Generation", 48 },
    { L"NVIDIA RTX 5000 Ada Generation", 32 },
    { L"NVIDIA RTX 4500 Ada Generation", 24 },
    { L"NVIDIA RTX 4000 Ada Generation", 20 },
    { L"NVIDIA RTX 2000 Ada Generation", 16 },
    { L"NVIDIA RTX A6000", 48 },
    { L"NVIDIA RTX A5500", 24 },
    { L"NVIDIA RTX A5000", 24 },
    { L"NVIDIA RTX A4500", 20 },
    { L"NVIDIA RTX A4000", 16 },
    { L"NVIDIA RTX A2000 12GB", 12 },
    { L"NVIDIA RTX A2000", 6 },
    { L"NVIDIA Quadro RTX 8000", 48 },
    { L"NVIDIA Quadro RTX 6000", 24 },
    { L"NVIDIA Quadro RTX 5000", 16 },
    { L"NVIDIA Quadro RTX 4000", 8 },
    { L"NVIDIA Quadro P6000", 24 },
    { L"NVIDIA Quadro P5000", 16 },
    { L"NVIDIA Quadro P4000", 8 },
    { L"NVIDIA Quadro P2000", 5 },
    { L"NVIDIA A100 80GB PCIe", 80 },
    { L"NVIDIA A100-PCIE-40GB", 40 },
    { L"NVIDIA H100 PCIe", 80 },
    { L"NVIDIA L40S", 48 },
    { L"NVIDIA L4", 24 },
    { L"NVIDIA Tesla T4", 16 },
};
#define N_GPUS ((int)(sizeof(kGpus)/sizeof(kGpus[0])))
#define GPU_CUSTOM_IDX N_GPUS   // one extra "custom" entry appended at runtime

static VS_STATE *g_s; static HMODULE g_dll; static Rem_t g_rem;
static HWND hMain, g_ram, g_vram, g_btn, g_stat, g_hint, g_gpu, g_themesBtn, g_langBtn, g_updBtn, g_waBtn, g_creditLbl;
static HWND g_ramLbl, g_gpuLbl, g_vramLbl, g_titleLbl, g_verLbl;
static wchar_t g_dir[MAX_PATH], g_ini[MAX_PATH];
#include "inject.h"
static wchar_t g_hookPath[MAX_PATH];
static DWORD WINAPI watch_thread(LPVOID p) { (void)p; watch_loop(g_s, g_hookPath); return 0; }
static HBRUSH g_bgBrush, g_panelBrush;
static HFONT  g_fontUI, g_fontBtn, g_fontBold, g_fontSmall;

// =====================================================================================
// settings persistence (simple INI next to the exe, like the charger app)
// =====================================================================================
static void save_int(const wchar_t *key, int v) { wchar_t b[16]; wsprintfW(b, L"%d", v); WritePrivateProfileStringW(L"App", key, b, g_ini); }
static void save_settings(void) {
    save_int(L"Theme", g_theme); save_int(L"Lang", g_lang);
    int idx = (int)SendMessageW(g_gpu, CB_GETCURSEL, 0, 0);
    save_int(L"Gpu", idx);
    if (idx >= 0 && idx < N_GPUS) WritePrivateProfileStringW(L"App", L"GpuName", kGpus[idx].name, g_ini);
    else WritePrivateProfileStringW(L"App", L"GpuName", L"Custom", g_ini);
    wchar_t b[32];
    GetWindowTextW(g_ram, b, 32); WritePrivateProfileStringW(L"App", L"Ram", b, g_ini);
    GetWindowTextW(g_vram, b, 32); WritePrivateProfileStringW(L"App", L"Vram", b, g_ini);
}

// =====================================================================================
// OTA updater (WinINet + wincrypt SHA-256), same approach as Virtual Laptop Charger's,
// except it always asks before running a downloaded installer (never applies silently).
// =====================================================================================
static int parse_ver(const wchar_t *s) { int a=0,b=0,c=0; while (*s && (*s<L'0'||*s>L'9')) s++; swscanf(s, L"%d.%d.%d", &a,&b,&c); return a*10000+b*100+c; }
static BOOL http_get_text(const wchar_t *url, char *buf, int cap) {
    HINTERNET s = InternetOpenW(L"VirtualSpecs", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0); if (!s) return FALSE;
    HINTERNET u = InternetOpenUrlW(s, url, NULL, 0, INTERNET_FLAG_RELOAD|INTERNET_FLAG_NO_CACHE_WRITE|INTERNET_FLAG_SECURE, 0);
    BOOL ok = FALSE; int n = 0; DWORD r = 0;
    if (u) { while (n < cap-1 && InternetReadFile(u, buf+n, cap-1-n, &r) && r) n += r; buf[n]=0; ok=(n>0); InternetCloseHandle(u); }
    InternetCloseHandle(s); return ok;
}
static BOOL http_get_file(const wchar_t *url, const wchar_t *path) {
    HINTERNET s = InternetOpenW(L"VirtualSpecs", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0); if (!s) return FALSE;
    HINTERNET u = InternetOpenUrlW(s, url, NULL, 0, INTERNET_FLAG_RELOAD|INTERNET_FLAG_NO_CACHE_WRITE|INTERNET_FLAG_SECURE, 0);
    BOOL ok = FALSE;
    if (u) {
        HANDLE f = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (f != INVALID_HANDLE_VALUE) {
            char b[16384]; DWORD r=0,w=0; ok = TRUE;
            while (InternetReadFile(u, b, sizeof b, &r) && r) if (!WriteFile(f, b, r, &w, NULL)) { ok=FALSE; break; }
            CloseHandle(f);
        }
        InternetCloseHandle(u);
    }
    InternetCloseHandle(s); return ok;
}
static BOOL sha256_file(const wchar_t *path, wchar_t *outHex) {
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL); if (f == INVALID_HANDLE_VALUE) return FALSE;
    HCRYPTPROV hp=0; HCRYPTHASH hh=0; BOOL ok = FALSE;
    if (CryptAcquireContextW(&hp, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT) && CryptCreateHash(hp, CALG_SHA_256, 0, 0, &hh)) {
        BYTE b[16384]; DWORD r=0; ok = TRUE;
        while (ReadFile(f, b, sizeof b, &r, NULL) && r) if (!CryptHashData(hh, b, r, 0)) { ok=FALSE; break; }
        if (ok) { BYTE d[32]; DWORD dl=32; if (CryptGetHashParam(hh, HP_HASHVAL, d, &dl, 0)) { for (DWORD i=0;i<dl;i++) wsprintfW(outHex+i*2, L"%02x", d[i]); } else ok=FALSE; }
    }
    if (hh) CryptDestroyHash(hh); if (hp) CryptReleaseContext(hp, 0); CloseHandle(f); return ok;
}
static BOOL json_str(const char *j, const char *key, wchar_t *out, int cap) {
    char pat[64]; wsprintfA(pat, "\"%s\"", key); const char *p = strstr(j, pat); if (!p) return FALSE;
    p = strchr(p + strlen(pat), ':'); if (!p) return FALSE; p++;
    while (*p==' '||*p=='\"') p++;
    int n = 0; while (*p && *p!='\"' && *p!=',' && *p!='}' && n < cap-1) out[n++] = (wchar_t)(unsigned char)*p++;
    out[n]=0; return n > 0;
}
static void pending_path(wchar_t *out) { GetTempPathW(MAX_PATH, out); lstrcatW(out, L"VirtualSpecsUpdate.exe"); }

// manual=TRUE: user clicked "Check for updates" -> interactive, confirms before download+install.
// manual=FALSE: silent background check -> downloads+verifies only, stages for next launch (asks there too).
static void check_updates(BOOL manual) {
    wchar_t murl[512]; GetPrivateProfileStringW(L"Update", L"ManifestUrl", MANIFEST_URL_DEFAULT, murl, 512, g_ini);
    char buf[8192];
    if (!http_get_text(murl, buf, sizeof buf)) { if (manual) MessageBoxW(hMain, T(S_UNONET), APP_TITLE, MB_ICONWARNING); return; }
    wchar_t ver[64], url[512], sha[128] = {0};
    if (!json_str(buf, "version", ver, 64) || !json_str(buf, "url", url, 512)) { if (manual) MessageBoxW(hMain, T(S_UBAD), APP_TITLE, MB_ICONWARNING); return; }
    json_str(buf, "sha256", sha, 128);
    if (parse_ver(ver) <= APP_VERNUM) {
        if (manual) MessageBoxW(hMain, T(S_ULATEST), APP_TITLE, MB_ICONINFORMATION);
        else WritePrivateProfileStringW(L"Update", L"PendingVer", NULL, g_ini);
        return;
    }
    wchar_t path[MAX_PATH]; pending_path(path);
    if (!manual) {
        wchar_t pv[64]; GetPrivateProfileStringW(L"Update", L"PendingVer", L"", pv, 64, g_ini);
        if (!lstrcmpW(pv, ver)) { wchar_t got[80]; if (sha256_file(path, got) && (!sha[0] || !lstrcmpiW(got, sha))) return; } // already staged
        if (!http_get_file(url, path)) return;
        if (sha[0]) { wchar_t got[80]; if (!sha256_file(path, got) || lstrcmpiW(got, sha)) { DeleteFileW(path); return; } }
        WritePrivateProfileStringW(L"Update", L"PendingVer", ver, g_ini);
        WritePrivateProfileStringW(L"Update", L"PendingSha", sha, g_ini);
        return; // staged; apply_pending_update() will ask the user at next launch
    }
    wchar_t msg[320]; wsprintfW(msg, T(S_UAVAIL), ver);
    if (MessageBoxW(hMain, msg, APP_TITLE, MB_YESNO|MB_ICONQUESTION) != IDYES) return;
    if (!http_get_file(url, path)) { MessageBoxW(hMain, T(S_UDLFAIL), APP_TITLE, MB_ICONERROR); return; }
    if (sha[0]) {
        wchar_t got[80];
        if (!sha256_file(path, got) || lstrcmpiW(got, sha) != 0) { DeleteFileW(path); MessageBoxW(hMain, T(S_UBADHASH), APP_TITLE, MB_ICONERROR); return; }
    }
    ShellExecuteW(NULL, L"open", path, NULL, NULL, SW_SHOWNORMAL);
    DestroyWindow(hMain);
}
static DWORD WINAPI update_thread(LPVOID p) { check_updates((BOOL)(UINT_PTR)p); return 0; }

// At launch, before the UI: if a verified newer installer is already staged, ASK the user
// (never silent) and run it only on a yes. Returns TRUE if the app is handing off to the installer.
static BOOL apply_pending_update(void) {
    wchar_t pv[64]; GetPrivateProfileStringW(L"Update", L"PendingVer", L"", pv, 64, g_ini);
    if (!pv[0]) return FALSE;
    wchar_t path[MAX_PATH]; pending_path(path);
    if (parse_ver(pv) > APP_VERNUM) {
        wchar_t sha[128]; GetPrivateProfileStringW(L"Update", L"PendingSha", L"", sha, 128, g_ini);
        wchar_t got[80];
        if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES && sha256_file(path, got) && (!sha[0] || !lstrcmpiW(got, sha))) {
            wchar_t msg[320]; wsprintfW(msg, T(S_UREADYINSTALL), pv);
            if (MessageBoxW(NULL, msg, APP_TITLE, MB_YESNO|MB_ICONQUESTION) == IDYES) {
                ShellExecuteW(NULL, L"open", path, NULL, NULL, SW_SHOWNORMAL);
                return TRUE;
            }
            return FALSE; // declined; ask again next launch
        }
        WritePrivateProfileStringW(L"Update", L"PendingVer", NULL, g_ini); // corrupt/missing -> re-download later
        return FALSE;
    }
    WritePrivateProfileStringW(L"Update", L"PendingVer", NULL, g_ini);
    WritePrivateProfileStringW(L"Update", L"PendingSha", NULL, g_ini);
    DeleteFileW(path);
    return FALSE;
}

// =====================================================================================
// WhatsApp support link (UTF-8 percent-encoded, same technique as the charger app)
// =====================================================================================
static void open_whatsapp(void) {
    if (MessageBoxW(hMain, T(S_WACONFIRM), APP_TITLE, MB_YESNO|MB_ICONQUESTION) != IDYES) return;
    int wlen = WideCharToMultiByte(CP_UTF8, 0, T(S_WAMSG), -1, NULL, 0, NULL, NULL);
    char *utf8 = (char *)LocalAlloc(LPTR, wlen + 1);
    WideCharToMultiByte(CP_UTF8, 0, T(S_WAMSG), -1, utf8, wlen, NULL, NULL);
    wchar_t url[2048]; wsprintfW(url, L"https://wa.me/%s?text=", WA_PHONE); int ul = lstrlenW(url);
    static const wchar_t *hex = L"0123456789ABCDEF";
    for (unsigned char *p = (unsigned char *)utf8; *p && ul < 2040; p++) {
        if ((*p>='A'&&*p<='Z')||(*p>='a'&&*p<='z')||(*p>='0'&&*p<='9')||*p=='-'||*p=='_'||*p=='.'||*p=='~') url[ul++] = (wchar_t)*p;
        else { url[ul++]=L'%'; url[ul++]=hex[*p>>4]; url[ul++]=hex[*p&0xF]; }
    }
    url[ul] = 0; LocalFree(utf8);
    ShellExecuteW(NULL, L"open", url, NULL, NULL, SW_SHOWNORMAL);
}

// =====================================================================================
// theme / language pickers (simple popup menus, matching how the charger exposes them)
// =====================================================================================
static void apply_theme_fonts(void) {
    if (g_fontUI) DeleteObject(g_fontUI);
    if (g_fontBtn) DeleteObject(g_fontBtn);
    if (g_fontBold) DeleteObject(g_fontBold);
    if (g_fontSmall) DeleteObject(g_fontSmall);
    const wchar_t *fam = LANG_FONT[g_lang] ? LANG_FONT[g_lang] : TH.font;
    g_fontUI   = CreateFontW(-15, 0,0,0, FW_NORMAL, FALSE,FALSE,FALSE, DEFAULT_CHARSET, 0,0,CLEARTYPE_QUALITY, 0, fam);
    g_fontBtn  = CreateFontW(-15, 0,0,0, TH.bold?FW_BOLD:FW_SEMIBOLD, FALSE,FALSE,FALSE, DEFAULT_CHARSET, 0,0,CLEARTYPE_QUALITY, 0, fam);
    g_fontSmall = CreateFontW(-13, 0,0,0, FW_SEMIBOLD, FALSE,FALSE,FALSE, DEFAULT_CHARSET, 0,0,CLEARTYPE_QUALITY, 0, fam);
    g_fontBold = CreateFontW(-16, 0,0,0, FW_BOLD, FALSE,FALSE,FALSE, DEFAULT_CHARSET, 0,0,CLEARTYPE_QUALITY, 0, fam);
    if (g_bgBrush) DeleteObject(g_bgBrush);
    if (g_panelBrush) DeleteObject(g_panelBrush);
    g_bgBrush = CreateSolidBrush(TH.bg);
    g_panelBrush = CreateSolidBrush(TH.panel);
}
static void relayout_texts(void);
static void set_theme(int i) {
    g_theme = ((i % NTHEMES) + NTHEMES) % NTHEMES;
    save_int(L"Theme", g_theme);
    apply_theme_fonts();
    SetWindowLongPtrW(hMain, GWLP_USERDATA, 0);
    InvalidateRect(hMain, NULL, TRUE);
    relayout_texts();
}
static void set_lang(int i) {
    g_lang = ((i % NLANG) + NLANG) % NLANG;
    save_int(L"Lang", g_lang);
    BOOL rtl = LANG_RTL[g_lang];
    LONG_PTR ex = GetWindowLongPtrW(hMain, GWL_EXSTYLE);
    SetWindowLongPtrW(hMain, GWL_EXSTYLE, rtl ? (ex | WS_EX_LAYOUTRTL) : (ex & ~WS_EX_LAYOUTRTL));
    apply_theme_fonts();
    relayout_texts();
    InvalidateRect(hMain, NULL, TRUE);
    SetWindowPos(hMain, NULL, 0,0,0,0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);
}
static void show_theme_menu(HWND btn) {
    HMENU m = CreatePopupMenu();
    for (int i = 0; i < NTHEMES; i++) AppendMenuW(m, MF_STRING | (i==g_theme?MF_CHECKED:0), IM_THEME0+i, THEMES[i].name);
    RECT r; GetWindowRect(btn, &r);
    TrackPopupMenu(m, TPM_LEFTALIGN|TPM_TOPALIGN, r.left, r.bottom, 0, hMain, NULL);
    DestroyMenu(m);
}
static void show_lang_menu(HWND btn) {
    HMENU m = CreatePopupMenu();
    for (int i = 0; i < NLANG; i++) AppendMenuW(m, MF_STRING | (i==g_lang?MF_CHECKED:0), IM_LANG0+i, LANGNAME[i]);
    RECT r; GetWindowRect(btn, &r);
    TrackPopupMenu(m, TPM_LEFTALIGN|TPM_TOPALIGN, r.left, r.bottom, 0, hMain, NULL);
    DestroyMenu(m);
}

// =====================================================================================
// system tray: closing the window hides it to the tray; the tray menu restores or quits
// =====================================================================================
static NOTIFYICONDATAW g_nid; static BOOL g_trayAdded; static UINT g_wmTaskbarCreated;
static void tray_add(HWND h) {
    ZeroMemory(&g_nid, sizeof g_nid);
    g_nid.cbSize = sizeof g_nid; g_nid.hWnd = h; g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON|NIF_MESSAGE|NIF_TIP; g_nid.uCallbackMessage = WM_TRAY;
    g_nid.hIcon = LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(1));
    if (!g_nid.hIcon) g_nid.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    lstrcpynW(g_nid.szTip, APP_TITLE, 128);
    g_trayAdded = Shell_NotifyIconW(NIM_ADD, &g_nid);
}
static void tray_remove(void) { if (g_trayAdded) { Shell_NotifyIconW(NIM_DELETE, &g_nid); g_trayAdded = FALSE; } }
static void tray_restore(HWND h) { ShowWindow(h, SW_SHOW); ShowWindow(h, SW_RESTORE); SetForegroundWindow(h); }
static void tray_menu(HWND h) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, IM_TRAY_SHOW, L"Show Virtual Specs");
    AppendMenuW(m, MF_STRING, IM_TRAY_QUIT, L"Quit");
    SetMenuDefaultItem(m, IM_TRAY_SHOW, FALSE);
    POINT pt; GetCursorPos(&pt);
    SetForegroundWindow(h); // required so the menu closes when clicking elsewhere
    TrackPopupMenu(m, TPM_RIGHTBUTTON, pt.x, pt.y, 0, h, NULL);
    PostMessageW(h, WM_NULL, 0, 0);
    DestroyMenu(m);
}

// =====================================================================================
// main window
// =====================================================================================
static void refresh_status(void) {
    wchar_t t[200];
    if (g_s->enabled) swprintf(t, 200, T(S_STATUS_ON), (long)g_s->hits);
    else lstrcpynW(t, T(S_STATUS_OFF), 200);
    SetWindowTextW(g_stat, t);
    SetWindowTextW(g_btn, g_s->enabled ? T(S_TOG_OFF) : T(S_TOG_ON));
}
static void relayout_texts(void) {
    SetWindowTextW(g_ramLbl, T(S_RAM_LABEL));
    SetWindowTextW(g_gpuLbl, T(S_GPU_LABEL));
    SetWindowTextW(g_vramLbl, T(S_VRAM_LABEL));
    SetWindowTextW(g_themesBtn, T(S_THEMES));
    SetWindowTextW(g_langBtn, T(S_LANGUAGE));
    SetWindowTextW(g_updBtn, T(S_CHECKUPD));
    SetWindowTextW(g_waBtn, T(S_REQFEAT));
    SetWindowTextW(g_creditLbl, T(S_CREDIT));
    SetWindowTextW(g_hint, T(S_HINT));
    int idx = (int)SendMessageW(g_gpu, CB_GETCURSEL, 0, 0);
    SendMessageW(g_gpu, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < N_GPUS; i++) { wchar_t it[128]; swprintf(it, 128, L"%ls (%d GB)", kGpus[i].name, kGpus[i].gb); SendMessageW(g_gpu, CB_ADDSTRING, 0, (LPARAM)it); }
    SendMessageW(g_gpu, CB_ADDSTRING, 0, (LPARAM)T(S_GPU_CUSTOM));
    SendMessageW(g_gpu, CB_SETCURSEL, idx < 0 ? 0 : idx, 0);
    HWND all[] = { g_ram, g_vram, g_btn, g_stat, g_hint, g_gpu, g_themesBtn, g_langBtn, g_updBtn, g_waBtn, g_creditLbl, g_ramLbl, g_gpuLbl, g_vramLbl };
    for (HWND c : all) SendMessageW(c, WM_SETFONT, (WPARAM)(c==g_btn||c==g_themesBtn||c==g_langBtn||c==g_updBtn||c==g_waBtn ? g_fontBtn : g_fontUI), TRUE);
    SendMessageW(g_titleLbl, WM_SETFONT, (WPARAM)g_fontBold, TRUE);
    SendMessageW(g_verLbl, WM_SETFONT, (WPARAM)g_fontSmall, TRUE);
    refresh_status();
}
static void on_gpu_pick(void) {
    int idx = (int)SendMessageW(g_gpu, CB_GETCURSEL, 0, 0);
    if (idx >= 0 && idx < N_GPUS) { wchar_t b[16]; swprintf(b, 16, L"%d", kGpus[idx].gb); SetWindowTextW(g_vram, b); }
}
static void apply_specs(void) {
    wchar_t b[32]; GetWindowTextW(g_ram, b, 32); double r = _wtof(b); GetWindowTextW(g_vram, b, 32); double v = _wtof(b);
    if (r < 1) r = 16; if (v < 0.5) v = 8;
    g_s->ram_bytes = (ULONGLONG)(r * 1073741824.0); g_s->vram_bytes = (ULONGLONG)(v * 1073741824.0);
    int idx = (int)SendMessageW(g_gpu, CB_GETCURSEL, 0, 0);
    g_s->gpu_name[0] = 0;
    if (idx >= 0 && idx < N_GPUS) lstrcpynW(g_s->gpu_name, kGpus[idx].name, 95);
    save_settings();
}

static LRESULT CALLBACK WP(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
    case WM_CREATE: {
        g_titleLbl = CreateWindowW(L"STATIC", L"Virtual Specs", WS_CHILD|WS_VISIBLE, 16,12,240,24, h,0,0,0);
        g_verLbl = CreateWindowW(L"STATIC", L"v" APP_VERSTR, WS_CHILD|WS_VISIBLE|SS_RIGHT, 280,16,80,20, h,0,0,0);

        g_ramLbl = CreateWindowW(L"STATIC", L"", WS_CHILD|WS_VISIBLE, 16,48,240,20, h,0,0,0);
        g_ram = CreateWindowW(L"EDIT", L"16", WS_CHILD|WS_VISIBLE|WS_BORDER, 270,46,70,24, h,(HMENU)ID_RAM,0,0);

        g_gpuLbl = CreateWindowW(L"STATIC", L"", WS_CHILD|WS_VISIBLE, 16,82,320,20, h,0,0,0);
        g_gpu = CreateWindowW(L"COMBOBOX", L"", WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST|WS_VSCROLL, 16,104,344,220, h,(HMENU)ID_GPU,0,0);

        g_vramLbl = CreateWindowW(L"STATIC", L"", WS_CHILD|WS_VISIBLE, 16,142,240,20, h,0,0,0);
        g_vram = CreateWindowW(L"EDIT", L"12", WS_CHILD|WS_VISIBLE|WS_BORDER, 270,140,70,24, h,(HMENU)ID_VRAM,0,0);

        g_btn = CreateWindowW(L"BUTTON", L"", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 16,178,344,36, h,(HMENU)ID_TOG,0,0);
        g_stat = CreateWindowW(L"STATIC", L"", WS_CHILD|WS_VISIBLE, 16,222,344,22, h,0,0,0);
        g_hint = CreateWindowW(L"STATIC", L"", WS_CHILD|WS_VISIBLE, 16,246,344,40, h,0,0,0);

        g_themesBtn = CreateWindowW(L"BUTTON", L"", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 16,294,108,32, h,(HMENU)ID_THEMES,0,0);
        g_langBtn   = CreateWindowW(L"BUTTON", L"", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 130,294,108,32, h,(HMENU)ID_LANG,0,0);
        g_updBtn    = CreateWindowW(L"BUTTON", L"", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 244,294,116,32, h,(HMENU)ID_UPD,0,0);
        g_waBtn     = CreateWindowW(L"BUTTON", L"", WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 16,334,344,32, h,(HMENU)ID_WA,0,0);
        g_creditLbl = CreateWindowW(L"STATIC", L"", WS_CHILD|WS_VISIBLE|SS_NOTIFY, 16,378,344,20, h,(HMENU)ID_CREDIT,0,0);

        for (int i = 0; i < N_GPUS; i++) { wchar_t it[128]; swprintf(it, 128, L"%ls (%d GB)", kGpus[i].name, kGpus[i].gb); SendMessageW(g_gpu, CB_ADDSTRING, 0, (LPARAM)it); }
        SendMessageW(g_gpu, CB_ADDSTRING, 0, (LPARAM)T(S_GPU_CUSTOM));
        int saved_gpu = -1; wchar_t sgn[100]; GetPrivateProfileStringW(L"App", L"GpuName", L"", sgn, 100, g_ini);
        if (lstrcmpW(sgn, L"Custom") == 0) saved_gpu = N_GPUS;
        else if (sgn[0]) { for (int i = 0; i < N_GPUS; i++) if (lstrcmpW(sgn, kGpus[i].name) == 0) { saved_gpu = i; break; } }
        else {   // settings from <= v0.4.x stored a list index into the old 12-entry list
            static const wchar_t *legacy[] = { L"NVIDIA GeForce RTX 3060", L"NVIDIA GeForce RTX 3070", L"NVIDIA GeForce RTX 3080", L"NVIDIA GeForce RTX 3080 Ti", L"NVIDIA GeForce RTX 3090", L"NVIDIA GeForce RTX 4060", L"NVIDIA GeForce RTX 4070", L"NVIDIA GeForce RTX 4080", L"NVIDIA GeForce RTX 4090", L"NVIDIA RTX A4000", L"NVIDIA RTX A5000", L"NVIDIA RTX A6000" };
            int li = GetPrivateProfileIntW(L"App", L"Gpu", -1, g_ini);
            if (li == 12) saved_gpu = N_GPUS;
            else if (li >= 0 && li < 12) for (int i = 0; i < N_GPUS; i++) if (lstrcmpW(legacy[li], kGpus[i].name) == 0) { saved_gpu = i; break; }
        }
        if (saved_gpu < 0) saved_gpu = 0;
        SendMessageW(g_gpu, CB_SETDROPPEDWIDTH, 520, 0);
        SendMessageW(g_gpu, CB_SETCURSEL, saved_gpu, 0);
        wchar_t sram[16]; GetPrivateProfileStringW(L"App", L"Ram", L"16", sram, 16, g_ini); SetWindowTextW(g_ram, sram);
        wchar_t svram[16]; GetPrivateProfileStringW(L"App", L"Vram", L"8", svram, 16, g_ini); SetWindowTextW(g_vram, svram);

        relayout_texts();
        apply_specs();
        SetTimer(h, 1, 1000, NULL);
        return 0; }
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *di = (DRAWITEMSTRUCT *)l;
        wchar_t txt[128]; GetWindowTextW(di->hwndItem, txt, 128);
        COLORREF bg = TH.btnBg, fg = TH.btnText, bd = TH.btnBorder;
        if (di->itemState & ODS_SELECTED) { bg = RGB(GetRValue(bg)*9/10, GetGValue(bg)*9/10, GetBValue(bg)*9/10); }
        if (TH.btnHardShadow) { // offset black block behind, neubrutalism-style
            RECT sh = di->rcItem; OffsetRect(&sh, 4, 4);
            HBRUSH bb = CreateSolidBrush(RGB(0,0,0)); FillRect(di->hDC, &sh, bb); DeleteObject(bb);
        }
        HBRUSH fb = CreateSolidBrush(bg); FillRect(di->hDC, &di->rcItem, fb); DeleteObject(fb);
        if (TH.borderW > 0 || TH.btnHardShadow) {
            HPEN pen = CreatePen(PS_SOLID, TH.btnHardShadow ? 2 : 1, bd);
            HPEN old = (HPEN)SelectObject(di->hDC, pen);
            HBRUSH nullBr = (HBRUSH)SelectObject(di->hDC, GetStockObject(NULL_BRUSH));
            Rectangle(di->hDC, di->rcItem.left, di->rcItem.top, di->rcItem.right, di->rcItem.bottom);
            SelectObject(di->hDC, nullBr); SelectObject(di->hDC, old); DeleteObject(pen);
        }
        SetBkMode(di->hDC, TRANSPARENT); SetTextColor(di->hDC, fg);
        BOOL small = di->CtlID == ID_THEMES || di->CtlID == ID_LANG || di->CtlID == ID_UPD;
        SelectObject(di->hDC, small ? g_fontSmall : g_fontBtn);
        RECT tr = di->rcItem; InflateRect(&tr, -6, 0);
        DrawTextW(di->hDC, txt, -1, &tr, DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        return TRUE; }
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)w; HWND ctl = (HWND)l;
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, ctl == g_creditLbl ? TH.linkCol : ((ctl == g_hint || ctl == g_verLbl) ? TH.textMuted : TH.textMain));
        return (LRESULT)g_bgBrush; }
    case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: {
        HDC dc = (HDC)w; SetBkMode(dc, OPAQUE); SetBkColor(dc, TH.panel); SetTextColor(dc, TH.textMain);
        return (LRESULT)g_panelBrush; }
    case WM_ERASEBKGND: {
        RECT r; GetClientRect(h, &r); FillRect((HDC)w, &r, g_bgBrush); return 1; }
    case WM_COMMAND:
        if (LOWORD(w) == ID_TOG) { apply_specs(); g_s->enabled = !g_s->enabled; refresh_status(); }
        else if (LOWORD(w) == ID_GPU && HIWORD(w) == CBN_SELCHANGE) on_gpu_pick();
        else if (LOWORD(w) == ID_THEMES) show_theme_menu(g_themesBtn);
        else if (LOWORD(w) == ID_LANG) show_lang_menu(g_langBtn);
        else if (LOWORD(w) == ID_UPD) CreateThread(NULL, 0, update_thread, (LPVOID)(UINT_PTR)TRUE, 0, NULL);
        else if (LOWORD(w) == ID_WA) open_whatsapp();
        else if (LOWORD(w) == ID_CREDIT && HIWORD(w) == STN_CLICKED) ShellExecuteW(NULL, L"open", CREDIT_URL, NULL, NULL, SW_SHOWNORMAL);
        else if (LOWORD(w) == IM_TRAY_SHOW) tray_restore(h);
        else if (LOWORD(w) == IM_TRAY_QUIT) DestroyWindow(h);
        else if (LOWORD(w) >= IM_THEME0 && LOWORD(w) < IM_THEME0+NTHEMES) set_theme(LOWORD(w)-IM_THEME0);
        else if (LOWORD(w) >= IM_LANG0 && LOWORD(w) < IM_LANG0+NLANG) set_lang(LOWORD(w)-IM_LANG0);
        return 0;
    case WM_TIMER: refresh_status(); return 0;
    case WM_CLOSE: // X button / Alt+F4: hide to the tray (no taskbar button) instead of exiting (quit via the tray menu)
        if (!g_trayAdded) tray_add(h);
        if (g_trayAdded) { save_settings(); ShowWindow(h, SW_HIDE); return 0; } // hidden: tray icon only, gone from the taskbar; tray icon restores/quits
        break; // tray unavailable: fall through to a normal close so the app is never unreachable
    case WM_TRAY:
        if (l == WM_LBUTTONUP || l == WM_LBUTTONDBLCLK) tray_restore(h);
        else if (l == WM_RBUTTONUP || l == WM_CONTEXTMENU) tray_menu(h);
        return 0;
    case WM_DESTROY: tray_remove(); apply_specs(); g_s->enabled = 0; if (g_rem) g_rem(); PostQuitMessage(0); return 0;
    }
    if (g_wmTaskbarCreated && m == g_wmTaskbarCreated && g_trayAdded) { g_trayAdded = FALSE; tray_add(h); } // explorer restarted
    return DefWindowProcW(h, m, w, l);
}

int WINAPI wWinMain(HINSTANCE hi, HINSTANCE p, LPWSTR cmd, int show) {
    (void)p; (void)cmd;
    HANDLE mx = CreateMutexW(NULL, TRUE, VS_MUTEX_NAME);
    if (GetLastError() == ERROR_ALREADY_EXISTS) { MessageBoxW(NULL, L"Virtual Specs is already running.", APP_TITLE, MB_OK); return 0; }
    (void)mx;
    GetModuleFileNameW(NULL, g_dir, MAX_PATH); *wcsrchr(g_dir, L'\\') = 0;
    wsprintfW(g_ini, L"%s\\VirtualSpecs.ini", g_dir);

    g_lang = GetPrivateProfileIntW(L"App", L"Lang", 0, g_ini); if (g_lang < 0 || g_lang >= NLANG) g_lang = 0;
    if (apply_pending_update()) return 0; // staged update accepted -> handed off to installer

    g_theme = GetPrivateProfileIntW(L"App", L"Theme", 0, g_ini); if (g_theme < 0 || g_theme >= NTHEMES) g_theme = 0;

    HANDLE mapf = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, sizeof(VS_STATE), VS_MAPPING_NAME);
    g_s = (VS_STATE *)MapViewOfFile(mapf, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(VS_STATE));
    if (g_s) {
        HMODULE nv = LoadLibraryW(L"nvml.dll");
        if (nv) {
            typedef int (*I_t)(void); typedef int (*D_t)(char *, unsigned);
            I_t ini = (I_t)GetProcAddress(nv, "nvmlInit_v2"); D_t drv = (D_t)GetProcAddress(nv, "nvmlSystemGetDriverVersion");
            char buf[64] = {0};
            if (ini && drv && ini() == 0 && drv(buf, 64) == 0) MultiByteToWideChar(CP_ACP, 0, buf, -1, g_s->driver, 32);
        }
    }
    if (!g_s) { MessageBoxW(NULL, STR[g_lang][S_ESTATE], APP_TITLE, MB_ICONERROR); return 1; }
    g_s->ram_bytes = 16ULL << 30; g_s->vram_bytes = 8ULL << 30; g_s->enabled = 0;

    wchar_t dll[MAX_PATH]; wsprintfW(dll, L"%s\\VirtualSpecsHook64.dll", g_dir);
    g_dll = LoadLibraryW(dll);
    Inst_t inst = g_dll ? (Inst_t)GetProcAddress(g_dll, "VsInstallHook") : NULL;
    g_rem  = g_dll ? (Rem_t)GetProcAddress(g_dll, "VsRemoveHook") : NULL;
    if (!inst || !inst()) { MessageBoxW(NULL, STR[g_lang][S_EHOOK], APP_TITLE, MB_ICONERROR); return 2; }
    lstrcpyW(g_hookPath, dll);
    CreateThread(NULL, 0, watch_thread, NULL, 0, NULL);          // inject new 64-bit processes (console/background helpers)
    {   // 32-bit helper: window hook + watcher for 32-bit programs (most installers)
        wchar_t hp[MAX_PATH + 40], hc[MAX_PATH + 64]; wsprintfW(hp, L"%s\\VirtualSpecsHelper32.exe", g_dir);
        wsprintfW(hc, L"\"%s\" %lu", hp, GetCurrentProcessId());
        STARTUPINFOW si = {0}; si.cb = sizeof si; PROCESS_INFORMATION pi = {0};
        if (CreateProcessW(hp, hc, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, g_dir, &si, &pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
    }

    apply_theme_fonts();
    WNDCLASSW wc = {0}; wc.lpfnWndProc = WP; wc.hInstance = hi; wc.lpszClassName = L"VirtualSpecsWnd";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW); wc.hbrBackground = NULL;
    wc.hIcon = (HICON)LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR);
    RegisterClassW(&wc);
    g_wmTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    DWORD ex = LANG_RTL[g_lang] ? WS_EX_LAYOUTRTL : 0;
    HWND h = CreateWindowExW(ex, L"VirtualSpecsWnd", APP_TITLE, WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX,
                              CW_USEDEFAULT, CW_USEDEFAULT, 392, 456, NULL, NULL, hi, NULL);
    hMain = h;
    SendMessageW(h, WM_SETICON, ICON_BIG,   (LPARAM)LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON),   GetSystemMetrics(SM_CYICON),   LR_DEFAULTCOLOR));
    SendMessageW(h, WM_SETICON, ICON_SMALL, (LPARAM)LoadImageW(hi, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
    ShowWindow(h, show);

    CreateThread(NULL, 0, update_thread, (LPVOID)(UINT_PTR)FALSE, 0, NULL); // silent background check

    MSG msg; while (GetMessageW(&msg, NULL, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return 0;
}
