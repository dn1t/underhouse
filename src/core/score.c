#include "score.h"

#define MAX_CARDS 5

struct Score score_hand(const struct Card *cards, int count,
                        const struct ScoreInput *input) {
  struct Score score;
  int scoring[MAX_CARDS];
  int scoring_count = 0;

  score.type = hand_evaluate(cards, count);
  score.level = input->levels[score.type];
  score.chips = hand_chips(score.type, score.level);
  score.mult = hand_mult(score.type, score.level);

  hand_mark_scoring(cards, count, score.type, scoring);
  for (int i = 0; i < count; i++) {
    if (!scoring[i])
      continue;

    scoring_count++;
    if (dealer_is_sealed(input->rules, input->sealed_suit, cards[i]))
      scoring[i] = 0;
    else
      score.chips += card_chips(cards[i]);
  }

  struct JokerContext context = {
      .type = score.type,
      .cards = cards,
      .scoring = scoring,
      .count = count,
      .scoring_count = scoring_count,
      .hands = input->hands,
      .discards = input->discards,
      .money = input->money,
  };
  for (int i = 0; i < input->joker_count; i++)
    joker_apply(&input->jokers[i], &context, &score.chips, &score.mult);

  score.total = score.chips * score.mult;
  score.repeated =
      (input->rules & RULE_NO_REPEAT) && input->used_hands[score.type];
  if (score.repeated)
    score.total = 0;
  return score;
}
