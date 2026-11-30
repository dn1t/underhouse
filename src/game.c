#include "game.h"
#include "core/score.h"

static void draw_cards(struct Game *game) {
  while (game->hand_count < HAND_SIZE && game->deck_next < DECK_SIZE) {
    game->hand[game->hand_count] = game->deck[game->deck_next];
    game->selected[game->hand_count] = 0;
    game->hand_count++;
    game->deck_next++;
  }
  card_sort(game->hand, game->hand_count);
}

void game_start_round(struct Game *game) {
  game->hands = 4;
  game->discards = 3;
  game->score = 0;
  game->target = 300;

  card_make_deck(game->deck);
  card_shuffle(game->deck, DECK_SIZE);
  game->deck_next = 0;
  game->hand_count = 0;
  game->hand_cursor = 0;
  draw_cards(game);
}

void game_new_run(struct Game *game) {
  game->floor = 1;
  game->blind = BLIND_SMALL;
  game->money = 4;
  for (int i = 0; i < HAND_COUNT; i++)
    game->hand_levels[i] = 1;

  game_start_round(game);
  game->scene = SCENE_ROUND;
}

void game_toggle_select(struct Game *game) {
  int i = game->hand_cursor;
  int count = 0;

  for (int j = 0; j < game->hand_count; j++)
    count += game->selected[j];

  if (game->selected[i])
    game->selected[i] = 0;
  else if (count < MAX_SELECT)
    game->selected[i] = 1;
}

int game_selected_cards(const struct Game *game, struct Card cards[]) {
  int count = 0;

  for (int i = 0; i < game->hand_count; i++) {
    if (game->selected[i]) {
      cards[count] = game->hand[i];
      count++;
    }
  }
  return count;
}

static void remove_selected(struct Game *game) {
  int kept = 0;

  for (int i = 0; i < game->hand_count; i++) {
    if (!game->selected[i]) {
      game->hand[kept] = game->hand[i];
      game->selected[kept] = 0;
      kept++;
    }
  }
  game->hand_count = kept;
}

void game_play(struct Game *game) {
  struct Card cards[MAX_SELECT];
  int count = game_selected_cards(game, cards);

  if (count == 0 || game->hands == 0)
    return;

  game->score += score_hand(cards, count, game->hand_levels).total;
  game->hands--;
  remove_selected(game);
  draw_cards(game);
}

void game_discard(struct Game *game) {
  struct Card cards[MAX_SELECT];

  if (game_selected_cards(game, cards) == 0 || game->discards == 0)
    return;

  game->discards--;
  remove_selected(game);
  draw_cards(game);
}
