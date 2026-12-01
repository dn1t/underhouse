#ifndef SCREEN_H
#define SCREEN_H

#define SCREEN_ROWS 30
#define SCREEN_COLS 80

#define C_RESET "\x1b[0m"
#define C_CYAN "\x1b[96m"
#define C_MAGENTA "\x1b[95m"
#define C_YELLOW "\x1b[93m"
#define C_RED "\x1b[91m"
#define C_GRAY "\x1b[90m"

void screen_clear(void);
void screen_set(int row, const char *fmt, ...);
void screen_add(int row, const char *fmt, ...);
void screen_center(int row, const char *color, const char *text);
void screen_flush(void);
void screen_invalidate(void);

int text_width(const char *s);

#endif
