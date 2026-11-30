#ifndef GAME_H
#define GAME_H

#define FLOOR_COUNT 8

typedef enum { SCENE_QUIT, SCENE_TITLE, SCENE_ROUND } Scene;
typedef enum { BLIND_SMALL, BLIND_BIG, BLIND_BOSS } Blind;

struct Game {
  Scene scene;
  int floor;
  Blind blind;
  int money;
  int hands;
  int discards;
  long long score;
  long long target;
};

#endif
