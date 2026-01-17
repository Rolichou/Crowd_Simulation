#!/bin/bash

BUILD_DIR="Build"
BIN_DIR="$BUILD_DIR/Bin"
OUTPUT_FILE="Crowd"

if [ ! -f "$BIN_DIR/$OUTPUT_FILE" ]; then
    echo "Error: Executable not found. Run 'pros build' first."
    exit 1
fi

echo "Running Crowd..."
cd "$BIN_DIR"
./"$OUTPUT_FILE"
cd ../..