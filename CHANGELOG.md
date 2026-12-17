# Virtual Specs - changelog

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
