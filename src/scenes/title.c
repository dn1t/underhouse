#include "game.h"
#include "scenes.h"
#include "utils/platform.h"

#include <stdio.h>

void title_update(struct Game *game) {
  printf("UNDER HOUSE\n");

  while (1) {
    int key = plat_getkey();

    if (key == 'q') {
      game->scene = SCENE_QUIT;
      break;
    }

    printf("entered key: %d\n", key);
  }
}
