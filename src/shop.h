#ifndef SHOP_H
#define SHOP_H

#include "game.h"

void shop_open(struct Game *game);
void shop_move_cursor(struct Game *game, int step);
void shop_buy(struct Game *game);
void shop_sell(struct Game *game);
void shop_reorder(struct Game *game, int step);
void shop_reroll(struct Game *game);

int shop_sell_price(JokerId id);
const char *shop_constellation_name(HandType type);

#endif
