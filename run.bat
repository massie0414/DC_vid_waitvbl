@echo off
rem Launch the sample in the Flycast emulator.
rem Usage: run.bat [cdi^|elf]   (default: cdi)
rem Builds the image with build.bat first if it does not exist yet.
setlocal
set FLYCAST=C:\flycast\flycast.exe
set KIND=%1
if "%KIND%"=="" set KIND=cdi

if /i "%KIND%"=="cdi" (
    set IMAGE=%~dp0vid_waitvbl.cdi
    set BUILD_TARGET=cdi
) else if /i "%KIND%"=="elf" (
    set IMAGE=%~dp0vid_waitvbl.elf
    set BUILD_TARGET=all
) else (
    echo Usage: run.bat [cdi^|elf]
    exit /b 1
)

if not exist "%FLYCAST%" (
    echo Flycast not found: %FLYCAST%
    exit /b 1
)

if not exist "%IMAGE%" (
    echo %IMAGE% not found. Building...
    call "%~dp0build.bat" %BUILD_TARGET%
    if not exist "%IMAGE%" (
        echo Build failed.
        exit /b 1
    )
)

echo Starting Flycast: %IMAGE%
start "" /D "C:\flycast" "%FLYCAST%" "%IMAGE%"
endlocal
