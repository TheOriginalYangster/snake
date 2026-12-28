#!/bin/sh
# ./compile-web.sh     builds the browser version into docs/
# To try it: python3 -m http.server -d docs, then open http://localhost:8000
set -e

emcc -std=c11 -Wall -Wextra -O2 \
    src/web_main.c \
    src/game.c \
    src/screens.c \
    src/pretty.c \
    -sEXPORTED_RUNTIME_METHODS=HEAPU32 \
    -sENVIRONMENT=web \
    -o docs/game.js
