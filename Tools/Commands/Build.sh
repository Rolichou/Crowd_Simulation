#!/bin/bash

# 1. Vérifier si l'argument principal est "build"
if [ "$1" != "build" ]; then
    echo "Usage: $0 build [compiler] [debug|release] [clean]"
    exit 1
fi

# --- CONFIGURATION DU COMPILATEUR ET DU MODE ---
COMPILER="${2:-clang++}"
MODE="${3:-release}"

if [ "$MODE" = "debug" ]; then
    CFLAGS="-g -O0 -std=c++20"
else
    CFLAGS="-O2 -std=c++20"
    MODE="release"
fi

echo "Building with $COMPILER in $MODE mode..."

# --- DEFINITION DES DOSSIERS ---
SRC_DIR="./Sources"
IMGUI_DIR="./external/imgui"
OBJ_DIR="./Build/Obj"
BIN_DIR="./Build/Bin"
RES_DIR="./Resources"

# Chemins pour SDL3 (Adaptés pour Linux/macOS via pkg-config ou chemins standards)
# Sur Linux, il est souvent préférable d'utiliser : $(pkg-config --cflags sdl3)
INCLUDE_DIR="/usr/local/include/SDL3"
LIB_DIR="/usr/local/lib"
OUT="Crowd"

# --- NETTOYAGE ET PREPARATION ---
if [ "$4" = "clean" ]; then
    if [ -d "$OBJ_DIR" ]; then
        rm -rf "$OBJ_DIR"
        echo "Mode clean: Dossier des objets nettoye."
    fi
fi

mkdir -p "$OBJ_DIR"
mkdir -p "$BIN_DIR"

OBJ_FILES=""

# --- 1. COMPILATION D'IMGUI (COEUR + BACKENDS) ---
# Correspond à la boucle ImGui du fichier .bat
if [ -d "$IMGUI_DIR" ]; then
    echo "Compiling ImGui sources..."
    for cpp_file in "$IMGUI_DIR"/*.cpp; do
        if [ -f "$cpp_file" ]; then
            base=$(basename "$cpp_file" .cpp)
            o_file="$OBJ_DIR/$base.o"
            
            # Compilation si l'objet n'existe pas (similaire au .bat)
            if [ ! -f "$o_file" ]; then
                echo "[ImGui] $(basename "$cpp_file")"
                $COMPILER -c "$cpp_file" -I "$IMGUI_DIR" -I "$INCLUDE_DIR" $CFLAGS -o "$o_file"
                if [ $? -ne 0 ]; then
                    echo "Erreur lors de la compilation de $(basename "$cpp_file")"
                    exit 1
                fi
            fi
            OBJ_FILES="$OBJ_FILES $o_file"
        fi
    done
else
    echo "Warning: ImGui directory not found at $IMGUI_DIR"
fi

# --- 2. COMPILATION DES SOURCES DU PROJET (RECURSIF) ---
echo "Compiling project sources..."
# Utilisation de find pour la récursivité comme dans le .bat
for cpp_file in $(find "$SRC_DIR" -name "*.cpp"); do
    base=$(basename "$cpp_file" .cpp)
    o_file="$OBJ_DIR/$base.o"
    
    echo "[Project] $(basename "$cpp_file")"
    $COMPILER -c "$cpp_file" -I "$SRC_DIR" -I "$INCLUDE_DIR" -I "$IMGUI_DIR" $CFLAGS -o "$o_file"
    if [ $? -ne 0 ]; then
        echo "Erreur lors de la compilation de $(basename "$cpp_file")"
        exit 1
    fi
    OBJ_FILES="$OBJ_FILES $o_file"
done

# --- 3. LIAISON FINALE (LINKING) ---
echo "Linking executable..."
# Note : Les flags Windows (-luser32, etc.) sont retirés car spécifiques à MSVC/MinGW
$COMPILER $OBJ_FILES -L "$LIB_DIR" -lSDL3 $CFLAGS -o "$BIN_DIR/$OUT"

if [ $? -ne 0 ]; then
    echo "Erreur critique lors du Linking."
    exit 1
fi

# --- 4. COPIE DES RESSOURCES ---
if [ -d "$RES_DIR" ]; then
    echo "Copying resources to binary folder..."
    cp -R "$RES_DIR/"* "$BIN_DIR/" 2>/dev/null
fi

echo -e "\nBuild completed successfully: $BIN_DIR/$OUT"
exit 0