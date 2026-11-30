#include "card_art.h"

const char *const *card_art_joker(JokerId id) {
  static const char *const art[JOKER_COUNT][ART_ROWS] = {
      [JOKER_COIN_SLOT] = {"  ($)  ", " _____ ", "|__-__|"},
      [JOKER_TWIN_NEON] = {" O   O ", "/|\\ /|\\", "/ \\ / \\"},
      [JOKER_TRIANGLE] = {"   ^   ", "  / \\  ", " /___\\ "},
      [JOKER_HIGHWAY] = {"  / \\  ", " / | \\ ", "/  |  \\"},
      [JOKER_PAINT_BOMB] = {"    ~* ", "  .-.  ", " (___) "},
      [JOKER_EVEN_CIRCUIT] = {"-o---o-", "  |2|  ", "-o---o-"},
      [JOKER_MINIMALIST] = {"       ", "   .   ", "       "},
      [JOKER_MASKMAN] = {" _____ ", "(o) (o)", " \\_^_/ "},
      [JOKER_SAVER] = {" _---_ ", " | X | ", " |___| "},
      [JOKER_PIGGY] = {"  __,  ", " (oo )~", "  ^^ ^ "},
      [JOKER_OVERDRIVE] = {" .---. ", "/   / \\", "\\__o__/"},
      [JOKER_DOUBLE_DOWN] = {"  ($)  ", "   x   ", "  ($)  "},
      [JOKER_FIVE_STAR] = {"   *   ", " *   * ", "  * *  "},
      [JOKER_STACK_OVERFLOW] = {"  [=]~ ", " [===] ", "[=====]"},
      [JOKER_TIP_JAR] = {" _____ ", " |$ $| ", " |___| "},
  };

  return art[id];
}

const char *const *card_art_constellation(HandType type) {
  static const char *const art[HAND_COUNT][ART_ROWS] = {
      [HAND_HIGH] = {"*      ", " *--*  ", "  *--* "},
      [HAND_PAIR] = {" *   * ", " |   | ", " *   * "},
      [HAND_TWO_PAIR] = {"   *   ", " *-+-* ", " *   * "},
      [HAND_THREE] = {"   *   ", "  / \\  ", " *---* "},
      [HAND_STRAIGHT] = {"     * ", "*-----*", "     * "},
      [HAND_FLUSH] = {"*  *  *", " \\/ \\/ ", "  *  * "},
      [HAND_FULL_HOUSE] = {"*-*    ", "   *--*", "   *--*"},
      [HAND_FOUR] = {"   *   ", " *-+-* ", "   *   "},
      [HAND_STRAIGHT_FLUSH] = {" *   * ", "  ***  ", " *   * "},
  };

  return art[type];
}
