#include "scenes.h"
#include "shell.h"
#include "shop.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define TITLE_ROW 6
#define SCORE_ROW 8
#define REWARD_ROW 12
#define REWARD_WIDTH 30
#define LINE_ROW 20

static void draw_reward(int row, const char *color, const char *label,
                        int money) {
  char value[16];
  int pad = (SHELL_COLS - REWARD_WIDTH) / 2;

  snprintf(value, sizeof value, "$%d", money);
  screen_add(row, "%*s%s%s%*s" C_YELLOW "%s", pad, "", color, label,
             REWARD_WIDTH - text_width(label) - text_width(value), "", value);
}

void result_update(struct Game *game) {
  const struct Reward *reward = &game->reward;
  int last = game_is_last_round(game);
  char text[128];

  shell_draw(game, last ? "[Enter] 타이틀로" : "[Enter] 상점으로");

  snprintf(text, sizeof text, "B%d %s 블라인드 클리어!", game->floor,
           game_blind_name(game->blind));
  shell_draw_center(TITLE_ROW, C_CYAN, text);
  snprintf(text, sizeof text, "목표 %lld점 / 획득 %lld점", game->target,
           game->score);
  shell_draw_center(SCORE_ROW, C_RESET, text);

  draw_reward(REWARD_ROW, C_RESET, "블라인드 보상", reward->blind);
  draw_reward(REWARD_ROW + 1, C_RESET, "남은 내기", reward->hands);
  draw_reward(REWARD_ROW + 2, C_RESET, "이자", reward->interest);
  if (reward->jokers > 0)
    draw_reward(REWARD_ROW + 3, C_RESET, "팁 항아리", reward->jokers);
  draw_reward(REWARD_ROW + 5, C_CYAN, "합계", reward->total);

  if (game->blind == BLIND_BOSS) {
    const struct Dealer *dealer = game_dealer(game);

    snprintf(text, sizeof text, "%s: \"%s\"", dealer->name, dealer->lose_line);
    shell_draw_center(LINE_ROW, C_MAGENTA, text);
  }
  if (last)
    shell_draw_center(LINE_ROW + 2, C_MAGENTA, "언더 하우스를 돌파했습니다!");
  screen_flush();

  if (plat_getkey() == KEY_ENTER) {
    game_next_round(game);
    if (game->scene == SCENE_SHOP)
      shop_open(game);
  }
}
