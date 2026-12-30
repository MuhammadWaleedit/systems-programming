@echo off
rem Double-click to build the program and its installer.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0installer\build_installer.ps1"
set result=%errorlevel%
if not defined CI pause
exit /b %result%
