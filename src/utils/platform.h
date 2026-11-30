#ifndef PLATFORM_H
#define PLATFORM_H

enum {
  KEY_NONE = 0,
  KEY_ESC = 27,
  KEY_LEFT = 1000,
  KEY_RIGHT,
  KEY_UP,
  KEY_DOWN,
  KEY_ENTER
};

void plat_init(void);
void plat_shutdown(void);
int plat_getkey(void);
void plat_flush_input(void);
void plat_sleep(int ms);
void plat_get_size(int *cols, int *rows);

#endif
