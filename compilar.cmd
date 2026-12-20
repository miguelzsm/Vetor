@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq tokens=*" %%d in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "DEVPATH=%%d"
if not defined DEVPATH set "DEVPATH=%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools"
call "%DEVPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
set "PARAMS=/nologo /std:c++17 /utf-8 /EHsc /permissive- /MT /W3 /wd4244 /wd4305 /wd4267 main.cpp"
set "LIBS=user32.lib gdi32.lib d2d1.lib dwrite.lib windowscodecs.lib ole32.lib uuid.lib shell32.lib dwmapi.lib comdlg32.lib winmm.lib"
if "%~1"=="test" (
    cl %PARAMS% /O2 /DVERIFY /Fe:TesteVetor.exe %LIBS% || exit /b 1
) else (
    rc /nologo vetor.rc || exit /b 1
    cl %PARAMS% /O2 /DNDEBUG /Fe:Vetor.exe vetor.res %LIBS% /link /SUBSYSTEM:WINDOWS || exit /b 1
)

