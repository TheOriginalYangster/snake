#!/bin/sh
# ./compile.sh           builds and runs the game
# ./compile.sh pretty    the same, in pretty mode
# ./compile.sh name      builds and runs warmup/name.c
set -e
mkdir -p build

FLAGS="-std=c11 -Wall -Wextra -g -fsanitize=address,undefined"

if [ -n "$1" ] && [ "$1" != "pretty" ] && [ "$1" != "retro" ]; then
    clang $FLAGS "warmup/$1.c" -o "build/$1"
    "./build/$1"
else
    clang $FLAGS -framework Cocoa \
        -framework QuartzCore \
        src/mac_main.m \
        src/game.c \
        src/screens.c \
        src/pretty.c \
        -o build/snake
    ./build/snake "${1:-retro}"
fi
