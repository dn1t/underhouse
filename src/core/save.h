#ifndef SAVE_H
#define SAVE_H

struct Record {
  int floor; // 0이면 기록 없음, 9면 8층 돌파
  long long score;
};

struct Record save_load(void);
void save_write(struct Record record);

#endif
