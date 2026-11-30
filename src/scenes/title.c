#include "game.h"
#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define LOGO_ROW 8
#define MENU_ROW 14
#define MENU_GAP 4
#define SKYLINE_ROW 19
#define CARD_LEFT 21
#define CARD_RIGHT 33

enum { MENU_NEW_GAME, MENU_QUIT, MENU_COUNT };

static void start_game(struct Game *game) {
  game->floor = 1;
  game->blind = BLIND_SMALL;
  game->money = 4;
  game->hands = 4;
  game->discards = 3;
  game->score = 0;
  game->target = 300;
  for (int i = 0; i < HAND_COUNT; i++)
    game->hand_levels[i] = 1;
  game->scene = SCENE_ROUND;
}

#define LETTER_WIDTH 6

const char *const TITLE_LOGO[] = {
    " _  _  __ _  ____  ____  ____  _  _   __   _  _  ____  ____ ",
    "/ )( \\(  ( \\(    \\(  __)(  _ \\/ )( \\ /  \\ / )( \\/ ___)(  __)",
    ") \\/ (/    / ) D ( ) _)  )   /) __ ((  O )) \\/ (\\___ \\ ) _) ",
    "\\____/\\_)__)(____/(____)(__\\_)\\_)(_/ \\__/ \\____/(____/(____)",
    NULL,
};

struct Star {
  int row;
  int col;
  char shape;
};

static const struct Star STARS[] = {
    {1, 9, '.'},   {1, 54, '+'},  {2, 33, '.'},  {3, 71, '*'},
    {4, 18, '*'},  {5, 46, '.'},  {6, 64, '.'},  {12, 6, '+'},
    {13, 70, '.'}, {16, 22, '.'}, {16, 57, '*'}, {17, 41, '.'},
};

static void draw_stars(void) {
  int count = sizeof STARS / sizeof STARS[0];
  int col = 0;

  for (int i = 0; i < count; i++) {
    struct Star star = STARS[i];
    const char *color = C_GRAY;

    if (star.shape == '*')
      color = C_YELLOW;
    else if (star.shape == '+')
      color = C_CYAN;

    if (i == 0 || star.row != STARS[i - 1].row)
      col = 0;
    screen_add(star.row, "%*s%s%c", star.col - col, "", color, star.shape);
    col = star.col + 1;
  }
}

static const char *const SKYLINE[] = {
    "              +       ___________                                _____    "
    "  ",
    "                     |A          |                 ___    .     | : : |   "
    "  ",
    "        _______      |  __   __  |     *          | : |         |     |   "
    "  ",
    "       |   :   |     | /  \\_/  \\ | _____          |   | _______ | :   | "
    " .  ",
    "       | : : : | ___ | \\       / || :   |         | : || : :   || :   |  "
    "   ",
    " _____ | :   : || : ||  \\     /  || : : | _______ | : || : : : || :   | "
    "___ ",
    "| :   || : : : ||   ||   \\   /   || : : ||   : : || : || : : : || :   || "
    "  |",
    "| :   || :   : || : ||    \\_/    || : : || :     || : ||   :   ||     || "
    ": |",
    "| : : || : :   ||   ||          A|| :   || :   : || : ||   : : ||   : || "
    ": |",
    NULL,
};

/* 하트 에이스 건물: 테두리는 흰색, 안쪽은 빨강 */
static const char *card_color(int row, int col) {
  if (row == 0 || col == CARD_LEFT || col == CARD_RIGHT)
    return C_RESET;
  return C_RED;
}

/* 건물은 회색, 불 켜진 창문(:)은 네온 색, *와 +는 별 */
static void draw_skyline(int top) {
  static const char *const colors[] = {C_YELLOW, C_CYAN, C_MAGENTA};

  for (int i = 0; SKYLINE[i] != NULL; i++) {
    int width = text_width(SKYLINE[i]);

    screen_set(top + i, "%*s", (SCREEN_COLS - width) / 2, "");
    for (int col = 0; col < width; col++) {
      char c = SKYLINE[i][col];
      const char *color = C_GRAY;

      if (col >= CARD_LEFT && col <= CARD_RIGHT)
        color = card_color(i, col);
      else if (c == ':')
        color = colors[(i + col) % 3];
      else if (c == '*')
        color = C_YELLOW;
      else if (c == '+')
        color = C_CYAN;

      screen_add(top + i, "%s%c", color, c);
    }
  }
}

static void draw_logo(int top) {
  static const char *const colors[] = {C_CYAN, C_MAGENTA, C_YELLOW, C_RED};

  for (int i = 0; TITLE_LOGO[i] != NULL; i++) {
    int width = text_width(TITLE_LOGO[i]);

    screen_set(top + i, "%*s", (SCREEN_COLS - width) / 2, "");
    for (int col = 0; col < width; col += LETTER_WIDTH)
      screen_add(top + i, "%s%.*s", colors[col / LETTER_WIDTH % 4],
                 LETTER_WIDTH, TITLE_LOGO[i] + col);
  }
}

static void draw_menu(int row, int cursor) {
  static const char *const labels[MENU_COUNT] = {"새 게임", "종료"};
  int width = MENU_GAP * (MENU_COUNT - 1);

  for (int i = 0; i < MENU_COUNT; i++)
    width += 2 + text_width(labels[i]);

  screen_set(row, "%*s", (SCREEN_COLS - width) / 2, "");
  for (int i = 0; i < MENU_COUNT; i++) {
    if (i > 0)
      screen_add(row, "%*s", MENU_GAP, "");
    if (i == cursor)
      screen_add(row, C_YELLOW "▸ %s" C_RESET, labels[i]);
    else
      screen_add(row, "  %s", labels[i]);
  }
}

static void select_menu(struct Game *game, int cursor) {
  switch (cursor) {
  case MENU_NEW_GAME:
    start_game(game);
    break;
  case MENU_QUIT:
    game->scene = SCENE_QUIT;
    break;
  }
}

void title_update(struct Game *game) {
  static int cursor = MENU_NEW_GAME;

  screen_clear();
  draw_stars();
  draw_logo(LOGO_ROW);
  draw_menu(MENU_ROW, cursor);
  draw_skyline(SKYLINE_ROW);
  shell_draw_key_guide("[←→] 선택   [Enter] 결정   [N] 새 게임   [Q] 종료");
  screen_flush();

  int key = plat_getkey();
  switch (key) {
  case KEY_LEFT:
    if (cursor > 0)
      cursor--;
    break;
  case KEY_RIGHT:
    if (cursor < MENU_COUNT - 1)
      cursor++;
    break;
  case KEY_ENTER:
    select_menu(game, cursor);
    break;
  case 'n':
    start_game(game);
    break;
  case 'q':
    game->scene = SCENE_QUIT;
    break;
  }
}
