#!/bin/bash

# Project configuration (edit here)

export nb_particules=500
export rayon_particule=2

export nb_sources=10
export force_sources=1

export env_width=100
export env_height=100
export env_length=100

export nb_iteration=1
export iteration_dt=100

export loi=2

# Set to 1 to print config on run 
export print_config=0

# vvvv this below is already printed in the C program
#
# echo "-------- ENV CONFIG ---------"
# echo "- nb_particules   [ $nb_particules ] "
# echo "- rayon_particule [ $rayon_particule ] "
# echo "- nb_sources      [ $nb_sources ] "
# echo "- force_sources   [ $force_sources ] "
# echo "- env_width       [ $env_width ] "
# echo "- env_height      [ $env_height ] "
# echo "- env_length      [ $env_length ] "
# echo "- nb_iteration    [ $nb_iteration ] "
# echo "- iteration_dt    [ $iteration_dt ] "
# echo "- loi             [ $loi ] "
# echo "-----------------------------"
