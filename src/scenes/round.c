#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define RULE_ROW 2
#define LOG_ROW 4
#define LOG_WIDTH 46
#define STEP_MS 250
#define TOTAL_MS 1000
#define PREVIEW_ROW 17
#define HAND_ROW 21
#define HAND_ROWS 5
#define CURSOR_ROW 26
#define CARD_WIDTH 6

#define KEY_GUIDE                                                              \
  "[←→] 이동   [Space] 선택   [H] 내기   [D] 버리기   [Q] 타이틀로"

static void draw_card_line(int row, struct Card card, int line, int sealed) {
  const char *color = C_CYAN;

  if (sealed)
    color = C_GRAY;
  else if (card.suit == SUIT_HEART || card.suit == SUIT_DIAMOND)
    color = C_RED;

  switch (line) {
  case 0:
  case 3:
    screen_add(row, "%s+---+ ", color);
    break;
  case 1:
    screen_add(row, "%s|%-3s| ", color, card_rank_text(card.rank));
    break;
  case 2:
    screen_add(row, "%s| %s | ", color, card_suit_text(card.suit));
    break;
  default:
    screen_add(row, "%*s", CARD_WIDTH, "");
    break;
  }
}

static void draw_hand(const struct Game *game) {
  int width = game->hand_count * CARD_WIDTH - 1;
  int pad = (SHELL_COLS - width) / 2;

  for (int i = 0; i < HAND_ROWS; i++) {
    screen_add(HAND_ROW + i, "%*s", pad, "");

    for (int j = 0; j < game->hand_count; j++) {
      struct Card card = game->hand[j];
      int top = game->selected[j] ? 0 : 1;
      int sealed =
          dealer_is_sealed(game_dealer(game)->rules, game->sealed_suit, card);

      draw_card_line(HAND_ROW + i, card, i - top, sealed);
    }
  }

  screen_add(CURSOR_ROW, "%*s" C_YELLOW "▴",
             pad + game->hand_cursor * CARD_WIDTH + 2, "");
}

static void draw_preview(const struct Game *game) {
  struct Card cards[MAX_SELECT];
  int count = game_selected_cards(game, cards);
  char text[128];

  if (count == 0) {
    shell_draw_center(PREVIEW_ROW, C_GRAY, "카드를 고르세요");
    return;
  }

  struct Score score = game_score(game, cards, count);

  snprintf(text, sizeof text, "%s Lv.%d", hand_name(score.type), score.level);
  shell_draw_center(PREVIEW_ROW, C_CYAN, text);
  snprintf(text, sizeof text, "칩 %lld x 배수 %lld = %lld점", score.chips,
           score.mult, score.total);
  shell_draw_center(PREVIEW_ROW + 1, C_YELLOW, text);

  if (score.repeated)
    shell_draw_center(PREVIEW_ROW + 2, C_RED, "이미 낸 족보라 0점입니다");
  else if (game_has_rule(game, RULE_FORCE_FIVE) && count != MAX_SELECT)
    shell_draw_center(PREVIEW_ROW + 2, C_RED, "5장을 골라야 낼 수 있습니다");
}

static void draw_rule(const struct Game *game) {
  char rule[64];
  char text[128];

  if (game->blind != BLIND_BOSS)
    return;

  game_rule_text(game, rule, sizeof rule);
  snprintf(text, sizeof text, "%s: %s", game_dealer(game)->name, rule);
  shell_draw_center(RULE_ROW, C_RED, text);
}

static void draw_step(int row, const struct ScoreStep *step) {
  static const char *const colors[] = {C_RESET, C_CYAN, C_MAGENTA, C_YELLOW,
                                       C_GRAY};
  char value[64];
  int pad = (SHELL_COLS - LOG_WIDTH) / 2;

  snprintf(value, sizeof value, "%lld x %lld", step->chips, step->mult);
  screen_add(row, "%*s%s%s%*s" C_CYAN "%lld" C_RESET " x " C_MAGENTA "%lld",
             pad, "", colors[step->kind], step->text,
             LOG_WIDTH - text_width(step->text) - text_width(value), "",
             step->chips, step->mult);
}

static void draw_base(const struct Game *game) {
  shell_draw(game, KEY_GUIDE);
  draw_rule(game);
  draw_hand(game);
}

// 점수가 쌓이는 과정을 한 줄씩 보여준다
static void animate_score(const struct Game *game) {
  struct Card cards[MAX_SELECT];
  int count = game_selected_cards(game, cards);
  struct Score score = game_score(game, cards, count);
  char text[64];

  for (int shown = 1; shown <= score.step_count; shown++) {
    const struct ScoreStep *last = &score.steps[shown - 1];

    draw_base(game);
    for (int i = 0; i < shown; i++)
      draw_step(LOG_ROW + i, &score.steps[i]);

    snprintf(text, sizeof text, "칩 %lld x 배수 %lld", last->chips, last->mult);
    shell_draw_center(PREVIEW_ROW + 1, C_YELLOW, text);
    screen_flush();
    plat_sleep(STEP_MS);
  }

  if (score.repeated)
    shell_draw_center(PREVIEW_ROW, C_RED, "이미 낸 족보!");
  snprintf(text, sizeof text, "+%lld점", score.total);
  shell_draw_center(PREVIEW_ROW + 2, score.repeated ? C_RED : C_CYAN, text);
  screen_flush();
  plat_sleep(TOTAL_MS);
  plat_flush_input();
}

void round_update(struct Game *game) {
  draw_base(game);
  draw_preview(game);
  screen_flush();

  int key = plat_getkey();
  switch (key) {
  case KEY_LEFT:
    game->hand_cursor =
        (game->hand_cursor - 1 + game->hand_count) % game->hand_count;
    break;
  case KEY_RIGHT:
    game->hand_cursor = (game->hand_cursor + 1) % game->hand_count;
    break;
  case ' ':
    game_toggle_select(game);
    break;
  case 'h':
    if (game_can_play(game)) {
      animate_score(game);
      game_play(game);
    }
    break;
  case 'd':
    game_discard(game);
    break;
  case 'q':
    game->scene = SCENE_TITLE;
    break;
  }
}
