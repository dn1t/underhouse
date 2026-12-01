#ifndef SCENES_H
#define SCENES_H

#include "game.h"

void title_update(struct Game *game);
void intro_update(struct Game *game);
void blind_update(struct Game *game);
void round_update(struct Game *game);
void result_update(struct Game *game);
void shop_update(struct Game *game);
void game_over_update(struct Game *game);
void ending_update(struct Game *game);

#endif
