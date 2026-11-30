#include "screen.h"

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

void screen_flush(void) {
  for (int row = 0; row < SCREEN_ROWS; row++) {
    if (strcmp(next[row], curr[row]) == 0)
      continue;

    printf("\x1b[%d;1H%s" C_RESET "\x1b[K", row + 1, next[row]);
    memcpy(curr[row], next[row], LINE_BYTES);
  }
  fflush(stdout);
}

void screen_invalidate(void) {
  printf("\x1b[2J");
  for (int row = 0; row < SCREEN_ROWS; row++)
    curr[row][0] = '\0';
}
