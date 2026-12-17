# Virtual Specs - changelog

## 0.5.5
- 32-bit support: the scanner's installer (and many others, e.g. NSIS/Inno) is a 32-bit program, which the earlier 64-bit-only hook could not reach. Virtual Specs now ships a 32-bit hook (`VirtualSpecsHook32.dll`) and a small helper (`VirtualSpecsHelper32.exe`, started automatically and closed with the app).
- New process watcher: programs that start while Virtual Specs is ON (including console/background tools run by installers, in both 32 and 64 bit) get the spoof within a few milliseconds of starting.
- GPU memory values above 4 GB are now reported correctly to 32-bit programs (capped at 4 GB-1 where the API itself is 32-bit).

## 0.5.4
- Installer/launcher coverage: when Virtual Specs is ON, programs started by an app that Virtual Specs already reaches (for example the checker tools an installer or launcher runs) now get the spoof too, including console/background helpers the window hook never reached. 64-bit programs only.
- Added DXGI coverage: apps that read the GPU's dedicated video memory through DXGI (adapter description) now see the reported VRAM and GPU name for NVIDIA adapters.

## 0.5.3
- New icon with the white background removed and the artwork enlarged to fill the icon.
- The window title bar and taskbar now show the app icon (previously a generic icon).

## 0.5.2
- Closing the window (X / Alt+F4) now hides Virtual Specs to the system tray only and removes it from the taskbar. Click the tray icon to bring it back; right-click it for "Show Virtual Specs" / "Quit".

## 0.5.1
- New app, installer and tray icon (transparent background, enlarged artwork).

## 0.5.0
- Graphics-card dropdown expanded from 12 to 111 NVIDIA GPUs, each with its VRAM in GB: desktop RTX 50/40/30/20-series, GTX 16/10-series, TITAN, laptop (mobile) RTX 50/40/30/20 and GTX models (e.g. RTX 4090 Laptop GPU 16 GB, RTX 4080 Laptop GPU 12 GB), and workstation/data-center cards (RTX PRO Blackwell, RTX Ada, RTX A, Quadro, A100, H100, L40S, L4, T4). All previous entries and Custom are kept.
- The dropdown list is wider so long names fit. The selected GPU is now saved by name, so your choice survives future list changes (older saved settings are migrated).

## 0.4.2
- The version number (e.g. v0.4.2) is shown small at the top-right of the window.
- Closing the window now minimizes Virtual Specs to the taskbar (with a system tray icon) instead of exiting. Click the taskbar button or tray icon to restore it; right-click it for "Show Virtual Specs" / "Quit".

## 0.4.1
- Fixed the cramped button row and overlapping status/hint text (wider window, smaller font on the three small buttons).
- The GPU name and VRAM now also reach apps that read them through `nvidia-smi` (the 3D scanner launcher does).

## v0.4.0 (2026-12-17)
- Themes button: 4 switchable themes (Flat default, Neubrutalism, Brutalist, Material), saved
  and restored on next launch.
- Language button: 15 languages - English (default), Arabic (Egyptian and Modern Standard,
  right-to-left), Spanish, French, German, Portuguese, Russian, Turkish, Chinese, Japanese,
  Hindi, Italian, Indonesian, Korean. Saved and restored on next launch.
- Developer credit link at the bottom of the window.
- Background update check at every launch; downloads and verifies (SHA-256) a newer build
  silently, then asks before installing it, either at the next launch or via "Check for
  updates". Never installs without asking.
- "Request feature or assistance" button (confirms, then opens WhatsApp with a prefilled
  message).
- New installer (admin required, Start Menu + Desktop shortcuts, safe replace of in-use files,
  uninstaller) and a public GitHub repo with releases.

## v0.3 and earlier (portable builds)
- RAM / GPU memory spoof via a global API hook (GetPhysicallyInstalledSystemMemory,
  GlobalMemoryStatusEx, NVML, CUDA).
- Graphics-card picker (RTX 3060 - RTX A6000, or custom) showing VRAM per entry.
