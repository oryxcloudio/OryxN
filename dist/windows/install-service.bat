@echo off
rem Installs OryxN as a Windows service that runs headless as LocalSystem. From an elevated prompt:
rem   install-service.bat ["C:\Program Files\OryxN\OryxN.exe"]
rem The service runs as SYSTEM, so OryxN.exe must sit in a folder only administrators can write:
rem install OryxN for all users (Program Files), not for one user under AppData.
setlocal

set "EXE=%~1"
if not defined EXE set "EXE=%ProgramFiles%\OryxN\OryxN.exe"
if not exist "%EXE%" (
    echo OryxN.exe not found: "%EXE%"
    exit /b 1
)
fltmc >nul 2>&1 || (
    echo Run this from an elevated Command Prompt.
    exit /b 1
)
sc.exe query OryxN >nul 2>&1 && (
    echo The OryxN service already exists; run uninstall-service.bat first.
    exit /b 1
)

rem No --data-dir: in service mode OryxN uses ProgramData\OryxN and creates it for SYSTEM and Administrators only.
sc.exe create OryxN binPath= "\"%EXE%\" --headless --service" start= delayed-auto obj= LocalSystem DisplayName= "OryxN (headless)" || exit /b 1
sc.exe description OryxN "OryxN proxy manager without a window; manage it with thronectl."
rem A crash or any non-zero exit (75: restart requested) restarts the service; the failure count resets after a day.
sc.exe failure OryxN reset= 86400 actions= restart/3000/restart/10000/restart/60000
sc.exe failureflag OryxN 1
sc.exe start OryxN
