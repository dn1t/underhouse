#include "score.h"
#include "dealer.h"

#include <stdio.h>

#define MAX_CARDS 5

// 지금까지의 칩과 배수로 한 줄을 추가한다. text는 부르는 쪽에서 채운다
static char *add_step(struct Score *score, StepKind kind) {
  struct ScoreStep *step = &score->steps[score->step_count];

  step->kind = kind;
  step->chips = score->chips;
  step->mult = score->mult;
  score->step_count++;
  return step->text;
}

static void add_card(struct Score *score, struct Card card, int sealed) {
  const char *rank = card_rank_text(card.rank);
  const char *suit = card_suit_text(card.suit);

  if (sealed) {
    snprintf(add_step(score, STEP_SEALED), TEXT_SIZE, "%s%s 봉인", rank, suit);
    return;
  }

  score->chips += card_chips(card);
  snprintf(add_step(score, STEP_CHIPS), TEXT_SIZE, "%s%s 칩 +%d", rank, suit,
           card_chips(card));
}

static void add_joker(struct Score *score, const struct Joker *joker,
                      const struct JokerContext *context) {
  const char *name = joker_info(joker->id)->name;
  long long chips = score->chips;
  long long mult = score->mult;

  joker_apply(joker, context, &score->chips, &score->mult);

  if (score->chips != chips)
    snprintf(add_step(score, STEP_CHIPS), TEXT_SIZE, "%s 칩 +%lld", name,
             score->chips - chips);
  else if (score->mult == mult)
    return;
  else if (joker_multiplies(joker->id))
    snprintf(add_step(score, STEP_TIMES), TEXT_SIZE, "%s 배수 x%lld", name,
             score->mult / mult);
  else
    snprintf(add_step(score, STEP_MULT), TEXT_SIZE, "%s 배수 +%lld", name,
             score->mult - mult);
}

struct Score score_hand(const struct Card *cards, int count,
                        const struct ScoreInput *input) {
  struct Score score;
  int scoring[MAX_CARDS];
  int scoring_count = 0;

  score.type = hand_evaluate(cards, count);
  score.level = input->levels[score.type];
  score.chips = hand_chips(score.type, score.level);
  score.mult = hand_mult(score.type, score.level);

  score.step_count = 0;
  snprintf(add_step(&score, STEP_HAND), TEXT_SIZE, "%s Lv.%d",
           hand_name(score.type), score.level);

  hand_mark_scoring(cards, count, score.type, scoring);
  for (int i = 0; i < count; i++) {
    if (!scoring[i])
      continue;

    scoring_count++;
    int sealed = dealer_is_sealed(input->rules, input->sealed_suit, cards[i]);

    add_card(&score, cards[i], sealed);
    if (sealed)
      scoring[i] = 0;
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
    add_joker(&score, &input->jokers[i], &context);

  score.total = score.chips * score.mult;
  score.repeated =
      (input->rules & RULE_NO_REPEAT) && input->used_hands[score.type];
  if (score.repeated)
    score.total = 0;
  return score;
}
