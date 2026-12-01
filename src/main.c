#include "game.h"
#include "scenes/scenes.h"
#include "utils/platform.h"

#include <stdlib.h>
#include <time.h>

int main(void) {
  plat_init();
  srand((unsigned)time(NULL));

  struct Game game = {.scene = SCENE_TITLE};
  game_init(&game);

  while (game.scene != SCENE_QUIT) {
    switch (game.scene) {
    case SCENE_TITLE:
      title_update(&game);
      break;
    case SCENE_INTRO:
      intro_update(&game);
      break;
    case SCENE_BLIND:
      blind_update(&game);
      break;
    case SCENE_ROUND:
      round_update(&game);
      break;
    case SCENE_RESULT:
      result_update(&game);
      break;
    case SCENE_SHOP:
      shop_update(&game);
      break;
    case SCENE_GAME_OVER:
      game_over_update(&game);
      break;
    case SCENE_ENDING:
      ending_update(&game);
      break;
    default:
      game.scene = SCENE_QUIT;
      break;
    }
  }

  plat_shutdown();
  return 0;
}
