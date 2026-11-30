#include "joker.h"

const struct JokerInfo *joker_info(JokerId id) {
  static const struct JokerInfo infos[JOKER_COUNT] = {
      {"동전 투입구", 2, "항상 배수 +4", "한 판만 더 하고 가. 진짜 한 판만."},
      {"쌍둥이 네온", 3, "페어가 포함되면 배수 +8",
       "우린 어딜 가든 꼭 둘이야."},
      {"삼각 홀로그램", 4, "트리플이 포함되면 배수 +12",
       "셋은 모여야 좀 재밌어지지."},
      {"하이웨이", 4, "스트레이트면 배수 +12", "난 멈추지 않아."},
      {"페인트 봄", 4, "플러시면 배수 +10", "이왕이면 한 색으로 싹 칠하자고."},
      {"짝수 회로", 4, "득점한 짝수 카드마다 배수 +4",
       "홀수는 영 찝찝하단 말이지."},
      {"미니멀리스트", 5, "3장 이하로 내면 배수 +15",
       "세 장이면 충분해. 뭘 더 들고 다녀."},
      {"마스크맨", 4, "득점한 J, Q, K마다 칩 +30",
       "잘난 얼굴들은 나한테 맡겨."},
      {"절약왕", 4, "남은 버리기 1회당 칩 +30",
       "버리지 마. 다 쓸 데가 있다니까."},
      {"저금통", 5, "보유 $1당 칩 +2", "흔들어 봐. 소리 좋지?"},
      {"오버드라이브", 7, "마지막 내기면 배수 x3",
       "마지막 판? 이제야 시동이 걸리네."},
      {"더블 다운", 8, "배수 x2, 라운드마다 버리기 -1",
       "따면 두 배, 잃으면... 그건 그때 생각해."},
      {"파이브 스타", 7, "득점 카드가 5장이면 배수 x2",
       "다섯 장 꽉 채우면 별 다섯 개 줄게."},
      {"스택 오버플로", 6, "클리어할 때마다 배수 +2 누적",
       "계속 쌓아 봐. 언젠간 터질 테니까."},
      {"팁 항아리", 5, "클리어할 때마다 $3", "수고했어. 이건 넣어 둬."},
  };

  return &infos[id];
}

static int count_even(const struct JokerContext *context) {
  int count = 0;

  for (int i = 0; i < context->count; i++) {
    int rank = context->cards[i].rank;

    if (context->scoring[i] && rank <= 10 && rank % 2 == 0)
      count++;
  }
  return count;
}

static int count_face(const struct JokerContext *context) {
  int count = 0;

  for (int i = 0; i < context->count; i++) {
    int rank = context->cards[i].rank;

    if (context->scoring[i] && rank >= 11 && rank <= 13)
      count++;
  }
  return count;
}

static int count_scoring(const struct JokerContext *context) {
  int count = 0;

  for (int i = 0; i < context->count; i++)
    count += context->scoring[i];
  return count;
}

void joker_apply(const struct Joker *joker, const struct JokerContext *context,
                 long long *chips, long long *mult) {
  switch (joker->id) {
  case JOKER_COIN_SLOT:
    *mult += 4;
    break;
  case JOKER_TWIN_NEON:
    if (hand_contains(context->type, HAND_PAIR))
      *mult += 8;
    break;
  case JOKER_TRIANGLE:
    if (hand_contains(context->type, HAND_THREE))
      *mult += 12;
    break;
  case JOKER_HIGHWAY:
    if (hand_contains(context->type, HAND_STRAIGHT))
      *mult += 12;
    break;
  case JOKER_PAINT_BOMB:
    if (hand_contains(context->type, HAND_FLUSH))
      *mult += 10;
    break;
  case JOKER_EVEN_CIRCUIT:
    *mult += 4 * count_even(context);
    break;
  case JOKER_MINIMALIST:
    if (context->count <= 3)
      *mult += 15;
    break;
  case JOKER_MASKMAN:
    *chips += 30 * count_face(context);
    break;
  case JOKER_SAVER:
    *chips += 30 * context->discards;
    break;
  case JOKER_PIGGY:
    *chips += 2 * context->money;
    break;
  case JOKER_OVERDRIVE:
    if (context->hands == 1)
      *mult *= 3;
    break;
  case JOKER_DOUBLE_DOWN:
    *mult *= 2;
    break;
  case JOKER_FIVE_STAR:
    if (count_scoring(context) == 5)
      *mult *= 2;
    break;
  case JOKER_STACK_OVERFLOW:
    *mult += joker->counter;
    break;
  default: // 팁 항아리는 점수와 상관없다
    break;
  }
}
