@echo off
rem Builds OpenScreenDraw.exe (x64, no C runtime, no Windows SDK headers) with the MSVC toolset.
rem Needs Visual Studio 2022 or later, or the Build Tools, with "Desktop development with C++".
setlocal
cd /d "%~dp0"
where cl >nul 2>nul && goto build
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto novs
for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR goto novs
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul
where cl >nul 2>nul || goto novs
:build
if not exist build mkdir build
for %%L in (kernel32 user32 gdi32 shell32 advapi32) do (
  lib /nologo /machine:x64 /def:src\%%L.def /out:build\%%L.lib >nul || goto fail
)
cl /nologo /c /O2 /Oi /GS- /Gs1000000 /W3 /fp:fast /TC /Fobuild\openscreendraw.obj src\openscreendraw.c || goto fail
link /nologo /NODEFAULTLIB /ENTRY:start /SUBSYSTEM:WINDOWS /OPT:REF /OPT:ICF /MANIFEST:NO /DYNAMICBASE /NXCOMPAT ^
  /OUT:OpenScreenDraw.exe build\openscreendraw.obj build\kernel32.lib build\user32.lib build\gdi32.lib build\shell32.lib build\advapi32.lib || goto fail
echo Built %~dp0OpenScreenDraw.exe
exit /b 0
:novs
echo MSVC x64 toolset not found. Install Visual Studio Build Tools with "Desktop development with C++".
exit /b 1
:fail
echo BUILD FAILED
exit /b 1
