@echo off
setlocal
if "%~1"=="" (
 powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Launch-ModStack.ps1" -Mode Server
) else (
 powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Launch-ModStack.ps1" -Mode Server -OrderFile "%~1" %2 %3 %4
)
if errorlevel 1 pause
