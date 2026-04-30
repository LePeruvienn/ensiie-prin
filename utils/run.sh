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


echo "-------- ENV CONFIG ---------"
echo "- nb_particules   [ $nb_particules ] "
echo "- rayon_particule [ $rayon_particule ] "
echo "- nb_sources      [ $nb_sources ] "
echo "- force_sources   [ $force_sources ] "
echo "- env_width       [ $env_width ] "
echo "- env_height      [ $env_height ] "
echo "- env_length      [ $env_length ] "
echo "- nb_iteration    [ $nb_iteration ] "
echo "- iteration_dt    [ $iteration_dt ] "
echo "- loi             [ $loi ] "
echo "-----------------------------"

# Run exe
$BIN_PATH
