#include "game.h"
#include "scenes.h"
#include "utils/platform.h"
#include "utils/screen.h"

void title_update(struct Game *game) {
  screen_clear();
  screen_set(0, C_MAGENTA "UNDER HOUSE");
  screen_flush();

  int key = plat_getkey();
  if (key == 'q')
    game->scene = SCENE_QUIT;
}
