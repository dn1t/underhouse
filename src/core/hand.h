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
const char *hand_name(HandType type);

#endif
