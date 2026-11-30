#include "utils/platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  plat_init();
  srand((unsigned)time(NULL));

  printf("Hello, World!\n");
  plat_getkey();

  plat_shutdown();
  return 0;
}
