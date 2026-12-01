#include "save.h"

#include <stdio.h>

#define SAVE_FILE "underhouse.sav"
#define MAX_FLOOR 9

struct Record save_load(void) {
  struct Record empty = {0, 0};
  struct Record record;
  FILE *file = fopen(SAVE_FILE, "r");

  if (file == NULL)
    return empty;

  int read = fscanf(file, "%d %lld", &record.floor, &record.score);

  fclose(file);
  if (read != 2 || record.floor < 0 || record.floor > MAX_FLOOR ||
      record.score < 0)
    return empty;
  return record;
}

void save_write(struct Record record) {
  FILE *file = fopen(SAVE_FILE, "w");

  if (file == NULL)
    return;

  fprintf(file, "%d %lld\n", record.floor, record.score);
  fclose(file);
}
