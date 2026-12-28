#include <math.h>
#include "game.h"
#include "screens.h"

// Everything here is painted back to front: background, particles, then text.
// Nothing is remembered between frames. Every position is worked out from the
// frame number, so the same frame always gives the same picture.

#define WORD_HEIGHT 5
#define BLOCK 10 // Pixels per '#' in a word

/** A word as pixel art: '#' is filled, '.' is empty. */
typedef struct {
    int width;
    const char *rows[WORD_HEIGHT];
} Word;

static const Word YOU = {11, {
    "#.#.###.#.#",
    "#.#.#.#.#.#",
    ".#..#.#.#.#",
    ".#..#.#.#.#",
    ".#..###.###",
}};

static const Word WIN = {14, {
    "#...#.###.#..#",
    "#...#..#..##.#",
    "#.#.#..#..#.##",
    "#.#.#..#..#..#",
    ".#.#..###.#..#",
}};

static const Word LOSE = {15, {
    "#...###.###.###",
    "#...#.#.#...#..",
    "#...#.#.###.###",
    "#...#.#...#.#..",
    "###.###.###.###",
}};

// ---- Helpers ----

/** Set a pixel. Unlike draw_pixel(), off-screen pixels are skipped. */
static void put(int x, int y, uint32_t color, uint32_t *pixels) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;
    }
    pixels[(SCREEN_WIDTH * y) + x] = color;
}

/** Blend two colors. amount 0 gives a, 1 gives b, 0.5 is halfway. */
static uint32_t mix(uint32_t a, uint32_t b, float amount) {
    amount = fminf(fmaxf(amount, 0), 1);
    uint32_t result = 0;
    // A color is 0xRRGGBB, so blue, green and red start at bits 0, 8 and 16.
    for (int shift = 0; shift <= 16; shift += 8) {
        float from = (a >> shift) & 0xFF;
        float to = (b >> shift) & 0xFF;
        result |= (uint32_t)(from + (to - from) * amount) << shift;
    }
    return result;
}

/** A random-looking number from 0 to 999 that's always the same for the same seed. */
static int scramble(int seed) {
    uint32_t n = (uint32_t)seed * 2654435761u;
    n = (n ^ (n >> 15)) * 2246822519u;
    return (n ^ (n >> 13)) % 1000;
}

/** 1 if the word is filled at this pixel, counted from the word's top-left. */
static int word_has_pixel(const Word *word, int x, int y) {
    if (x < 0 || y < 0 || x >= word->width * BLOCK || y >= WORD_HEIGHT * BLOCK) {
        return 0;
    }
    return word->rows[y / BLOCK][x / BLOCK] == '#';
}

/**
 * Draw a word centered left to right, with a thick 3D edge and a shine.
 *
 * @param top    y of the top of the word
 * @param light  color at the top of the letters
 * @param dark   color at the bottom of the letters
 * @param edge   color of the outline and the 3D side
 * @param wave   how many pixels the letters bob up and down
 */
static void draw_word(const Word *word, int top, uint32_t light, uint32_t dark,
                      uint32_t edge, float wave, int frame, uint32_t *pixels) {
    int width = word->width * BLOCK;
    int height = WORD_HEIGHT * BLOCK;
    int left = (SCREEN_WIDTH - width) / 2;

    // Pass 0 draws the edge, pass 1 draws the letters on top of it.
    for (int pass = 0; pass < 2; pass ++) {
        for (int x = 0; x < width; x ++) {
            int bob = (int)roundf(sinf(x * 0.045f + frame * 0.12f) * wave);
            for (int y = 0; y < height; y ++) {
                if (!word_has_pixel(word, x, y)) {
                    continue;
                }
                int screen_x = left + x;
                int screen_y = top + y + bob;

                if (pass == 0) {
                    for (int j = -1; j <= 5; j ++) {
                        for (int i = -1; i <= 1; i ++) {
                            put(screen_x + i, screen_y + j, edge, pixels);
                        }
                    }
                    continue;
                }

                uint32_t color = mix(light, dark, (float)y / height);
                // Bright rim along the top of each letter
                if (!word_has_pixel(word, x, y - 1)) {
                    color = mix(color, WHITE, 0.7f);
                }
                // A diagonal shine that sweeps across every few seconds
                int shine = x + y - (frame * 4) % 400;
                if (shine > -9 && shine < 9) {
                    color = mix(color, WHITE, 0.65f);
                }
                put(screen_x, screen_y, color, pixels);
            }
        }
    }
}

// ---- Win: spinning sunburst and confetti ----

void draw_win_screen(int frame, uint32_t *pixels) {
    const uint32_t confetti_colors[] = {0xFF4D8D, 0x3DDCFF, 0xFFE14D, 0x7CFF6B, 0xFFFFFF};

    for (int y = 0; y < SCREEN_HEIGHT; y ++) {
        for (int x = 0; x < SCREEN_WIDTH; x ++) {
            float dx = x - SCREEN_WIDTH / 2.0f;
            float dy = y - SCREEN_HEIGHT / 2.0f;
            float distance = sqrtf(dx * dx + dy * dy);

            uint32_t color = mix(0x35106B, 0xE0407A, (float)y / SCREEN_HEIGHT);
            // 12 rays around the center, turning slowly
            if (sinf(atan2f(dy, dx) * 12 + frame * 0.05f) > 0) {
                color = mix(color, 0xFF9A3D, 0.4f);
            }
            // Warm glow that fades out from the center
            color = mix(color, 0xFFD36B, 0.75f - distance / 110);
            put(x, y, color, pixels);
        }
    }

    for (int i = 0; i < 90; i ++) {
        int speed = 1 + scramble(i + 200) % 3;
        int x = scramble(i) % SCREEN_WIDTH + (int)(sinf(frame * 0.08f + i) * 5);
        int y = (scramble(i + 100) + frame * speed) % (SCREEN_HEIGHT + 10) - 5;
        // Changing the width makes each piece look like it's tumbling
        int width = 1 + (int)(fabsf(sinf(frame * 0.15f + i)) * 3);
        for (int j = 0; j < 3; j ++) {
            for (int k = 0; k < width; k ++) {
                put(x + k, y + j, confetti_colors[i % 5], pixels);
            }
        }
    }

    draw_word(&YOU, 28, 0xFFFFFF, 0x7FE3FF, 0x2A0B55, 3, frame, pixels);
    draw_word(&WIN, 94, 0xFFF3A0, 0xFF9500, 0x2A0B55, 3, frame, pixels);
}

// ---- Lose: fire, embers and dripping letters ----

/** Blood running down from the bottom of the letters, with drops falling off. */
static void draw_drips(const Word *word, int top, int frame, uint32_t *pixels) {
    int left = (SCREEN_WIDTH - word->width * BLOCK) / 2;
    int bottom = top + WORD_HEIGHT * BLOCK;

    for (int column = 0; column < word->width; column ++) {
        if (word->rows[WORD_HEIGHT - 1][column] != '#') {
            continue;
        }
        int x = left + column * BLOCK + 1 + scramble(column) % 6;
        int length = 5 + scramble(column + 50) % 11;
        for (int y = 0; y < length; y ++) {
            for (int i = 0; i < 3; i ++) {
                put(x + i, bottom + y, 0x9E0B1C, pixels);
            }
        }
        put(x + 1, bottom + length, 0x9E0B1C, pixels);

        int fall = (frame * 2 + scramble(column + 80)) % 150;
        for (int y = 0; y < 3; y ++) {
            put(x + 1, bottom + length + fall + y, 0xD8182C, pixels);
        }
    }
}

void draw_lose_screen(int frame, uint32_t *pixels) {
    for (int x = 0; x < SCREEN_WIDTH; x ++) {
        // Waves of different sizes and speeds added up look like flames
        float flame = 30
            + sinf(x * 0.09f + frame * 0.13f) * 8
            + sinf(x * 0.23f - frame * 0.21f) * 6
            + sinf(x * 0.51f + frame * 0.34f) * 4;

        for (int y = 0; y < SCREEN_HEIGHT; y ++) {
            uint32_t color = mix(0x08040E, 0x5A0A14, (float)y / SCREEN_HEIGHT);
            float heat = (flame - (SCREEN_HEIGHT - y)) / flame; // 0 at the tip, 1 at the base
            if (heat > 0.5f) {
                color = mix(0xFF7A1A, 0xFFE27A, (heat - 0.5f) * 2);
            } else if (heat > 0) {
                color = mix(0xB3160F, 0xFF7A1A, heat * 2);
            }
            put(x, y, color, pixels);
        }
    }

    for (int i = 0; i < 45; i ++) {
        int speed = 1 + scramble(i + 200) % 2;
        int rise = (scramble(i + 100) + frame * speed) % SCREEN_HEIGHT;
        int x = scramble(i) % SCREEN_WIDTH + (int)(sinf(frame * 0.07f + i) * 6);
        int y = SCREEN_HEIGHT - 1 - rise;
        // Embers cool down as they rise
        uint32_t color = mix(0xFFC04D, 0x4A0A12, (float)rise / SCREEN_HEIGHT);
        put(x, y, color, pixels);
        put(x + 1, y, color, pixels);
        put(x, y + 1, color, pixels);
    }

    draw_word(&YOU, 18, 0xF4EBDD, 0x9A8C8C, 0x1A0206, 0, frame, pixels);
    draw_word(&LOSE, 80, 0xFF4A4A, 0x9E0B1C, 0x1A0206, 0, frame, pixels);
    draw_drips(&LOSE, 80, frame, pixels);
}
