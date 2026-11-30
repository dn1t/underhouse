#include "hand.h"

#define RANK_COUNT 15

static void count_ranks(const struct Card *cards, int count, int ranks[]) {
  for (int i = 0; i < RANK_COUNT; i++)
    ranks[i] = 0;

  for (int i = 0; i < count; i++)
    ranks[cards[i].rank]++;
}

static int is_flush(const struct Card *cards, int count) {
  if (count != 5)
    return 0;

  for (int i = 1; i < count; i++)
    if (cards[i].suit != cards[0].suit)
      return 0;

  return 1;
}

static int is_straight(const int ranks[]) {
  int run = ranks[14] == 1; // A는 1로도 사용 가능

  for (int rank = 2; rank <= 14; rank++) {
    if (ranks[rank] == 1)
      run++;
    else
      run = 0;

    if (run == 5)
      return 1;
  }
  return 0;
}

HandType hand_evaluate(const struct Card *cards, int count) {
  int ranks[RANK_COUNT];
  int fours = 0, threes = 0, pairs = 0;

  count_ranks(cards, count, ranks);
  for (int rank = 2; rank <= 14; rank++) {
    if (ranks[rank] == 4)
      fours++;
    else if (ranks[rank] == 3)
      threes++;
    else if (ranks[rank] == 2)
      pairs++;
  }

  int flush = is_flush(cards, count);
  int straight = is_straight(ranks);

  if (straight && flush)
    return HAND_STRAIGHT_FLUSH;
  if (fours == 1)
    return HAND_FOUR;
  if (threes == 1 && pairs == 1)
    return HAND_FULL_HOUSE;
  if (flush)
    return HAND_FLUSH;
  if (straight)
    return HAND_STRAIGHT;
  if (threes == 1)
    return HAND_THREE;
  if (pairs == 2)
    return HAND_TWO_PAIR;
  if (pairs == 1)
    return HAND_PAIR;
  return HAND_HIGH;
}

void hand_mark_scoring(const struct Card *cards, int count, HandType type,
                       int scoring[]) {
  int ranks[RANK_COUNT];
  int best = 0;

  count_ranks(cards, count, ranks);
  for (int i = 0; i < count; i++) {
    switch (type) {
    case HAND_HIGH:
      scoring[i] = 0;
      if (cards[i].rank > cards[best].rank)
        best = i;
      break;
    case HAND_PAIR:
    case HAND_TWO_PAIR:
    case HAND_THREE:
    case HAND_FOUR:
      scoring[i] = ranks[cards[i].rank] >= 2;
      break;
    default:
      scoring[i] = 1;
      break;
    }
  }

  if (type == HAND_HIGH)
    scoring[best] = 1;
}

// 풀하우스는 페어와 트리플을, 스트레이트 플러시는 둘 다 포함한다
int hand_contains(HandType type, HandType part) {
  switch (part) {
  case HAND_PAIR:
    return type == HAND_PAIR || type == HAND_TWO_PAIR || type == HAND_THREE ||
           type == HAND_FULL_HOUSE || type == HAND_FOUR;
  case HAND_THREE:
    return type == HAND_THREE || type == HAND_FULL_HOUSE || type == HAND_FOUR;
  case HAND_STRAIGHT:
    return type == HAND_STRAIGHT || type == HAND_STRAIGHT_FLUSH;
  case HAND_FLUSH:
    return type == HAND_FLUSH || type == HAND_STRAIGHT_FLUSH;
  default:
    return type == part;
  }
}

int hand_chips(HandType type, int level) {
  static const int base[HAND_COUNT] = {5, 10, 20, 30, 30, 35, 40, 60, 100};
  static const int step[HAND_COUNT] = {10, 15, 20, 20, 30, 15, 25, 30, 40};

  return base[type] + step[type] * (level - 1);
}

int hand_mult(HandType type, int level) {
  static const int base[HAND_COUNT] = {1, 2, 2, 3, 4, 4, 4, 7, 8};
  static const int step[HAND_COUNT] = {1, 1, 1, 2, 3, 2, 2, 3, 4};

  return base[type] + step[type] * (level - 1);
}

const char *hand_name(HandType type) {
  static const char *const names[HAND_COUNT] = {
      "하이카드", "원페어",   "투페어", "트리플",           "스트레이트",
      "플러시",   "풀하우스", "포카드", "스트레이트 플러시"};

  return names[type];
}
