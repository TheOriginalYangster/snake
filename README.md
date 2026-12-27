# Snake in C

Snake, written from scratch in C for macOS. No engine and no third-party
libraries, only what ships with the OS. The point is to learn and have fun.

## Layout

| Path | What goes there |
|---|---|
| `warmup/` | Tiny terminal programs for learning C basics |
| `src/` | The game |
| `build/` | Compiled output (ignored by git) |
| `ROADMAP.md` | The steps, with a checklist |

Files to create in `src/` as you reach them:

- `mac_main.m`: window, keyboard, timing, showing pixels. The only file that touches Apple's APIs.
- `game.h`: what the two sides share (input, pixel buffer, game state).
- `game.c`: all of Snake. Plain C, no Apple headers.

## Decisions

- **Pixels:** the game fills an array with one 32-bit number per pixel. Pixel `(x, y)` is at index `y * width + x`.
- **Screen:** 320x180, scaled up by whole numbers so pixels stay sharp.
- **Grid:** 10x10 pixel cells, so 32 cells wide and 18 tall.
- **Color:** black and white only.
- **Memory:** fixed-size arrays, no `malloc` in the game.
- **Snake body:** a ring buffer. At most 32 * 18 = 576 cells.

## Compiling

Mac's `clang` is the compiler and `lldb` is the debugger. Useful flags:

| Flag | Why |
|---|---|
| `-std=c11` | Pick a specific version of C |
| `-Wall -Wextra` | Turn on warnings. Treat them like TypeScript errors |
| `-g` | Include line numbers for errors and the debugger |
| `-fsanitize=address,undefined` | Stop with a report on most bad memory accesses |
| `-o build/name` | Where to put the program |
| `-framework Cocoa` | Link Apple's window library (from step 2 on) |

To compile and run a warm-up called `warmup/hello.c`:

```bash
mkdir -p build
clang -std=c11 -Wall -Wextra -g -fsanitize=address,undefined warmup/hello.c -o build/hello
./build/hello
```
