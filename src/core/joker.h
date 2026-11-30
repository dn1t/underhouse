#ifndef JOKER_H
#define JOKER_H

#include "card.h"
#include "hand.h"

#define MAX_JOKERS 5

typedef enum {
  JOKER_COIN_SLOT,
  JOKER_TWIN_NEON,
  JOKER_TRIANGLE,
  JOKER_HIGHWAY,
  JOKER_PAINT_BOMB,
  JOKER_EVEN_CIRCUIT,
  JOKER_MINIMALIST,
  JOKER_MASKMAN,
  JOKER_SAVER,
  JOKER_PIGGY,
  JOKER_OVERDRIVE,
  JOKER_DOUBLE_DOWN,
  JOKER_FIVE_STAR,
  JOKER_STACK_OVERFLOW,
  JOKER_TIP_JAR,
  JOKER_COUNT
} JokerId;

struct JokerInfo {
  const char *name;
  int price;
  const char *desc;
  const char *line;
};

struct Joker {
  JokerId id;
  int counter; // 스택 오버플로가 쌓은 배수
};

// 조커 효과를 계산할 때 필요한 정보
struct JokerContext {
  HandType type;
  const struct Card *cards;
  const int *scoring; // 봉인된 카드는 0
  int count;
  int scoring_count; // 봉인된 카드도 포함
  int hands;
  int discards;
  int money;
};

const struct JokerInfo *joker_info(JokerId id);
int joker_multiplies(JokerId id);
void joker_apply(const struct Joker *joker, const struct JokerContext *context,
                 long long *chips, long long *mult);

#endif
