# Building from source

Built with MinGW-w64 cross-compilers (on Linux) or MSYS2 MinGW (on Windows), plus
[MinHook](https://github.com/TsudaKageyu/minhook) for the API hooks and
[NSIS](https://nsis.sourceforge.io/) for the installer.

```sh
MH=/path/to/minhook; MHSRC="$MH/src/hook.c $MH/src/buffer.c $MH/src/trampoline.c"
# hook DLL
x86_64-w64-mingw32-gcc -O2 -shared -s -static -I$MH/include -o VirtualSpecsHook64.dll hook.c $MHSRC $MH/src/hde/hde64.c -luser32
# control window
python3 gen_i18n.py                 # regenerates i18n.h from the translation table at the top of the script
x86_64-w64-mingw32-windres app.rc -O coff -o app.res
x86_64-w64-mingw32-g++ -O2 -s -static -municode -mwindows -std=c++14 -o VirtualSpecs.exe app.cpp app.res \
  -luser32 -lgdi32 -lwininet -lcrypt32 -ladvapi32 -lshell32
# installer (needs VirtualSpecs.exe, VirtualSpecsHook64.dll, README.txt, CHANGELOG.txt in ./stage)
makensis installer.nsi
```

To change or add a translation, edit the dictionary at the top of `gen_i18n.py` and re-run it;
it regenerates `i18n.h`, which `app.cpp` includes directly.
