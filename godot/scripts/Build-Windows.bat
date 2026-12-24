@echo off
setlocal
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS (
 echo Visual Studio C++ tools not found.
 exit /b 1
)
call "%VS%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 exit /b 1
set "PATH=%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%VS%\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja;%PATH%"
where pwsh.exe >nul 2>&1
if not errorlevel 1 (
 pwsh.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Build-Windows.ps1" %*
) else (
 set "PSModulePath=%SystemRoot%\System32\WindowsPowerShell\v1.0\Modules;%ProgramFiles%\WindowsPowerShell\Modules"
 powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Build-Windows.ps1" %*
)
exit /b %errorlevel%
