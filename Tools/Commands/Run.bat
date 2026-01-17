@echo off
setlocal

set BUILD_DIR=.\Build
set BIN_DIR=!BUILD_DIR!\Bin
set OUTPUT_FILE=Crowd.exe

if not exist "%BIN_DIR%\%OUTPUT_FILE%" (
    echo Error: Executable not found. Run 'pros build' first.
    exit /b 1
)

echo Running Crowd...
cd "%BIN_DIR%"
".\%OUTPUT_FILE%"
cd ..\..

endlocal