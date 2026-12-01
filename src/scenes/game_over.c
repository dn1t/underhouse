#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define TITLE_ROW 9
#define INFO_ROW 12
#define RECORD_ROW 16

void game_over_update(struct Game *game) {
  char text[128];

  shell_draw(game, "[Enter] 타이틀로");

  shell_draw_center(TITLE_ROW, C_RED, "G A M E   O V E R");
  snprintf(text, sizeof text, "B%d %s 블라인드에서 탈락했습니다", game->floor,
           game_blind_name(game->blind));
  shell_draw_center(INFO_ROW, C_RESET, text);
  snprintf(text, sizeof text, "목표 %lld점 / 획득 %lld점", game->target,
           game->score);
  shell_draw_center(INFO_ROW + 1, C_RESET, text);

  snprintf(text, sizeof text, "이번 런 최고 한 방 %lld점", game->best_play);
  shell_draw_center(RECORD_ROW, C_YELLOW, text);
  game_record_text(game, text, sizeof text);
  shell_draw_center(RECORD_ROW + 1, C_RESET, text);
  if (game->new_record)
    shell_draw_center(RECORD_ROW + 3, C_MAGENTA, "새 기록!");
  screen_flush();

  if (plat_getkey() == KEY_ENTER)
    game->scene = SCENE_TITLE;
}
