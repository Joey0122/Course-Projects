#include "player.h"

namespace {
constexpr int LIMIT_HARD_11 = 11;
constexpr int LIMIT_HARD_12 = 12;
constexpr int LIMIT_HARD_16 = 16;
constexpr int LIMIT_SOFT_17 = 17;
constexpr int LIMIT_SOFT_18 = 18;

class SimplePlayer : public Player {
 public:
    int bet(unsigned int /*bankroll*/, unsigned int minimum) override {
        return static_cast<int>(minimum);
    }

    bool draw(Card dealer, const Hand &player) override {
        const HandValue hv = player.handValue();

        if (!hv.soft) {
            if (hv.count <= LIMIT_HARD_11) {
                return true;
            }
            if (hv.count == LIMIT_HARD_12) {
                return dealer.spot < Spot::FOUR || dealer.spot > Spot::SIX;
            }
            if (hv.count <= LIMIT_HARD_16) {
                return dealer.spot < Spot::TWO || dealer.spot > Spot::SIX;
            }
            return false;
        }

        if (hv.count <= LIMIT_SOFT_17) {
            return true;
        }
        if (hv.count == LIMIT_SOFT_18) {
            return dealer.spot != Spot::TWO && dealer.spot != Spot::SEVEN && dealer.spot != Spot::EIGHT;
        }
        return false;
    }

    void expose(Card /*card*/) override {
    }

    void shuffled() override {
    }
};

class CountingPlayer : public SimplePlayer {
 private:
    int count = 0;

 public:
    int bet(unsigned int bankroll, unsigned int minimum) override {
        if (count >= 2 && bankroll >= minimum * 2) {
            return static_cast<int>(minimum * 2);
        }
        return static_cast<int>(minimum);
    }

    void expose(Card card) override {
        if (card.spot >= Spot::TEN || card.spot == Spot::ACE) {
            count--;
        } else if (card.spot >= Spot::TWO && card.spot <= Spot::SIX) {
            count++;
        }
    }

    void shuffled() override {
        count = 0;
    }
};

SimplePlayer simple_player;
CountingPlayer counting_player;

}  // namespace

Player *get_Simple() {
    return &simple_player;
}

Player *get_Counting() {
    return &counting_player;
}
