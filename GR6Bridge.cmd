@echo off
setlocal EnableDelayedExpansion
set "HOST=%~dp0GR6VSTHost.exe"
set "MOVE=%~dp0MonitorLauncher\build\Release\MonitorLauncher.exe"

echo Starting Guitar Rig 6 shared-audio bridge on monitor 2...
for /L %%i in (1,1,6) do (
  if exist "%MOVE%" (
    "%MOVE%" "%HOST%"
  ) else (
    "%HOST%"
  )
  if !ERRORLEVEL! EQU 0 goto :done
  echo Startup attempt %%i failed; retrying in 4 seconds...
  timeout /t 4 /nobreak >nul
)
echo Could not start Guitar Rig after 6 attempts.
:done
endlocal
