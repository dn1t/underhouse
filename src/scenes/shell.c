#include "shell.h"
#include "utils/screen.h"

#include <stdio.h>

#define SIDE_WIDTH 20
#define JOKER_SLOTS 5

#define ROW_LOGO 0
#define ROW_HANDS 2
#define ROW_STATUS 13
#define ROW_JOKERS 22
#define ROW_LINE 28
#define ROW_KEY_GUIDE 29

static void draw_side(int row, const char *color, const char *label,
                      const char *value) {
  int pad = SIDE_WIDTH - text_width(label) - text_width(value);

  if (pad < 0)
    pad = 0;
  screen_set(row, " %s%s%*s%s" C_RESET C_GRAY " | " C_RESET, color, label, pad,
             "", value);
}

static void draw_number(int row, const char *color, const char *label,
                        long long number) {
  char value[32];

  snprintf(value, sizeof value, "%lld", number);
  draw_side(row, color, label, value);
}

static void draw_hand_levels(const struct Game *game) {
  static const char *names[HAND_COUNT] = {
      "하이카드", "원페어",   "투페어", "트리플",           "스트레이트",
      "플러시",   "풀하우스", "포카드", "스트레이트 플러시"};

  draw_side(ROW_HANDS, C_MAGENTA, "족보", "Lv");
  for (int i = 0; i < HAND_COUNT; i++) {
    int type = HAND_COUNT - 1 - i;
    int level = game->hand_levels[type];

    draw_number(ROW_HANDS + 1 + i, level > 1 ? C_CYAN : C_RESET, names[type],
                level);
  }
}

static void draw_status(const struct Game *game) {
  static const char *names[3] = {"스몰", "빅", "보스"};
  const char *hands_color = game->hands == 1 ? C_RED : C_RESET;
  char floor[16];

  snprintf(floor, sizeof floor, "B%d", game->floor);
  draw_side(ROW_STATUS, C_CYAN, "층", floor);
  draw_side(ROW_STATUS + 1, C_CYAN, "블라인드", names[game->blind]);
  draw_number(ROW_STATUS + 2, C_YELLOW, "목표", game->target);
  draw_number(ROW_STATUS + 3, C_RESET, "점수", game->score);
  draw_number(ROW_STATUS + 5, hands_color, "내기", game->hands);
  draw_number(ROW_STATUS + 6, C_RESET, "버리기", game->discards);
  draw_number(ROW_STATUS + 7, C_YELLOW, "돈 ($)", game->money);
}

static void draw_jokers(void) {
  draw_side(ROW_JOKERS, C_MAGENTA, "조커", "0/5");
  for (int i = 0; i < JOKER_SLOTS; i++)
    draw_side(ROW_JOKERS + 1 + i, C_GRAY, "-", "");
}

void shell_draw_key_guide(const char *key_guide) {
  screen_set(ROW_LINE, C_GRAY);
  for (int i = 0; i < SCREEN_COLS - 1; i++)
    screen_add(ROW_LINE, "-");
  screen_set(ROW_KEY_GUIDE, " " C_GRAY "%s", key_guide);
}

void shell_draw(const struct Game *game, const char *key_guide) {
  screen_clear();

  for (int row = 0; row < SHELL_ROWS; row++)
    draw_side(row, "", "", "");
  draw_side(ROW_LOGO, C_MAGENTA, "UNDER HOUSE", "");
  draw_hand_levels(game);
  draw_status(game);
  draw_jokers();
  shell_draw_key_guide(key_guide);
}
