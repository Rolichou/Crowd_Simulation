@echo off
setlocal enabledelayedexpansion

:: Vérifier si l'argument principal est "build"
if /i "%1" neq "build" (
    echo Usage: %0 build [compilateur] [debug^|release] [clean]
    exit /b 1
)

:: --- CONFIGURATION DU COMPILATEUR ET DU MODE ---
set "COMPILER=%~2"
if "%COMPILER%"=="" set "COMPILER=clang++"

set "MODE=%~3"
if /i "!MODE!"=="debug" (
    set "CFLAGS=-g -O0 -std=c++20"
) else (
    set "CFLAGS=-O2 -std=c++20"
    set "MODE=release"
)

echo Building with %COMPILER% in %MODE% mode...

:: --- DEFINITION DES DOSSIERS ---
set "SRC_DIR=.\Sources"
set "IMGUI_DIR=.\external\imgui"
set "OBJ_DIR=.\Build\Obj"
set "BIN_DIR=.\Build\Bin"
set "RES_DIR=.\Resources"

:: Chemins MSYS2/UCRT64 (A vérifier selon votre installation)
set "INCLUDE_DIR=C:\msys64\ucrt64\include\SDL3"
set "LIB_DIR=C:\msys64\ucrt64\lib"
set "OUT=Crowd.exe"

:: --- NETTOYAGE ET PREPARATION ---
if /i "%4"=="clean" (
    if exist "%OBJ_DIR%" rmdir /s /q "%OBJ_DIR%"
    echo Mode clean: Dossier des objets nettoye.
)

if not exist "%OBJ_DIR%" mkdir "%OBJ_DIR%"
if not exist "%BIN_DIR%" mkdir "%BIN_DIR%"

set "OBJ_FILES="

:: --- 1. COMPILATION D'IMGUI (COEUR + BACKENDS DANS LE MEME DOSSIER) ---
echo Compiling ImGui sources...
for %%f in ("%IMGUI_DIR%\*.cpp") do (
    set "base=%%~nf"
    set "o=%OBJ_DIR%\!base!.o"
    
    :: Compilation si l'objet n'existe pas
    if not exist "!o!" (
        echo [ImGui] %%~nxf
        "%COMPILER%" -c "%%f" -I "%IMGUI_DIR%" -I "%INCLUDE_DIR%" !CFLAGS! -o "!o!"
        if errorlevel 1 (
            echo Erreur lors de la compilation de %%~nxf
            exit /b 1
        )
    )
    set "OBJ_FILES=!OBJ_FILES! "!o!""
)

:: --- 2. COMPILATION DES SOURCES DU PROJET (RECURSIF) ---
echo Compiling project sources...
for /r "%SRC_DIR%" %%f in (*.cpp) do (
    set "base=%%~nf"
    set "o=%OBJ_DIR%\!base!.o"
    
    echo [Project] %%~nxf
    "%COMPILER%" -c "%%f" -I "%SRC_DIR%" -I "%INCLUDE_DIR%" -I "%IMGUI_DIR%" !CFLAGS! -o "!o!"
    if errorlevel 1 (
        echo Erreur lors de la compilation de %%~nxf
        exit /b 1
    )
    set "OBJ_FILES=!OBJ_FILES! "!o!""
)

:: --- 3. LIAISON FINALE (LINKING) ---
echo Linking executable...
"%COMPILER%" !OBJ_FILES! -L "%LIB_DIR%" -lSDL3 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lshell32 !CFLAGS! -o "%BIN_DIR%\%OUT%"

if errorlevel 1 (
    echo Erreur critique lors du Linking.
    exit /b 1
)

:: --- 4. COPIE DES RESSOURCES ---
if exist "%RES_DIR%" (
    echo Copying resources to binary folder...
    xcopy /E /I /Y "%RES_DIR%\*" "%BIN_DIR%\" >nul
)

echo.
echo Build completed successfully: %BIN_DIR%\%OUT%
exit /b 0

 