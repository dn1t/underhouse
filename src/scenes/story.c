#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define TEXT_ROW 7
#define RECORD_ROW 20

static void draw_lines(int row, const char *const lines[], int count) {
  for (int i = 0; i < count; i++)
    screen_center(row + i, C_RESET, lines[i]);
}

void intro_update(struct Game *game) {
  static const char *const lines[] = {
      "네온이 꺼지지 않는 도시.",
      "그 지하 깊은 곳에 카지노 '언더하우스'가 있다.",
      "",
      "지하 8층, 가장 깊은 테이블에",
      "전설의 카드 덱이 잠들어 있다는 소문.",
      "",
      "이름 없는 카드 마술사인 당신이 가진 건",
      "평범한 52장 덱 하나뿐이다.",
      "",
      "층마다 딜러가 길을 막고, 한 판이라도 지면 끝.",
      "",
      "엘리베이터 문이 열린다. 지하 1층.",
  };

  screen_clear();
  draw_lines(TEXT_ROW, lines, sizeof lines / sizeof lines[0]);
  shell_draw_key_guide("[Enter] 들어가기   [Q] 타이틀로");
  screen_flush();

  int key = plat_getkey();
  if (key == KEY_ENTER)
    game->scene = SCENE_BLIND;
  else if (key == 'q')
    game->scene = SCENE_TITLE;
}

void ending_update(struct Game *game) {
  static const char *const lines[] = {
      "지하 8층의 마지막 카드가 뒤집혔다.",
      "하우스 마스터 제로가 천천히 자리에서 일어난다.",
      "",
      "테이블 위에 남은 건 낡은 카드 덱 하나.",
      "펼쳐 보니, 당신이 들고 온 것과 똑같은 52장이다.",
      "",
      "전설의 덱은 처음부터 당신 손에 있었다.",
      "",
      "언더하우스의 네온이 하나둘 꺼진다.",
  };
  char text[128];

  screen_clear();
  draw_lines(TEXT_ROW, lines, sizeof lines / sizeof lines[0]);
  screen_center(RECORD_ROW - 2, C_CYAN,
                "축하합니다! 언더하우스를 돌파했습니다.");
  snprintf(text, sizeof text, "이번 런 최고 한 방 %lld점", game->best_play);
  screen_center(RECORD_ROW, C_YELLOW, text);
  game_record_text(game, text, sizeof text);
  screen_center(RECORD_ROW + 1, C_RESET, text);
  if (game->new_record)
    screen_center(RECORD_ROW + 3, C_MAGENTA, "새 기록!");
  shell_draw_key_guide("[Enter] 타이틀로");
  screen_flush();

  if (plat_getkey() == KEY_ENTER)
    game->scene = SCENE_TITLE;
}
