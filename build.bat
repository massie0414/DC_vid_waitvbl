@echo off
rem Run make inside the DreamSDK (C:\DreamSDK) environment.
rem Usage: build.bat [all^|cdi^|run^|run-cdi^|clean]
setlocal
set DREAMSDK_HOME=C:\DreamSDK
set TARGET=%1
if "%TARGET%"=="" set TARGET=all
set "CHERE_INVOKING=1"
set "MSYSTEM=MSYS"
"%DREAMSDK_HOME%\usr\bin\bash.exe" -l -c "cd \"$(cygpath -u '%~dp0')\" && source /opt/toolchains/dc/kos/environ.sh && make %TARGET%"
endlocal
