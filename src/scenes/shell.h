#ifndef SHELL_H
#define SHELL_H

#include "game.h"

#define SHELL_ROWS 28
#define SHELL_COLS 55

void shell_draw(const struct Game *game, const char *key_guide);
void shell_draw_key_guide(const char *key_guide);
void shell_draw_center(int row, const char *color, const char *text);

#endif
