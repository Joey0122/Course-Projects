#include "deck.h"
#include <stdexcept>

Deck::Deck() {
    reset();
}

void Deck::reset() {
    int deckIndex = 0;
    for (int suit = static_cast<int>(Suit::SPADES); suit <= static_cast<int>(Suit::DIAMONDS); ++suit) {
        for (int spot = static_cast<int>(Spot::TWO); spot <= static_cast<int>(Spot::ACE); ++spot) {
            deck[deckIndex].suit = static_cast<Suit>(suit);
            deck[deckIndex].spot = static_cast<Spot>(spot);
            deckIndex++;
        }
    }
    next = 0;
}

void Deck::shuffle(int n) {
    Card tempDeck[DeckSize];
    int leftIndex = 0;
    int rightIndex = n;
    int tempIndex = 0;
    next = 0;

    while (rightIndex < DeckSize && leftIndex < n) {
        tempDeck[tempIndex++] = deck[rightIndex++];
        tempDeck[tempIndex++] = deck[leftIndex++];
    }

    while (rightIndex < DeckSize) {
        tempDeck[tempIndex++] = deck[rightIndex++];
    }

    while (leftIndex < n) {
        tempDeck[tempIndex++] = deck[leftIndex++];
    }

    for (int idx = 0; idx < DeckSize; ++idx) {
        deck[idx] = tempDeck[idx];
    }
}

Card Deck::deal() {
    if (next >= DeckSize) {
        throw DeckEmpty();
    }
    return deck[next++];
}

int Deck::cardsLeft() const {
    return DeckSize - next;
}
