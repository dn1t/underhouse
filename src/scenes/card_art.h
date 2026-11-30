#ifndef CARD_ART_H
#define CARD_ART_H

#include "core/hand.h"
#include "core/joker.h"

#define ART_ROWS 3

// 7칸짜리 그림 3줄
const char *const *card_art_joker(JokerId id);
const char *const *card_art_constellation(HandType type);

#endif
