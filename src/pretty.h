#pragma once
#include <stdint.h>
#include "game.h"

/**
 * Pretty mode: draws the game as pixel art, over whatever is in `pixels`.
 * It only looks at the game, it never changes it.
 *
 * Call it after update_game_display(), with the same direction.
 *
 * @param pixels SCREEN_WIDTH * SCREEN_HEIGHT colors
 */
void pretty_draw(uint32_t *pixels, const Snake *snake, int direction);
