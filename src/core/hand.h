#ifndef HAND_H
#define HAND_H

#include "card.h"

typedef enum {
  HAND_HIGH,
  HAND_PAIR,
  HAND_TWO_PAIR,
  HAND_THREE,
  HAND_STRAIGHT,
  HAND_FLUSH,
  HAND_FULL_HOUSE,
  HAND_FOUR,
  HAND_STRAIGHT_FLUSH,
  HAND_COUNT
} HandType;

HandType hand_evaluate(const struct Card *cards, int count);
void hand_mark_scoring(const struct Card *cards, int count, HandType type,
                       int scoring[]);
int hand_contains(HandType type, HandType part);
int hand_chips(HandType type, int level);
int hand_mult(HandType type, int level);
const char *hand_name(HandType type);

#endif
