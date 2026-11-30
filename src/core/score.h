#ifndef SCORE_H
#define SCORE_H

#include "card.h"
#include "hand.h"
#include "joker.h"

#define MAX_STEPS 12
#define TEXT_SIZE 64

typedef enum {
  STEP_HAND,
  STEP_CHIPS,
  STEP_MULT,
  STEP_TIMES,
  STEP_SEALED
} StepKind;

// 점수 연출의 한 줄
struct ScoreStep {
  StepKind kind;
  char text[TEXT_SIZE];
  long long chips;
  long long mult;
};

struct Score {
  HandType type;
  int level;
  long long chips;
  long long mult;
  long long total;
  int repeated; // 반복 금지 규칙에 걸려 0점이면 1
  struct ScoreStep steps[MAX_STEPS];
  int step_count;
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
