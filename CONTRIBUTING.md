# Contributing

Thanks for helping. A few rules keep the program small and easy to review:

1. **Keep the footprint.** No C runtime, no new DLL dependencies beyond the five system DLLs, and nothing that runs (timers, threads, polling) while the program is idle. If a feature needs memory, allocate it when used and free it afterwards.
2. **Build and test before a pull request:**
   ```bat
   build.cmd
   powershell -File tests\selftest.ps1
   powershell -File tests\measure-idle.ps1
   ```
   The self-test needs an interactive desktop session. Add a check to the self-test for any new behaviour you can observe on screen.
3. **New Win32 functions** need a declaration in `src/openscreendraw.c` and an entry in the matching `src/<dll>.def`.
4. Keep the style of the surrounding code: C, four-space indents, short static functions.

Report bugs and ideas with the issue templates. For security issues see [SECURITY.md](SECURITY.md).
