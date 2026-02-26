#!/bin/bash

FRAME_RATE=10
OUT_FILE="out/env.mp4"
PATTERN="out/*.pbm"

if [[ ! -z $1 ]]; then
    FRAME_RATE=$1
fi

if [[ ! -z $2 ]]; then
    OUT_FILE=$2
fi

echo "Generating video ..."

ffmpeg -loglevel error -y -framerate "$FRAME_RATE" -pattern_type glob -i "$PATTERN" "$OUT_FILE"

if [ $? -eq 0 ]; then
    echo "Writted file at : $OUT_FILE"
else
    echo "Error while writting file."
fi
