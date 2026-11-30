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
  int repeated; // 반복 금지 규칙에 걸려 0점이면 1
};

struct ScoreInput {
  const int *levels;
  const struct Joker *jokers;
  int joker_count;
  int hands;
  int discards;
  int money;
  int rules;
  Suit sealed_suit;
  const int *used_hands;
};

struct Score score_hand(const struct Card *cards, int count,
                        const struct ScoreInput *input);

#endif
