#include "shop.h"
#include "card_art.h"
#include "scenes.h"
#include "shell.h"
#include "utils/platform.h"
#include "utils/screen.h"

#include <stdio.h>

#define SPEECH_ROW 1
#define ITEMS_ROW 3
#define JOKERS_ROW 9
#define DETAIL_ROW 16
#define NEXT_ROW 22

#define LIST_WIDTH 38
#define LIST_PAD ((SHELL_COLS - LIST_WIDTH) / 2)
#define DETAIL_PAD 3
#define CARD_ROWS 5
#define BOX_WIDTH 38

static void draw_header(int row, const char *title, const char *note) {
  screen_add(row, "%*s" C_MAGENTA "%s" C_GRAY "%*s%s", LIST_PAD, "", title,
             LIST_WIDTH - text_width(title) - text_width(note), "", note);
}

static void draw_row(int row, int selected, const char *color, const char *name,
                     const char *value) {
  int pad = LIST_WIDTH - 2 - text_width(name) - text_width(value);

  screen_add(row, "%*s" C_YELLOW "%s" C_RESET "%s%s%*s" C_YELLOW "%s", LIST_PAD,
             "", selected ? "▸ " : "  ", color, name, pad, "", value);
}

static void draw_items(const struct Game *game) {
  const struct Shop *shop = &game->shop;
  char name[64];
  char value[32];

  snprintf(value, sizeof value, "새로고침 $%d", shop->reroll_cost);
  draw_header(ITEMS_ROW, "진열", value);

  for (int i = 0; i < SHOP_ITEMS; i++) {
    const struct ShopItem *item = &shop->items[i];
    int row = ITEMS_ROW + 1 + i;
    int selected = shop->cursor == i;

    snprintf(value, sizeof value, "$%d", item->price);
    switch (item->kind) {
    case ITEM_JOKER:
      snprintf(name, sizeof name, "[조커] %s",
               joker_info((JokerId)item->id)->name);
      draw_row(row, selected, C_RESET, name, value);
      break;
    case ITEM_CONSTELLATION:
      snprintf(name, sizeof name, "[별자리] %s",
               shop_constellation_name((HandType)item->id));
      draw_row(row, selected, C_CYAN, name, value);
      break;
    default:
      draw_row(row, selected, C_GRAY, "(품절)", "");
      break;
    }
  }
}

static void draw_jokers(const struct Game *game) {
  char value[32];

  draw_header(JOKERS_ROW, "내 조커", "위에서부터 적용");
  if (game->joker_count == 0)
    draw_row(JOKERS_ROW + 1, 0, C_GRAY, "(없음)", "");

  for (int i = 0; i < game->joker_count; i++) {
    JokerId id = game->jokers[i].id;

    snprintf(value, sizeof value, "판매 $%d", shop_sell_price(id));
    draw_row(JOKERS_ROW + 1 + i, game->shop.cursor == SHOP_ITEMS + i, C_RESET,
             joker_info(id)->name, value);
  }
}

static void draw_card(const char *color, const char *const art[]) {
  for (int i = 0; i < CARD_ROWS; i++) {
    int row = DETAIL_ROW + i;

    if (i == 0 || i == CARD_ROWS - 1)
      screen_add(row, "%*s%s+-------+" C_RESET "  ", DETAIL_PAD, "", color);
    else
      screen_add(row, "%*s%s|%s|" C_RESET "  ", DETAIL_PAD, "", color,
                 art[i - 1]);
  }
}

static void draw_joker_detail(JokerId id) {
  const struct JokerInfo *info = joker_info(id);

  draw_card(C_MAGENTA, card_art_joker(id));
  screen_add(DETAIL_ROW + 1, C_MAGENTA "%s", info->name);
  screen_add(DETAIL_ROW + 2, "%s", info->desc);
  screen_add(DETAIL_ROW + 3, C_GRAY "\"%s\"", info->line);
}

static void draw_constellation_detail(const struct Game *game, HandType type) {
  int level = game->hand_levels[type];

  draw_card(C_CYAN, card_art_constellation(type));
  screen_add(DETAIL_ROW + 1, C_CYAN "%s", shop_constellation_name(type));
  screen_add(DETAIL_ROW + 2, "%s Lv.%d -> Lv.%d", hand_name(type), level,
             level + 1);
  screen_add(DETAIL_ROW + 3, C_GRAY "칩 +%d, 배수 +%d",
             hand_chips(type, level + 1) - hand_chips(type, level),
             hand_mult(type, level + 1) - hand_mult(type, level));
}

static void draw_detail(const struct Game *game) {
  const struct Shop *shop = &game->shop;

  if (shop->cursor >= SHOP_ITEMS) {
    draw_joker_detail(game->jokers[shop->cursor - SHOP_ITEMS].id);
    return;
  }

  const struct ShopItem *item = &shop->items[shop->cursor];

  if (item->kind == ITEM_JOKER)
    draw_joker_detail((JokerId)item->id);
  else if (item->kind == ITEM_CONSTELLATION)
    draw_constellation_detail(game, (HandType)item->id);
}

static void draw_box_line(int row, const char *border, const char *color,
                          const char *text) {
  int inside = BOX_WIDTH - 2;
  int left = (inside - text_width(text)) / 2;
  int right = inside - text_width(text) - left;

  screen_add(row, "%*s%s|%*s%s%s%*s%s|", (SHELL_COLS - BOX_WIDTH) / 2, "",
             border, left, "", color, text, right, "", border);
}

static void draw_next(const struct Game *game) {
  const char *border = game->blind == BLIND_BOSS ? C_RED : C_CYAN;
  char edge[BOX_WIDTH + 1];
  char text[64];

  for (int i = 0; i < BOX_WIDTH; i++)
    edge[i] = i == 0 || i == BOX_WIDTH - 1 ? '+' : '-';
  edge[BOX_WIDTH] = '\0';

  shell_draw_center(NEXT_ROW, border, edge);
  snprintf(text, sizeof text, "다음  B%d %s 블라인드", game->floor,
           game_blind_name(game->blind));
  draw_box_line(NEXT_ROW + 1, border, border, text);
  snprintf(text, sizeof text, "목표  %lld점", game->target);
  draw_box_line(NEXT_ROW + 2, border, C_YELLOW, text);

  if (game->blind == BLIND_BOSS) {
    game_rule_text(game, text, sizeof text);
    draw_box_line(NEXT_ROW + 3, border, C_RED, text);
    shell_draw_center(NEXT_ROW + 4, border, edge);
  } else {
    shell_draw_center(NEXT_ROW + 3, border, edge);
  }
}

static void draw_speech(const struct Shop *shop) {
  char text[128];

  snprintf(text, sizeof text, "%s: \"%s\"", shop->speaker, shop->speech);
  screen_add(SPEECH_ROW, "%*s" C_MAGENTA "%s" C_RESET ": \"%s\"",
             (SHELL_COLS - text_width(text)) / 2, "", shop->speaker,
             shop->speech);
}

void shop_update(struct Game *game) {
  shell_draw(game, "[↑↓] 선택  [Enter] 구매  [S] 판매  [,.] 순서  "
                   "[R] 새로고침  [N] 다음");
  draw_speech(&game->shop);
  draw_items(game);
  draw_jokers(game);
  draw_detail(game);
  draw_next(game);
  screen_flush();

  int key = plat_getkey();
  switch (key) {
  case KEY_UP:
    shop_move_cursor(game, -1);
    break;
  case KEY_DOWN:
    shop_move_cursor(game, 1);
    break;
  case KEY_ENTER:
    shop_buy(game);
    break;
  case 's':
    shop_sell(game);
    break;
  case ',':
    shop_reorder(game, -1);
    break;
  case '.':
    shop_reorder(game, 1);
    break;
  case 'r':
    shop_reroll(game);
    break;
  case 'n':
    game->scene = SCENE_BLIND;
    break;
  }
}
