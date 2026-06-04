#include "hand.h"

namespace {
constexpr int FACE_CARD_VALUE = 10;
constexpr int BLACKJACK_TOTAL = 21;
}

Hand::Hand() : curValue{0, false} {}

void Hand::discardAll() {
    curValue.count = 0;
    curValue.soft = false;
}

void Hand::addCard(Card card) {
    int val = 0;
    if (card.spot == Spot::ACE) {
        val = 1;
    } else if (card.spot <= Spot::TEN) {
        val = static_cast<int>(card.spot) + 2;
    } else {
        val = FACE_CARD_VALUE;
    }

    curValue.count += val;

    if (card.spot == Spot::ACE && !curValue.soft && curValue.count + FACE_CARD_VALUE <= BLACKJACK_TOTAL) {
        curValue.count += FACE_CARD_VALUE;
        curValue.soft = true;
    }

    if (curValue.count > BLACKJACK_TOTAL && curValue.soft) {
        curValue.count -= FACE_CARD_VALUE;
        curValue.soft = false;
    }
}

HandValue Hand::handValue() const {
    return curValue;
}
