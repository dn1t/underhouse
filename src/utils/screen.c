#include "screen.h"
#include "platform.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define LINE_BYTES 1024

static char next[SCREEN_ROWS][LINE_BYTES];
static char curr[SCREEN_ROWS][LINE_BYTES];

void screen_clear(void) {
  for (int row = 0; row < SCREEN_ROWS; row++)
    next[row][0] = '\0';
}

void screen_set(int row, const char *fmt, ...) {
  va_list args;
  if (row < 0 || row >= SCREEN_ROWS)
    return;

  va_start(args, fmt);
  vsnprintf(next[row], LINE_BYTES, fmt, args);
  va_end(args);
}

void screen_add(int row, const char *fmt, ...) {
  va_list args;
  if (row < 0 || row >= SCREEN_ROWS)
    return;

  size_t len = strlen(next[row]);

  va_start(args, fmt);
  vsnprintf(next[row] + len, LINE_BYTES - len, fmt, args);
  va_end(args);
}

void screen_center(int row, const char *color, const char *text) {
  int pad = (SCREEN_COLS - text_width(text)) / 2;

  screen_set(row, "%*s%s%s", pad, "", color, text);
}

void screen_flush(void) {
  static int prev_cols = 0, prev_rows = 0;
  int cols, rows, top = 0, left = 0;

  plat_get_size(&cols, &rows);
  if (cols != prev_cols || rows != prev_rows) {
    screen_invalidate();
    prev_cols = cols;
    prev_rows = rows;
  }

  if (rows > SCREEN_ROWS)
    top = (rows - SCREEN_ROWS) / 2;
  if (cols > SCREEN_COLS)
    left = (cols - SCREEN_COLS) / 2;

  for (int row = 0; row < SCREEN_ROWS; row++) {
    if (strcmp(next[row], curr[row]) == 0)
      continue;

    printf("\x1b[%d;%dH%s" C_RESET "\x1b[K", top + row + 1, left + 1,
           next[row]);
    memcpy(curr[row], next[row], LINE_BYTES);
  }
  fflush(stdout);
}

void screen_invalidate(void) {
  printf("\x1b[2J");
  for (int row = 0; row < SCREEN_ROWS; row++)
    curr[row][0] = '\0';
}

int text_width(const char *s) {
  int width = 0;
  for (; *s != '\0'; s++) {
    unsigned char c = (unsigned char)*s;
    if (c >= 0x80 && c < 0xC0) // 두 번째 바이트부터는 스킵
      continue;

    width += (c >= 0xEA && c <= 0xED) ? 2 : 1; // 한글은 2칸
  }
  return width;
}
