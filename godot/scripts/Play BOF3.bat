@echo off
setlocal
cd /d "%~dp0"
start "" "%~dp0runtime\BOF3-Online-Playtest.exe" %*
