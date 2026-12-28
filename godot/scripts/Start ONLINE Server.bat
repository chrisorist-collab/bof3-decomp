@echo off
setlocal
cd /d "%~dp0"
if not "%~1"=="" set "BOF3_ONLINE_MEDIA=%~1"
if not defined BOF3_ONLINE_MEDIA if exist "%~dp0starter-media.txt" set /p BOF3_ONLINE_MEDIA=<"%~dp0starter-media.txt"
if not defined BOF3_ONLINE_MEDIA if not "%BOF3_ONLINE_RETAIL_ONLY%"=="1" set /p "BOF3_ONLINE_MEDIA=Enter the original US disc folder or CUE/BIN path: "
rem Existing local port 7000, existing normal account store; F1 for local development.
if not defined BOF3_ONLINE_PLAYTEST set "BOF3_ONLINE_PLAYTEST=1"
"%~dp0runtime\BOF3-Online-Playtest.exe" --headless -- --online-server
