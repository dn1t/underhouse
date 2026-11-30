#include "dealer.h"

const struct Dealer *dealer_regular(void) {
  static const struct Dealer dealer = {"일반 딜러", RULE_NONE, "없음",
                                       "편하게 앉으세요. 시작할까요?",
                                       "좋은 승부였습니다."};

  return &dealer;
}

const struct Dealer *dealer_boss(int floor) {
  static const struct Dealer bosses[] = {
      {"문지기 볼트", RULE_SUIT_SEAL, "무늬 하나는 점수 없음",
       "오늘 그 무늬는 출입 금지야.", "...들어가. 이번만이다."},
      {"코인", RULE_FORCE_FIVE, "반드시 5장을 내야 함",
       "푼돈 거는 손님은 안 받아.", "통이 크네. 실례했어."},
      {"슬롯 마담 루비", RULE_NO_DISCARD, "버리기 0회",
       "한번 돌린 릴은 못 되돌린단다.", "어머, 잭팟이네. 축하해."},
      {"마스크", RULE_FACE_SEAL, "J, Q, K는 점수 없음",
       "여기선 아무도 맨얼굴을 안 보여.", "...가면이 벗겨졌군."},
      {"에코", RULE_NO_REPEAT, "이미 낸 족보는 0점",
       "똑같은 수는... 똑같은 수는... 안 통해.",
       "새로운 수... 새로운 수였어..."},
      {"스퀴즈", RULE_SMALL_HAND, "손패 1장 감소", "자리가 좀 좁지? 참아.",
       "좁은 데서도 잘만 하네."},
      {"원샷", RULE_ONE_HAND, "내기 1회, 대신 목표 감소",
       "기회는 한 번이야. 다음은 없어.", "한 방이면 충분했네."},
      {"하우스 마스터 제로", RULE_SMALL_HAND | RULE_NO_REPEAT,
       "손패 1장 감소, 이미 낸 족보는 0점",
       "여기까지 온 건 네가 처음이야. 마지막이기도 하고.",
       "...졌다. 덱은 네가 가져가."},
  };

  return &bosses[floor - 1];
}

int dealer_is_sealed(int rules, Suit sealed_suit, struct Card card) {
  if ((rules & RULE_SUIT_SEAL) && card.suit == sealed_suit)
    return 1;
  if ((rules & RULE_FACE_SEAL) && card.rank >= 11 && card.rank <= 13)
    return 1;
  return 0;
}
