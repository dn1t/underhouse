#include "core/score.h"
#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define PREVIEW_ROW 17
#define HAND_ROW 21
#define HAND_ROWS 5
#define CURSOR_ROW 26
#define CARD_WIDTH 6

static void draw_card_line(int row, struct Card card, int line) {
  const char *color = C_CYAN;

  if (card.suit == SUIT_HEART || card.suit == SUIT_DIAMOND)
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
      int top = game->selected[j] ? 0 : 1;

      draw_card_line(HAND_ROW + i, game->hand[j], i - top);
    }
  }

  screen_add(CURSOR_ROW, "%*s" C_YELLOW "▴",
             pad + game->hand_cursor * CARD_WIDTH + 2, "");
}

static void draw_center(int row, const char *color, const char *text) {
  screen_add(row, "%*s%s%s", (SHELL_COLS - text_width(text)) / 2, "", color,
             text);
}

static void draw_preview(const struct Game *game) {
  struct Card cards[MAX_SELECT];
  int count = game_selected_cards(game, cards);
  char text[128];

  if (count == 0) {
    draw_center(PREVIEW_ROW, C_GRAY, "카드를 고르세요");
    return;
  }

  struct Score score = score_hand(cards, count, game->hand_levels);

  snprintf(text, sizeof text, "%s Lv.%d", hand_name(score.type), score.level);
  draw_center(PREVIEW_ROW, C_CYAN, text);
  snprintf(text, sizeof text, "칩 %lld x 배수 %lld = %lld점", score.chips,
           score.mult, score.total);
  draw_center(PREVIEW_ROW + 1, C_YELLOW, text);
}

void round_update(struct Game *game) {
  shell_draw(game, "[←→] 이동   [Space] 선택   [H] 내기   [D] 버리기   "
                   "[Q] 타이틀로");
  draw_preview(game);
  draw_hand(game);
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
    game_play(game);
    break;
  case 'd':
    game_discard(game);
    break;
  case 'q':
    game->scene = SCENE_TITLE;
    break;
  }
}
