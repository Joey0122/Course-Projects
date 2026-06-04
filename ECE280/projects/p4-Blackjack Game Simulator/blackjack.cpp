#include <iostream>
#include <string>
#include <cstdlib>
#include "deck.h"
#include "player.h"
#include "rand.h"

namespace {
constexpr int SHUFFLE_COUNT = 7;
constexpr unsigned int MINIMUM_BET = 5;
constexpr int BLACKJACK_TOTAL = 21;
constexpr int PAYOUT_MULTIPLIER = 3;
constexpr int PAYOUT_DIVISOR = 2;
constexpr int MIN_CARDS_BEFORE_SHUFFLE = 20;
constexpr int DEALER_STAND_LIMIT = 17;

void printCard(const Card& card) {
    std::cout << SpotNames[static_cast<int>(card.spot)] << " of " << SuitNames[static_cast<int>(card.suit)];
}

void doShuffle(Deck& deck, Player* player) {
    std::cout << "Shuffling the deck\n";
    for (int shuffleIndex = 0; shuffleIndex < SHUFFLE_COUNT; ++shuffleIndex) {
        const int cut = get_cut();
        std::cout << "cut at " << cut << "\n";
        deck.shuffle(cut);
    }
    player->shuffled();
}

void resolveWinner(unsigned int& bankroll, const int wager, const Hand& phand, const Hand& dhand) {
    if (dhand.handValue().count > phand.handValue().count) {
        std::cout << "Dealer wins\n";
        bankroll -= static_cast<unsigned int>(wager);
    } else if (dhand.handValue().count < phand.handValue().count) {
        std::cout << "Player wins\n";
        bankroll += static_cast<unsigned int>(wager);
    } else {
        std::cout << "Push\n";
    }
}

void playHandLogic(unsigned int& bankroll, Deck& deck, Player* player) {
    const int wager = player->bet(bankroll, MINIMUM_BET);
    std::cout << "Player bets " << wager << "\n";

    const Card p1 = deck.deal();
    std::cout << "Player dealt ";
    printCard(p1);
    std::cout << "\n";
    player->expose(p1);

    const Card d1 = deck.deal();
    std::cout << "Dealer dealt ";
    printCard(d1);
    std::cout << "\n";
    player->expose(d1);

    const Card p2 = deck.deal();
    std::cout << "Player dealt ";
    printCard(p2);
    std::cout << "\n";
    player->expose(p2);

    const Card hole = deck.deal();

    Hand phand;
    phand.addCard(p1);
    phand.addCard(p2);

    Hand dhand;
    dhand.addCard(d1);
    dhand.addCard(hole);

    if (phand.handValue().count == BLACKJACK_TOTAL) {
        std::cout << "Player dealt natural 21\n";
        bankroll += static_cast<unsigned int>((PAYOUT_MULTIPLIER * wager) / PAYOUT_DIVISOR);
        return;
    }

    while (player->draw(d1, phand)) {
        const Card dealt = deck.deal();
        std::cout << "Player dealt ";
        printCard(dealt);
        std::cout << "\n";
        player->expose(dealt);
        phand.addCard(dealt);
        if (phand.handValue().count > BLACKJACK_TOTAL) {
            break;
        }
    }

    std::cout << "Player's total is " << phand.handValue().count << "\n";

    if (phand.handValue().count > BLACKJACK_TOTAL) {
        std::cout << "Player busts\n";
        bankroll -= static_cast<unsigned int>(wager);
        return;
    }

    std::cout << "Dealer's hole card is ";
    printCard(hole);
    std::cout << "\n";
    player->expose(hole);

    while (dhand.handValue().count < DEALER_STAND_LIMIT) {
        const Card dealt = deck.deal();
        std::cout << "Dealer dealt ";
        printCard(dealt);
        std::cout << "\n";
        player->expose(dealt);
        dhand.addCard(dealt);
    }

    std::cout << "Dealer's total is " << dhand.handValue().count << "\n";

    if (dhand.handValue().count > BLACKJACK_TOTAL) {
        std::cout << "Dealer busts\n";
        bankroll += static_cast<unsigned int>(wager);
    } else {
        resolveWinner(bankroll, wager, phand, dhand);
    }
}
}  // namespace

int main(int argc, const char* const argv[]) {
    try {
        if (argc != 4) {
            return 1;
        }

        unsigned int bankroll = static_cast<unsigned int>(std::stoul(argv[1]));
        const int total_hands = std::stoi(argv[2]);
        const std::string player_type = argv[3];

        Player* player = nullptr;
        if (player_type == "simple") {
            player = get_Simple();
        } else if (player_type == "counting") {
            player = get_Counting();
        } else {
            return 1;
        }

        Deck deck;
        Hand phand;
        Hand dhand;
        int thishand = 0;

        doShuffle(deck, player);

        while (bankroll >= MINIMUM_BET && thishand < total_hands) {
            phand.discardAll();
            dhand.discardAll();

            thishand++;
            std::cout << "Hand " << thishand << " bankroll " << bankroll << "\n";

            if (deck.cardsLeft() < MIN_CARDS_BEFORE_SHUFFLE) {
                doShuffle(deck, player);
            }

            playHandLogic(bankroll, deck, player);
            phand.discardAll();
            dhand.discardAll();
        }

        std::cout << "Player has " << bankroll << " after " << thishand << " hands\n";
    } catch (...) {
        return 1;
    }

    return 0;
}
