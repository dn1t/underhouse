#include "shop.h"

#include <stdlib.h>

#define JOKER_ITEMS 2
#define CONSTELLATION_PRICE 3
#define REROLL_COST 3

static void say(struct Game *game, const char *speaker, const char *speech) {
  game->shop.speaker = speaker;
  game->shop.speech = speech;
}

static void keeper_say(struct Game *game, const char *speech) {
  say(game, "도크", speech);
}

static int is_displayed(const struct Shop *shop, JokerId id) {
  for (int i = 0; i < SHOP_ITEMS; i++) {
    if (shop->items[i].kind == ITEM_JOKER && shop->items[i].id == (int)id)
      return 1;
  }
  return 0;
}

static JokerId pick_joker(const struct Game *game) {
  JokerId id;

  do {
    id = (JokerId)(rand() % JOKER_COUNT);
  } while (game_has_joker(game, id) || is_displayed(&game->shop, id));
  return id;
}

static void fill_items(struct Game *game) {
  struct ShopItem *items = game->shop.items;
  int first = rand() % HAND_COUNT;
  int second = (first + 1 + rand() % (HAND_COUNT - 1)) % HAND_COUNT;

  for (int i = 0; i < SHOP_ITEMS; i++)
    items[i].kind = ITEM_SOLD;

  for (int i = 0; i < JOKER_ITEMS; i++) {
    JokerId id = pick_joker(game);

    items[i].kind = ITEM_JOKER;
    items[i].id = id;
    items[i].price = joker_info(id)->price;
  }

  for (int i = JOKER_ITEMS; i < SHOP_ITEMS; i++) {
    items[i].kind = ITEM_CONSTELLATION;
    items[i].id = i == JOKER_ITEMS ? first : second;
    items[i].price = CONSTELLATION_PRICE;
  }
}

void shop_open(struct Game *game) {
  static const char *const greetings[] = {"어서 와. 살아서 내려왔네.",
                                          "뭐 살래? 구경은 공짜야.",
                                          "오늘 물건 좋아. 아마도."};

  game->shop.reroll_cost = REROLL_COST;
  game->shop.cursor = 0;
  fill_items(game);

  if (game->blind == BLIND_BOSS)
    keeper_say(game, "다음은 보스야. 준비 단단히 해.");
  else
    keeper_say(game, greetings[rand() % 3]);
}

void shop_move_cursor(struct Game *game, int step) {
  int count = SHOP_ITEMS + game->joker_count;

  game->shop.cursor = (game->shop.cursor + step + count) % count;
}

void shop_buy(struct Game *game) {
  if (game->shop.cursor >= SHOP_ITEMS) {
    keeper_say(game, "그건 이미 네 거야.");
    return;
  }

  struct ShopItem *item = &game->shop.items[game->shop.cursor];

  if (item->kind == ITEM_SOLD) {
    keeper_say(game, "그건 다 팔렸어.");
    return;
  }
  if (game->money < item->price) {
    keeper_say(game, "돈이 모자라. 외상은 안 돼.");
    return;
  }

  if (item->kind == ITEM_JOKER) {
    JokerId id = (JokerId)item->id;

    if (!game_add_joker(game, id)) {
      keeper_say(game, "자리가 꽉 찼어. 하나 팔고 와.");
      return;
    }
    say(game, joker_info(id)->name, joker_info(id)->line);
  } else {
    game->hand_levels[item->id]++;
    keeper_say(game, "별이 네 편이네. 족보가 강해졌어.");
  }

  game->money -= item->price;
  item->kind = ITEM_SOLD;
}

void shop_sell(struct Game *game) {
  int index = game->shop.cursor - SHOP_ITEMS;

  if (index < 0) {
    keeper_say(game, "팔려면 네 조커를 골라.");
    return;
  }

  game->money += shop_sell_price(game->jokers[index].id);
  game_remove_joker(game, index);
  keeper_say(game, "잘 쳐줬다. 다른 데선 이 값 못 받아.");

  if (game->shop.cursor >= SHOP_ITEMS + game->joker_count)
    game->shop.cursor--;
}

void shop_reorder(struct Game *game, int step) {
  int index = game->shop.cursor - SHOP_ITEMS;
  int other = index + step;

  if (index < 0 || other < 0 || other >= game->joker_count)
    return;

  game_swap_jokers(game, index, other);
  game->shop.cursor += step;
}

void shop_reroll(struct Game *game) {
  if (game->money < game->shop.reroll_cost) {
    keeper_say(game, "새로 깔아 주는 것도 공짜는 아니야.");
    return;
  }

  game->money -= game->shop.reroll_cost;
  game->shop.reroll_cost++;
  fill_items(game);
  keeper_say(game, "자, 새로 깔았어.");
}

int shop_sell_price(JokerId id) { return joker_info(id)->price / 2; }

const char *shop_constellation_name(HandType type) {
  static const char *const names[HAND_COUNT] = {
      "작은곰자리", "쌍둥이자리", "천칭자리",   "삼각형자리", "화살자리",
      "물병자리",   "큰곰자리",   "남십자자리", "오리온자리"};

  return names[type];
}
