#include "score.h"

#define MAX_CARDS 5

struct Score score_hand(const struct Card *cards, int count,
                        const int levels[]) {
  struct Score score;
  int scoring[MAX_CARDS];

  score.type = hand_evaluate(cards, count);
  score.level = levels[score.type];
  score.chips = hand_chips(score.type, score.level);
  score.mult = hand_mult(score.type, score.level);

  hand_mark_scoring(cards, count, score.type, scoring);
  for (int i = 0; i < count; i++) {
    if (scoring[i])
      score.chips += card_chips(cards[i]);
  }

  score.total = score.chips * score.mult;
  return score;
}
