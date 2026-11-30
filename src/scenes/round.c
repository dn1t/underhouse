#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

void round_update(struct Game *game) {
  shell_draw(game, "[Q] 타이틀로");
  screen_add(2, "라운드 화면");
  screen_flush();

  int key = plat_getkey();
  if (key == 'q')
    game->scene = SCENE_TITLE;
}
