#!/bin/bash

# -------------------------------------------------------------
# Small script to make exe run faster with setted configuration
# --------------------------------------------------------------

# Constants
SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)
BIN_DIR="$SCRIPT_DIR/../bin"
BIN_NAME="main"
BIN_PATH="$BIN_DIR/$BIN_NAME"

# Get config env vars
source $SCRIPT_DIR/config.sh

# Run exe
$BIN_PATH
