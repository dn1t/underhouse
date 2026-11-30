#ifndef CARD_H
#define CARD_H

#define DECK_SIZE 52

typedef enum {
  SUIT_SPADE,
  SUIT_HEART,
  SUIT_DIAMOND,
  SUIT_CLUB,
  SUIT_COUNT
} Suit;

struct Card {
  int rank;
  Suit suit;
};

void card_make_deck(struct Card deck[DECK_SIZE]);
void card_shuffle(struct Card *cards, int count);
void card_sort(struct Card *cards, int count);

int card_chips(struct Card card);
const char *card_rank_text(int rank);
const char *card_suit_text(Suit suit);

#endif
