#!/bin/bash

CURRENT_DIR=$(pwd)

# C_FILE="$CURRENT_DIR/license_check.c"
#EXECUTABLE="$CURRENT_DIR/LicWd"

# CURRENT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
EXECUTABLE="/5gsa/install/bin/LicWd"

# Define mappings for the arguments
process_name=""

if [ "$1" -eq 1 ]; then
    process_name="5gsa-udmd"
elif [ "$1" -eq 2 ]; then
    process_name="5gsa-smsf"
elif [ "$1" -eq 3 ]; then
    process_name="SMSFMapUser"
else
    echo "Invalid argument. Please provide a valid option (1, 2, or 3)."
    exit 1
fi

# Check if the executable exists
#gcc -o LicWd license_watchdog.c -lcurl -lyaml

if [ -f "$EXECUTABLE" ]; then
    echo "Compilation successful. Executing the program..."
    "$EXECUTABLE" "$1"

    if [ $? -eq 1 ]; then
        echo "License check failed. Killing process $process_name"
        pkill -f "$process_name"
    else
        echo "License check passed. No action required."
    fi
else
    echo "Error: $EXECUTABLE not found in the current directory ($CURRENT_DIR)."
    exit 1
fi
