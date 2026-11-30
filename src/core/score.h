#ifndef SCORE_H
#define SCORE_H

#include "card.h"
#include "hand.h"

struct Score {
  HandType type;
  int level;
  long long chips;
  long long mult;
  long long total;
};

struct Score score_hand(const struct Card *cards, int count,
                        const int levels[]);

#endif
