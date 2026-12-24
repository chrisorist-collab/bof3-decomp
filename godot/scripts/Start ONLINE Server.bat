@echo off
setlocal
cd /d "%~dp0"
"%~dp0runtime\BOF3-Online-Playtest.exe" --headless -- --online-server
