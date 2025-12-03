#!/bin/bash

# Define the binary file name
BINARY_FILE="shadowlink_t_pager.bin"

# Define the device port (update this to match your setup)
DEVICE_PORT="/dev/ttyUSB0"

# Check if the binary file exists
if [ ! -f "$BINARY_FILE" ]; then
    echo "Error: $BINARY_FILE not found!"
    exit 1
fi

# Flash the binary to the device
echo "Flashing $BINARY_FILE to $DEVICE_PORT..."
esptool.py --port $DEVICE_PORT write_flash -z 0x1000 $BINARY_FILE

# Check if the flashing was successful
if [ $? -eq 0 ]; then
    echo "Flashing completed successfully."
else
    echo "Error: Flashing failed."
    exit 1
fi