#ifndef GAME_H
#define GAME_H

#include "core/card.h"
#include "core/dealer.h"
#include "core/hand.h"
#include "core/joker.h"
#include "core/save.h"
#include "core/score.h"

#define FLOOR_COUNT 8
#define HAND_SIZE 8
#define MAX_SELECT 5
#define SHOP_ITEMS 4

typedef enum {
  SCENE_QUIT,
  SCENE_TITLE,
  SCENE_INTRO,
  SCENE_BLIND,
  SCENE_ROUND,
  SCENE_RESULT,
  SCENE_SHOP,
  SCENE_GAME_OVER,
  SCENE_ENDING
} Scene;
typedef enum { BLIND_SMALL, BLIND_BIG, BLIND_BOSS } Blind;

struct Reward {
  int blind;
  int hands;
  int interest;
  int jokers;
  int total;
};

typedef enum { ITEM_SOLD, ITEM_JOKER, ITEM_CONSTELLATION } ItemKind;

struct ShopItem {
  ItemKind kind;
  int id; // JokerId 또는 HandType
  int price;
};

struct Shop {
  struct ShopItem items[SHOP_ITEMS];
  int reroll_cost;
  int cursor; // 0~3은 상품, 그다음은 내 조커
  const char *speaker;
  const char *speech;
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
  int hand_size;
  int selected[HAND_SIZE];
  int hand_cursor;
  int used_hands[HAND_COUNT];
  Suit sealed_suit;
  struct Reward reward;
  struct Shop shop;
  struct Record record;
  long long best_play;
  int new_record;
};

void game_init(struct Game *game);
void game_quit_run(struct Game *game);
void game_record_text(const struct Game *game, char *text, int size);

void game_start_round(struct Game *game);
void game_new_run(struct Game *game);
void game_next_round(struct Game *game);
int game_is_last_round(const struct Game *game);
const char *game_blind_name(Blind blind);
int game_blind_reward(const struct Game *game);
const struct Dealer *game_dealer(const struct Game *game);
int game_has_rule(const struct Game *game, int rule);
void game_rule_text(const struct Game *game, char *text, int size);

void game_toggle_select(struct Game *game);
int game_can_play(const struct Game *game);
void game_play(struct Game *game);
void game_discard(struct Game *game);
int game_selected_cards(const struct Game *game, struct Card cards[]);
struct Score game_score(const struct Game *game, const struct Card *cards,
                        int count);

int game_has_joker(const struct Game *game, JokerId id);
int game_add_joker(struct Game *game, JokerId id);
void game_remove_joker(struct Game *game, int index);
void game_swap_jokers(struct Game *game, int a, int b);

#endif
