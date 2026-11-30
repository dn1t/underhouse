#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define TITLE_ROW 5
#define TARGET_ROW 8
#define DEALER_ROW 13
#define LINE_ROW 18

void blind_update(struct Game *game) {
  const struct Dealer *dealer = game_dealer(game);
  int boss = game->blind == BLIND_BOSS;
  char text[128];
  char rule[64];

  shell_draw(game, "[Enter] 시작   [Q] 타이틀로");

  snprintf(text, sizeof text, "B%d %s 블라인드", game->floor,
           game_blind_name(game->blind));
  shell_draw_center(TITLE_ROW, boss ? C_RED : C_CYAN, text);
  snprintf(text, sizeof text, "목표 %lld점", game->target);
  shell_draw_center(TARGET_ROW, C_YELLOW, text);
  snprintf(text, sizeof text, "클리어 보상 $%d", game_blind_reward(game));
  shell_draw_center(TARGET_ROW + 1, C_RESET, text);

  snprintf(text, sizeof text, "딜러: %s", dealer->name);
  shell_draw_center(DEALER_ROW, C_MAGENTA, text);
  game_rule_text(game, rule, sizeof rule);
  snprintf(text, sizeof text, "특수 규칙: %s", rule);
  shell_draw_center(DEALER_ROW + 2, boss ? C_RED : C_GRAY, text);

  snprintf(text, sizeof text, "\"%s\"", dealer->enter_line);
  shell_draw_center(LINE_ROW, C_RESET, text);
  screen_flush();

  int key = plat_getkey();
  if (key == KEY_ENTER)
    game_start_round(game);
  else if (key == 'q')
    game->scene = SCENE_TITLE;
}
