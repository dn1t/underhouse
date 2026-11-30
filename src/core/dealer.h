#ifndef DEALER_H
#define DEALER_H

#include "card.h"

// 규칙 여러 개를 | 로 묶을 수 있다
enum {
  RULE_NONE = 0,
  RULE_SUIT_SEAL = 1,
  RULE_FORCE_FIVE = 2,
  RULE_NO_DISCARD = 4,
  RULE_FACE_SEAL = 8,
  RULE_NO_REPEAT = 16,
  RULE_SMALL_HAND = 32,
  RULE_ONE_HAND = 64
};

struct Dealer {
  const char *name;
  int rules;
  const char *rule_text;
  const char *enter_line;
  const char *lose_line;
};

const struct Dealer *dealer_regular(void);
const struct Dealer *dealer_boss(int floor);
int dealer_is_sealed(int rules, Suit sealed_suit, struct Card card);

#endif
