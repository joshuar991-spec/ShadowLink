#!/bin/bash

# This script automates the build process and generates the binary file for the T-Pager.

# Set the project directory
PROJECT_DIR=$(dirname "$(realpath "$0")/..")

# Build the project using PlatformIO
echo "Building the project..."
cd "$PROJECT_DIR" || exit
platformio run

# Check if the build was successful
if [ $? -ne 0 ]; then
    echo "Build failed. Please check the errors above."
    exit 1
fi

# Generate the binary file
echo "Generating binary file..."
platformio run --target upload

# Check if the binary generation was successful
if [ $? -ne 0 ]; then
    echo "Binary generation failed. Please check the errors above."
    exit 1
fi

echo "Binary file generated successfully."