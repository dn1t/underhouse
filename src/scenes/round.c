#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#define HAND_ROW 22
#define HAND_ROWS 4
#define CARD_WIDTH 6

static void draw_hand(const struct Game *game) {
  int width = game->hand_count * CARD_WIDTH - 1;
  int pad = (SHELL_COLS - width) / 2;

  for (int i = 0; i < HAND_ROWS; i++)
    screen_add(HAND_ROW + i, "%*s", pad, "");

  for (int i = 0; i < game->hand_count; i++) {
    struct Card card = game->hand[i];
    const char *color = C_CYAN;

    if (card.suit == SUIT_HEART || card.suit == SUIT_DIAMOND)
      color = C_RED;

    screen_add(HAND_ROW, "%s+---+ ", color);
    screen_add(HAND_ROW + 1, "%s|%-3s| ", color, card_rank_text(card.rank));
    screen_add(HAND_ROW + 2, "%s| %s | ", color, card_suit_text(card.suit));
    screen_add(HAND_ROW + 3, "%s+---+ ", color);
  }
}

void round_update(struct Game *game) {
  shell_draw(game, "[Q] 타이틀로");
  draw_hand(game);
  screen_flush();

  int key = plat_getkey();
  if (key == 'q')
    game->scene = SCENE_TITLE;
}
