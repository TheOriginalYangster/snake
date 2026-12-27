# Roadmap

Each step ends with something you can run. Commit after each one.

## 1. C warm-up (`warmup/`)

- [x] Print a line of text
- [x] Fill an array and print it with a loop, tracking the count yourself
- [x] Read one past the end of an array on purpose, and see what AddressSanitizer says
- [x] Make a `Point` struct. Change it inside a function, first passed by value, then by pointer
- [x] Split a program into two `.c` files and a `.h`
- [ ] Build a ring buffer of `Point`s: add at the head, remove from the tail, wrap around

**You're ready when** you can explain why passing by value didn't change the struct.

## 2. Black window

- [ ] Open a window that closes cleanly
- [ ] Show a pixel buffer filled with black
- [ ] Write a `build.sh` so you stop retyping the compile command

This is mostly Apple's code. Treating it as boilerplate for now is fine.

## 3. One white square

- [ ] Set a single pixel
- [ ] Write a function that fills a rectangle, without writing outside the buffer
- [ ] Draw one grid cell

## 4. Movement

- [ ] Read the arrow keys
- [ ] Move one cell per tick, on a timer that doesn't depend on the display's refresh rate
- [ ] Ignore a turn straight back the way you came

## 5. Food

- [ ] Place food on a random cell
- [ ] Detect eating it, then place it again

## 6. Growing

- [ ] Store the body in your ring buffer
- [ ] Each tick, add a head and drop the tail
- [ ] When you eat, keep the tail
- [ ] Never place food on the snake

## 7. Dying

- [ ] Hit a wall
- [ ] Hit yourself. Moving into the cell the tail is leaving should be allowed
- [ ] Restart with a key

## 8. Score

- [ ] Draw the digits 0-9 as small grids of 1s and 0s
- [ ] Show the score

## If you want more

- Speed up as you grow
- Sound
- Save the high score to a file
- Reuse the window and drawing code for a dungeon shooter
