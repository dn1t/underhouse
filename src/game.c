#include "game.h"

#define MAX_INTEREST 5

static void draw_cards(struct Game *game) {
  while (game->hand_count < HAND_SIZE && game->deck_next < DECK_SIZE) {
    game->hand[game->hand_count] = game->deck[game->deck_next];
    game->selected[game->hand_count] = 0;
    game->hand_count++;
    game->deck_next++;
  }
  card_sort(game->hand, game->hand_count);
}

static long long round_target(const struct Game *game) {
  static const long long base[FLOOR_COUNT] = {300,  700,   1600,  3500,
                                              7000, 13000, 22000, 35000};
  long long target = base[game->floor - 1];

  switch (game->blind) {
  case BLIND_BIG:
    return target * 3 / 2;
  case BLIND_BOSS:
    return target * 2;
  default:
    return target;
  }
}

static void reset_round(struct Game *game) {
  game->hands = 4;
  game->discards = 3;
  game->score = 0;
  game->target = round_target(game);

  if (game_has_joker(game, JOKER_DOUBLE_DOWN))
    game->discards--;
}

void game_start_round(struct Game *game) {
  reset_round(game);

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
  game->joker_count = 0;

  game_start_round(game);
  game->scene = SCENE_ROUND;
}

int game_is_last_round(const struct Game *game) {
  return game->floor == FLOOR_COUNT && game->blind == BLIND_BOSS;
}

void game_next_round(struct Game *game) {
  if (game_is_last_round(game)) {
    game->scene = SCENE_TITLE;
    return;
  }

  if (game->blind == BLIND_BOSS) {
    game->floor++;
    game->blind = BLIND_SMALL;
  } else {
    game->blind++;
  }

  reset_round(game);
  game->scene = SCENE_SHOP;
}

const char *game_blind_name(Blind blind) {
  static const char *const names[] = {"스몰", "빅", "보스"};

  return names[blind];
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

struct Score game_score(const struct Game *game, const struct Card *cards,
                        int count) {
  struct ScoreInput input = {
      .levels = game->hand_levels,
      .jokers = game->jokers,
      .joker_count = game->joker_count,
      .hands = game->hands,
      .discards = game->discards,
      .money = game->money,
  };

  return score_hand(cards, count, &input);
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

static void give_reward(struct Game *game) {
  struct Reward *reward = &game->reward;

  reward->blind = 3 + game->blind;
  reward->hands = game->hands;
  reward->interest = game->money / 5;
  if (reward->interest > MAX_INTEREST)
    reward->interest = MAX_INTEREST;

  reward->jokers = 0;
  for (int i = 0; i < game->joker_count; i++) {
    struct Joker *joker = &game->jokers[i];

    if (joker->id == JOKER_TIP_JAR)
      reward->jokers += 3;
    else if (joker->id == JOKER_STACK_OVERFLOW)
      joker->counter += 2;
  }

  reward->total =
      reward->blind + reward->hands + reward->interest + reward->jokers;
  game->money += reward->total;
}

void game_play(struct Game *game) {
  struct Card cards[MAX_SELECT];
  int count = game_selected_cards(game, cards);

  if (count == 0 || game->hands == 0)
    return;

  game->score += game_score(game, cards, count).total;
  game->hands--;
  remove_selected(game);
  draw_cards(game);

  if (game->score >= game->target) {
    give_reward(game);
    game->scene = SCENE_RESULT;
  } else if (game->hands == 0) {
    game->scene = SCENE_GAME_OVER;
  }
}

void game_discard(struct Game *game) {
  struct Card cards[MAX_SELECT];

  if (game_selected_cards(game, cards) == 0 || game->discards == 0)
    return;

  game->discards--;
  remove_selected(game);
  draw_cards(game);
}

int game_has_joker(const struct Game *game, JokerId id) {
  for (int i = 0; i < game->joker_count; i++) {
    if (game->jokers[i].id == id)
      return 1;
  }
  return 0;
}

int game_add_joker(struct Game *game, JokerId id) {
  if (game->joker_count == MAX_JOKERS)
    return 0;

  game->jokers[game->joker_count].id = id;
  game->jokers[game->joker_count].counter = 0;
  game->joker_count++;
  return 1;
}

void game_remove_joker(struct Game *game, int index) {
  for (int i = index; i < game->joker_count - 1; i++)
    game->jokers[i] = game->jokers[i + 1];
  game->joker_count--;
}

void game_swap_jokers(struct Game *game, int a, int b) {
  struct Joker temp = game->jokers[a];

  game->jokers[a] = game->jokers[b];
  game->jokers[b] = temp;
}
