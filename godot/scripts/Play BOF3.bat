@echo off
setlocal
cd /d "%~dp0"
if not defined BOF3_ONLINE_PLAYTEST set "BOF3_ONLINE_PLAYTEST=1"
start "" "%~dp0runtime\BOF3-Online-Playtest.exe" %*
