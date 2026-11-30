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

const char *hand_name(HandType type) {
  static const char *const names[HAND_COUNT] = {
      "하이카드", "원페어",   "투페어", "트리플",           "스트레이트",
      "플러시",   "풀하우스", "포카드", "스트레이트 플러시"};

  return names[type];
}
