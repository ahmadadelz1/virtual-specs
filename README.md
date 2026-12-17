# 🧠 Virtual Specs

**Make Windows (and NVIDIA) tell a very confident lie about how much RAM and VRAM your laptop has — so the installer that refuses to proceed below its "minimum requirements" finally shuts up.**

4 switchable themes · 15 languages · WhatsApp support · over-the-air auto-updates (that always ask first) · sibling project of [Virtual Laptop Charger](https://github.com/ahmadadelz1/virtual-laptop-charger).

*Developed by **Dr Ahmad Adel*** · [Facebook](https://www.facebook.com/AhmadAdelZ1/)

---

## 😤 Why does this exist?

Same dentist. Same laptop. Same 3D scanner software. We'd already taught it to believe the charger was always plugged in (see Virtual Laptop Charger). Then the installer itself said, politely but firmly:

> "16 GB RAM required. You have... -1 GB. Please expand the memory."

**Negative one gigabyte.** Not low memory. Not insufficient memory. *Negative.* The installer's own RAM-detection call was failing outright on this machine, and whatever code was supposed to handle that gracefully instead printed the error as if it were a number. So we did the only reasonable thing: we taught Windows to lie about RAM too. And since we were already in there, VRAM and the graphics card's name joined the lie.

## 🎢 The making-of (a comedy in two guesses and one dropdown)

**v0.1 — "Just raise the number."**
A hook on `GetPhysicallyInstalledSystemMemory` and `GlobalMemoryStatusEx`, raising whatever Windows reports, never lowering it. Shipped. Tested on the actual laptop. Result: **unchanged.** Still showed the same broken reading.

**v0.2 — "Oh. It's not low. It's broken."**
Turned out the installer's memory check wasn't reading a small number — it was reading a *failed* call and printing the failure as `-1G`. Our hook had been faithfully respecting "don't lower a real reading," except there *was* no real reading to respect. Fixed: when the real call fails, hand back the fake number anyway. Also learned, the hard way, that a checker window already open before you press "Turn ON" will happily keep showing you yesterday's lie — close and reopen it.

**v0.3 — "While you're in there, what about the GPU?"**
A screenshot showed the NVIDIA driver check passing fine (RTX 3070, 8192 MB) — so the real blocker turned out to be RAM alone, but better safe than sorry: added a graphics-card picker (RTX 3060 up to RTX A6000) that sets both the reported VRAM *and* the reported card name via NVML, with each entry showing its VRAM right in the dropdown, exactly as requested.

**Then Windows Defender got involved.**
Deleted the file. Called it a trojan. Which is fair, honestly — a DLL that injects itself into other processes and rewrites what they think about their own hardware is *exactly* the shape of a credential stealer, as far as a heuristic scanner is concerned. The fix wasn't code, it was a folder exclusion. Same conversation we'd already had with its sibling app.

**v0.4 — "Bring over everything from the charger app."**
Four switchable themes (color/typography/surface changes rather than the charger's full frosted-glass treatment — this window is a lot smaller). Fifteen languages, Arabic in both its Egyptian and Modern Standard forms, right-to-left where it matters. A developer credit link. A background update check that downloads and verifies a new build quietly but — unlike its older sibling — **always asks before installing it**, never silently. A "Request feature or assistance" button, which also asks first before opening WhatsApp. And, for the first time, a real installer instead of a hand-run portable `.exe`.

## ⚠️ What this is and isn't

- It changes the **numbers certain Windows and NVIDIA calls report**. It does not add RAM, add VRAM, or change what your hardware can actually do.
- Getting past an installer's minimum-spec check does not mean the software will run well. If the real requirement reflects an actual workload limit, expect it to still be slow, or to crash, once you hit that limit for real.
- Use it only on your own machine, on software you're licensed to use. It doesn't bypass licensing, security, or copy protection — it bypasses a hardware-detection gate.
- It's unsigned, so Windows SmartScreen and antivirus will be suspicious of it, correctly, for the reasons above. "More info → Run anyway," or add a folder exclusion.

## 📦 Install

Download the installer from the [latest release](https://github.com/ahmadadelz1/virtual-specs/releases/latest), run it, accept the admin prompt, Install → Finish.

Or, from PowerShell:

```powershell
irm https://raw.githubusercontent.com/ahmadadelz1/virtual-specs/main/install.ps1 | iex
```

Flags: `-NoRun` (download + verify the installer only), `-Silent` (run it silently with `/S`).

## 🖱️ Use

1. Open **Virtual Specs** (as administrator).
2. Set the RAM to report, pick a graphics card (its VRAM fills in automatically) or choose Custom and type your own VRAM.
3. Press **Turn ON**.
4. Start the installer/checker you're working around. If it was already open, close and reopen it.
5. Turn it off, or just close the window, when you're done.

## 🎨 Themes & 🌐 Language

Click **Themes** for Flat (default), Neubrutalism, Brutalist, or Material. Click **Language** for English (default), عربي مصري, عربي فصحى, Español, Français, Deutsch, Português, Русский, Türkçe, 中文, 日本語, हिन्दी, Italiano, Bahasa Indonesia, or 한국어. Both choices are remembered.

## 🔧 Building from source

See [`src/BUILD.md`](src/BUILD.md).

## 📜 Changelog

See [`CHANGELOG.md`](CHANGELOG.md).

## 🤝 Support

Click **Request feature or assistance** in the app (it'll confirm before opening WhatsApp), or message [Dr Ahmad Adel on Facebook](https://www.facebook.com/AhmadAdelZ1/).

## License

[MIT](LICENSE)
