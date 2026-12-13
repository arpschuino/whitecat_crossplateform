@echo off
rem ============================================================
rem WhiteCat — compilation Linux depuis Windows, via WSL (Ubuntu).
rem Utilise la distribution WSL par defaut et le dossier de CE script
rem (plus de chemin en dur). Sous Linux natif : setup_linux.sh puis
rem make -f Makefile.linux -j4 (voir README).
rem Premiere fois dans WSL : bash setup_linux.sh (paquets + RtMidi + fichiers d'execution).
rem ============================================================
set "WIN_DIR=%~dp0"
if "%WIN_DIR:~-1%"=="\" set "WIN_DIR=%WIN_DIR:~0,-1%"
wsl bash -c "cd \"$(wslpath '%WIN_DIR%')\" && make -f Makefile.linux clean && make -f Makefile.linux -j4"
