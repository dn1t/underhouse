#ifndef GAME_H
#define GAME_H

typedef enum { SCENE_QUIT, SCENE_TITLE } Scene;

struct Game {
  Scene scene;
};

#endif
