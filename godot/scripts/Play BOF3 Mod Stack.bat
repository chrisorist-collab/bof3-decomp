@echo off
setlocal
if "%~1"=="" (
 powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Launch-ModStack.ps1" -Mode Client
) else (
 powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Launch-ModStack.ps1" -Mode Client -OrderFile "%~1" %2 %3 %4
)
if errorlevel 1 pause
