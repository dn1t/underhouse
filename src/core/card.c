#include "card.h"

#include <stdlib.h>

void card_make_deck(struct Card deck[DECK_SIZE]) {
  int i = 0;
  for (Suit suit = 0; suit < SUIT_COUNT; suit++) {
    for (int rank = 2; rank <= 14; rank++) {
      deck[i].rank = rank;
      deck[i].suit = suit;
      i++;
    }
  }
}

void card_shuffle(struct Card *cards, int count) {
  for (int i = count - 1; i > 0; i--) {
    int j = rand() % (i + 1);

    struct Card tmp = cards[i];
    cards[i] = cards[j];
    cards[j] = tmp;
  }
}

static int comes_before(struct Card a, struct Card b) {
  if (a.rank != b.rank)
    return a.rank > b.rank;
  return a.suit < b.suit;
}

void card_sort(struct Card *cards, int count) {
  for (int i = 1; i < count; i++) {
    struct Card card = cards[i];
    int j = i - 1;

    while (j >= 0 && comes_before(card, cards[j])) {
      cards[j + 1] = cards[j];
      j--;
    }
    cards[j + 1] = card;
  }
}

int card_chips(struct Card card) {
  if (card.rank == 14)
    return 11;
  if (card.rank > 10)
    return 10;
  return card.rank;
}

const char *card_rank_text(int rank) {
  static const char *const texts[] = {"2", "3",  "4", "5", "6", "7", "8",
                                      "9", "10", "J", "Q", "K", "A"};

  if (rank < 2 || rank > 14)
    return "?";
  return texts[rank - 2];
}

const char *card_suit_text(Suit suit) {
  switch (suit) {
  case SUIT_SPADE:
    return "♠";
  case SUIT_HEART:
    return "♥";
  case SUIT_DIAMOND:
    return "♦";
  case SUIT_CLUB:
    return "♣";
  default:
    return "?";
  }
}
