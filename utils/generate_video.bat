@echo off

set FRAME_RATE=30
set OUT_FILE=out\env.mp4
set PATTERN=out\env-%%d.pbm

REM Arguments
if not "%1"=="" set FRAME_RATE=%1
if not "%2"=="" set OUT_FILE=%2

echo Generating video ...

ffmpeg -loglevel error -y -framerate %FRAME_RATE% -i %PATTERN% %OUT_FILE%

if %ERRORLEVEL% EQU 0 (
    echo Writted file at : %OUT_FILE%
) else (
    echo Error while writting file.
)