#ifndef GAME_H
#define GAME_H

#include "core/card.h"

#define FLOOR_COUNT 8
#define HAND_SIZE 8
#define MAX_SELECT 5

typedef enum { SCENE_QUIT, SCENE_TITLE, SCENE_ROUND } Scene;
typedef enum { BLIND_SMALL, BLIND_BIG, BLIND_BOSS } Blind;
typedef enum {
  HAND_HIGH,
  HAND_PAIR,
  HAND_TWO_PAIR,
  HAND_THREE,
  HAND_STRAIGHT,
  HAND_FLUSH,
  HAND_FULL_HOUSE,
  HAND_FOUR,
  HAND_STRAIGHT_FLUSH,
  HAND_COUNT
} HandType;

struct Game {
  Scene scene;
  int floor;
  Blind blind;
  int money;
  int hands;
  int discards;
  long long score;
  long long target;
  int hand_levels[HAND_COUNT];
  struct Card deck[DECK_SIZE];
  int deck_next;
  struct Card hand[HAND_SIZE];
  int hand_count;
  int selected[HAND_SIZE];
  int hand_cursor;
};

void game_start_round(struct Game *game);
void game_new_run(struct Game *game);

void game_toggle_select(struct Game *game);

#endif
