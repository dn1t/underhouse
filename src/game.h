#ifndef GAME_H
#define GAME_H

#include "core/card.h"
#include "core/hand.h"
#include "core/joker.h"
#include "core/score.h"

#define FLOOR_COUNT 8
#define HAND_SIZE 8
#define MAX_SELECT 5

typedef enum {
  SCENE_QUIT,
  SCENE_TITLE,
  SCENE_ROUND,
  SCENE_RESULT,
  SCENE_GAME_OVER
} Scene;
typedef enum { BLIND_SMALL, BLIND_BIG, BLIND_BOSS } Blind;

struct Reward {
  int blind;
  int hands;
  int interest;
  int jokers;
  int total;
};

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
  struct Joker jokers[MAX_JOKERS];
  int joker_count;
  struct Card deck[DECK_SIZE];
  int deck_next;
  struct Card hand[HAND_SIZE];
  int hand_count;
  int selected[HAND_SIZE];
  int hand_cursor;
  struct Reward reward;
};

void game_start_round(struct Game *game);
void game_new_run(struct Game *game);
void game_next_round(struct Game *game);
int game_is_last_round(const struct Game *game);
const char *game_blind_name(Blind blind);

void game_toggle_select(struct Game *game);
void game_play(struct Game *game);
void game_discard(struct Game *game);
int game_selected_cards(const struct Game *game, struct Card cards[]);
struct Score game_score(const struct Game *game, const struct Card *cards,
                        int count);

int game_has_joker(const struct Game *game, JokerId id);
int game_add_joker(struct Game *game, JokerId id);

#endif
