#ifndef CARD_H
#define CARD_H

#include <cstdint>

constexpr int NUM_SUITS = 4;
constexpr int NUM_SPOTS = 13;

enum class Suit : uint8_t { SPADES, HEARTS, CLUBS, DIAMONDS };

extern const char *const SuitNames[NUM_SUITS];

enum class Spot : uint8_t {
  TWO,
  THREE,
  FOUR,
  FIVE,
  SIX,
  SEVEN,
  EIGHT,
  NINE,
  TEN,
  JACK,
  QUEEN,
  KING,
  ACE
};

extern const char *const SpotNames[NUM_SPOTS];

struct Card {
  Spot spot;
  Suit suit;
};

#endif  // CARD_H
