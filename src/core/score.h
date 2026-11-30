#ifndef SCORE_H
#define SCORE_H

#include "card.h"
#include "hand.h"
#include "joker.h"

struct Score {
  HandType type;
  int level;
  long long chips;
  long long mult;
  long long total;
};

struct ScoreInput {
  const int *levels;
  const struct Joker *jokers;
  int joker_count;
  int hands;
  int discards;
  int money;
};

struct Score score_hand(const struct Card *cards, int count,
                        const struct ScoreInput *input);

#endif
