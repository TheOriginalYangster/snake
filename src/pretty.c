#include "pretty.h"

// Every cell is an 11x11 picture (a "sprite"), typed out below as text.
// Each letter is a color. '.' is see-through.
//
// Each piece of snake is only drawn facing one way. The other directions come
// from flipping it, or swapping x and y.

#define SPRITE_SIZE (SCREEN_WIDTH / GRID_SIZE)
#define BODY_SIZE (GRID_SIZE * GRID_SIZE)

// Same numbers as the directions in game.c
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

typedef const char *Sprite[SPRITE_SIZE];

// ---- Sprites ----

// The head, tail and straight body face up
static const Sprite HEAD = {
    "....r.r....",
    ".....r.....",
    "...kkkkk...",
    "..kGeGeGk..",
    ".kGGGGGGGk.",
    "kGweGGGweGk",
    "kGeeGGGeeGk",
    "kGGGGGGGGGk",
    "kGGGGGGGGGk",
    ".kGGGGGGGk.",
    ".kGGGGGGGk.",
};

static const Sprite DEAD_HEAD = {
    "...........",
    "...........",
    "...kkkkk...",
    "..kGeGeGk..",
    ".kGGGGGGGk.",
    "keGeGGGeGek",
    "kGeGGGGGeGk",
    "keGeGGGeGek",
    "kGGGGGGGGGk",
    ".kGGGGGGGk.",
    ".kGGGGGGGk.",
};

/** The whole snake, when it's one cell long. */
static const Sprite BABY = {
    "....r.r....",
    ".....r.....",
    "...kkkkk...",
    "..kGeGeGk..",
    ".kGGGGGGGk.",
    "kGweGGGweGk",
    "kGeeGGGeeGk",
    "kGGGGGGGGGk",
    ".kGGGGGGGk.",
    "..kkGGGkk..",
    "....kkk....",
};

static const Sprite BODY = {
    ".kGGGGGGGk.",
    ".kGGGGGGGk.",
    ".kGGGGGGGk.",
    ".kGGGBGGGk.",
    ".kGGBOBGGk.",
    ".kGBOOOBGk.",
    ".kGGBOBGGk.",
    ".kGGGBGGGk.",
    ".kGGGGGGGk.",
    ".kGGGGGGGk.",
    ".kGGGGGGGk.",
};

static const Sprite TAIL = {
    ".kGGGGGGGk.",
    ".kGGGBGGGk.",
    ".kGGBOBGGk.",
    "..kGGBGGk..",
    "..kGGGGGk..",
    "..kGGGGGk..",
    "...kGBGk...",
    "...kGGGk...",
    "....kGk....",
    "....kGk....",
    ".....k.....",
};

/** Joins the cell below to the cell on the right. */
static const Sprite CORNER = {
    "...........",
    "....kkkkkkk",
    "..kkGGGGGGG",
    "..kGGGGGGGG",
    ".kGGGGBGGGG",
    ".kGGGBOBGGG",
    ".kGGBOOOBGG",
    ".kGGGBOBGGG",
    ".kGGGGBGGGG",
    ".kGGGGGGGkk",
    ".kGGGGGGGk.",
};

static const Sprite APPLE = {
    "......gg...",
    ".....bgg...",
    "..kkkbkkk..",
    ".krrrbrrrk.",
    "krwwrrrrrrk",
    "krwrrrrrrrk",
    "krrrrrrrrdk",
    "krrrrrrrrdk",
    ".krrrrrrdk.",
    "..kdrrddk..",
    "...kkkkk...",
};

static const Sprite GRASS = {
    "...........",
    "...........",
    "...........",
    "..h...h....",
    "..hh.hh....",
    "...h.h.....",
    "...........",
    "...........",
    "...........",
    "...........",
    "...........",
};

static uint32_t sprite_color(char letter) {
    switch (letter) {
        case 'k': return 0x402818; // Outline
        case 'w': return 0xF8F8F8; // Shine
        case 'e': return 0x181018; // Eyes and nostrils
        case 'G': return 0xF8C030; // Snake: gold
        case 'L': return 0xF8E888; // Snake: lit side
        case 'D': return 0xD08820; // Snake: shaded side
        case 'B': return 0xB05818; // Snake: diamond edge
        case 'O': return 0x783010; // Snake: diamond middle
        case 'r': return 0xE03030; // Apple
        case 'd': return 0xA01838; // Apple: shaded side
        case 'b': return 0x704020; // Stem
        case 'g': return 0x207830; // Leaf
        case 'h': return 0x509838; // Grass
        default: return 0xFF00FF;  // Loud pink, so a typo is easy to spot
    }
}

// ---- Drawing sprites ----

/** The letter at (x, y), or '.' if that's outside the sprite. */
static char letter_at(const Sprite sprite, int x, int y, int flip_x, int flip_y, int swap) {
    if (x < 0 || y < 0 || x >= SPRITE_SIZE || y >= SPRITE_SIZE) {
        return '.';
    }
    if (flip_x) {
        x = SPRITE_SIZE - 1 - x;
    }
    if (flip_y) {
        y = SPRITE_SIZE - 1 - y;
    }
    return swap ? sprite[x][y] : sprite[y][x];
}

static void draw_sprite(const Sprite sprite, Cell cell, int flip_x, int flip_y, int swap, uint32_t *pixels) {
    for (int y = 0; y < SPRITE_SIZE; y ++) {
        for (int x = 0; x < SPRITE_SIZE; x ++) {
            char letter = letter_at(sprite, x, y, flip_x, flip_y, swap);
            if (letter == '.') {
                continue;
            }
            // Shade after flipping, so the light always comes from the top left
            if (letter == 'G') {
                if (letter_at(sprite, x - 1, y, flip_x, flip_y, swap) == 'k' ||
                    letter_at(sprite, x, y - 1, flip_x, flip_y, swap) == 'k') {
                    letter = 'L';
                } else if (letter_at(sprite, x + 1, y, flip_x, flip_y, swap) == 'k' ||
                           letter_at(sprite, x, y + 1, flip_x, flip_y, swap) == 'k') {
                    letter = 'D';
                }
            }
            int screen_x = cell.x * SPRITE_SIZE + x;
            int screen_y = cell.y * SPRITE_SIZE + y;
            pixels[screen_y * SCREEN_WIDTH + screen_x] = sprite_color(letter);
        }
    }
}

/** Draw a sprite that was typed facing up, facing some other way. */
static void draw_facing(const Sprite sprite, Cell cell, int direction, uint32_t *pixels) {
    draw_sprite(sprite, cell, direction == RIGHT, direction == DOWN,
                direction == LEFT || direction == RIGHT, pixels);
}

// ---- Snake ----

/** Body cell number i, where 0 is the head. */
static Cell body_cell(const Snake *snake, int i) {
    return snake->points[(snake->head - i + BODY_SIZE) % BODY_SIZE];
}

/** Which way you'd step to get from one cell to the cell next to it. */
static int direction_to(Cell from, Cell to) {
    // One step right is 1. Or, going off the edge, it's 0 - 15 = -15, which also
    // comes out as 1 here
    if ((to.x - from.x + GRID_SIZE) % GRID_SIZE == 1) {
        return RIGHT;
    }
    if ((from.x - to.x + GRID_SIZE) % GRID_SIZE == 1) {
        return LEFT;
    }
    return (to.y - from.y + GRID_SIZE) % GRID_SIZE == 1 ? DOWN : UP;
}

static void draw_snake(const Snake *snake, int direction, uint32_t *pixels) {
    Cell head = body_cell(snake, 0);
    if (snake->size == 1) {
        draw_facing(BABY, head, direction, pixels);
        return;
    }

    for (int i = 1; i < snake->size; i ++) {
        Cell cell = body_cell(snake, i);
        int to_head = direction_to(cell, body_cell(snake, i - 1));
        if (i == snake->size - 1) {
            draw_facing(TAIL, cell, to_head, pixels);
            continue;
        }

        int to_tail = direction_to(cell, body_cell(snake, i + 1));
        int head_is_sideways = to_head == LEFT || to_head == RIGHT;
        int tail_is_sideways = to_tail == LEFT || to_tail == RIGHT;
        if (head_is_sideways == tail_is_sideways) {
            draw_facing(BODY, cell, to_head, pixels);
        } else {
            int flip_x = to_head == LEFT || to_tail == LEFT;
            int flip_y = to_head == UP || to_tail == UP;
            draw_sprite(CORNER, cell, flip_x, flip_y, 0, pixels);
        }
    }

    // The head points away from the neck
    int facing = direction_to(body_cell(snake, 1), head);
    draw_facing(game_state == 2 ? DEAD_HEAD : HEAD, head, facing, pixels);
}

// ---- Ground ----

static void draw_ground(uint32_t *pixels) {
    for (int y = 0; y < SCREEN_HEIGHT; y ++) {
        for (int x = 0; x < SCREEN_WIDTH; x ++) {
            int checker = (x / SPRITE_SIZE + y / SPRITE_SIZE) % 2;
            pixels[y * SCREEN_WIDTH + x] = checker ? 0x80C858 : 0x78C050;
        }
    }
    for (int y = 0; y < GRID_SIZE; y ++) {
        for (int x = 0; x < GRID_SIZE; x ++) {
            // Scattered looking, but the same every time
            if ((x * 7 + y * 13 + x * y * 3) % 11 == 0) {
                draw_sprite(GRASS, (Cell){x, y}, y % 2, 0, 0, pixels);
            }
        }
    }
}

// ---- Message box ----

#define LETTER_WIDTH 5
#define LETTER_HEIGHT 7
#define LETTER_SCALE 2

static const char *const *letter_rows(char letter) {
    static const char *const Y[] = {"#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.."};
    static const char *const O[] = {".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."};
    static const char *const U[] = {"#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."};
    static const char *const W[] = {"#...#", "#...#", "#...#", "#.#.#", "#.#.#", "##.##", "#...#"};
    static const char *const I[] = {".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###."};
    static const char *const N[] = {"#...#", "##..#", "##..#", "#.#.#", "#..##", "#..##", "#...#"};
    static const char *const L[] = {"#....", "#....", "#....", "#....", "#....", "#....", "#####"};
    static const char *const S[] = {".####", "#....", "#....", ".###.", "....#", "....#", "####."};
    static const char *const E[] = {"#####", "#....", "#....", "####.", "#....", "#....", "#####"};
    static const char *const BANG[] = {"..#..", "..#..", "..#..", "..#..", "..#..", ".....", "..#.."};
    static const char *const SPACE[] = {".....", ".....", ".....", ".....", ".....", ".....", "....."};
    switch (letter) {
        case 'Y': return Y;
        case 'O': return O;
        case 'U': return U;
        case 'W': return W;
        case 'I': return I;
        case 'N': return N;
        case 'L': return L;
        case 'S': return S;
        case 'E': return E;
        case '!': return BANG;
        default: return SPACE;
    }
}

static void fill(int left, int top, int width, int height, uint32_t color, uint32_t *pixels) {
    for (int y = top; y < top + height; y ++) {
        for (int x = left; x < left + width; x ++) {
            pixels[y * SCREEN_WIDTH + x] = color;
        }
    }
}

static void draw_text(const char *text, int left, int top, uint32_t color, uint32_t *pixels) {
    for (int i = 0; text[i] != '\0'; i ++) {
        const char *const *rows = letter_rows(text[i]);
        for (int y = 0; y < LETTER_HEIGHT; y ++) {
            for (int x = 0; x < LETTER_WIDTH; x ++) {
                if (rows[y][x] == '#') {
                    fill(left + (i * (LETTER_WIDTH + 1) + x) * LETTER_SCALE, top + y * LETTER_SCALE,
                         LETTER_SCALE, LETTER_SCALE, color, pixels);
                }
            }
        }
    }
}

/** A text box across the bottom, or the top if the head is in the way. */
static void draw_message(const char *text, Cell head, uint32_t *pixels) {
    int left = 6;
    int width = SCREEN_WIDTH - 12;
    int height = 38;
    int top = head.y < GRID_SIZE / 2 ? SCREEN_HEIGHT - height - 6 : 6;

    // Each layer is a smaller box on top. Two overlapping boxes clip the corners
    fill(left + 1, top, width - 2, height, 0x283048, pixels);
    fill(left, top + 1, width, height - 2, 0x283048, pixels);
    fill(left + 2, top + 2, width - 4, height - 4, 0x5888C8, pixels);
    fill(left + 5, top + 4, width - 10, height - 8, 0xF8F8F0, pixels);
    fill(left + 4, top + 5, width - 8, height - 10, 0xF8F8F0, pixels);

    draw_text(text, left + 13, top + 13, 0xC8C8B8, pixels); // Shadow
    draw_text(text, left + 12, top + 12, 0x404040, pixels);
}

// ---- The function everyone else calls ----

void pretty_draw(uint32_t *pixels, const Snake *snake, int direction) {
    draw_ground(pixels);
    if (game_state != 1) {
        draw_sprite(APPLE, food_position, 0, 0, 0, pixels);
    }
    draw_snake(snake, direction, pixels);

    if (game_state == 1) {
        draw_message("YOU WIN!", body_cell(snake, 0), pixels);
    } else if (game_state == 2) {
        draw_message("YOU LOSE!", body_cell(snake, 0), pixels);
    }
}
