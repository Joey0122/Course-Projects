#include <cassert>
#include <cstdint>
#include <cstdio>

#include "rand.h"

namespace {

int initialized = 0;

/* Period parameters */
constexpr int MT_N = 624;
constexpr int MT_M = 397;
constexpr uint32_t MATRIX_A = 0x9908b0dfU;   /* constant vector a */
constexpr uint32_t UPPER_MASK = 0x80000000U; /* most significant w-r bits */
constexpr uint32_t LOWER_MASK = 0x7fffffffU; /* least significant r bits */
constexpr uint32_t FULL_MASK = 0xffffffffU;

/* Initialization parameters */
constexpr uint32_t MT_INIT_MULT = 1812433253U;
constexpr int MT_INIT_SHIFT = 30;
constexpr uint32_t MT_DEFAULT_SEED = 5489U;

/* Tempering parameters */
constexpr int MT_TEMPER_SHIFT_U = 11;
constexpr int MT_TEMPER_SHIFT_S = 7;
constexpr uint32_t MT_TEMPER_MASK_B = 0x9d2c5680U;
constexpr int MT_TEMPER_SHIFT_T = 15;
constexpr uint32_t MT_TEMPER_MASK_C = 0xefc60000U;
constexpr int MT_TEMPER_SHIFT_L = 18;

constexpr uint32_t MT_LSB_MASK = 0x1U;

uint32_t mt[MT_N];  /* the array for the state vector  */
int mti = MT_N + 1; /* mti==MT_N+1 means mt[MT_N] is not initialized */

/* initializes mt[MT_N] with a seed */
void init_genrand(uint32_t seed) {
  mt[0] = seed & FULL_MASK;
  for (mti = 1; mti < MT_N; mti++) {
    mt[mti] = ((MT_INIT_MULT * (mt[mti - 1] ^ (mt[mti - 1] >> MT_INIT_SHIFT))) +
               static_cast<uint32_t>(mti));
    mt[mti] &= FULL_MASK;
  }
}

/* generates a random number on [0,0xffffffff]-interval */
uint32_t genrand_int32(void) {
  uint32_t val = 0;
  static const uint32_t mag01[2] = {0x0U, MATRIX_A};

  if (mti >= MT_N) {
    int idx = 0;

    if (mti == MT_N + 1) {
      init_genrand(MT_DEFAULT_SEED);
    }

    for (idx = 0; idx < MT_N - MT_M; idx++) {
      val = (mt[idx] & UPPER_MASK) | (mt[idx + 1] & LOWER_MASK);
      mt[idx] = mt[idx + MT_M] ^ (val >> 1) ^ mag01[val & MT_LSB_MASK];
    }
    for (; idx < MT_N - 1; idx++) {
      val = (mt[idx] & UPPER_MASK) | (mt[idx + 1] & LOWER_MASK);
      mt[idx] = mt[idx + (MT_M - MT_N)] ^ (val >> 1) ^ mag01[val & MT_LSB_MASK];
    }
    val = (mt[MT_N - 1] & UPPER_MASK) | (mt[0] & LOWER_MASK);
    mt[MT_N - 1] = mt[MT_M - 1] ^ (val >> 1) ^ mag01[val & MT_LSB_MASK];

    mti = 0;
  }

  val = mt[mti++];

  /* Tempering */
  val ^= (val >> MT_TEMPER_SHIFT_U);
  val ^= ((val << MT_TEMPER_SHIFT_S) & MT_TEMPER_MASK_B);
  val ^= ((val << MT_TEMPER_SHIFT_T) & MT_TEMPER_MASK_C);
  val ^= (val >> MT_TEMPER_SHIFT_L);

  return val;
}

}  // namespace

int get_cut(void) {
  if (initialized == 0) {
    init_genrand(0);
    initialized = 1;
  }

  const int max_val = 39;
  const int min_val = 13;
  const int spread = max_val - min_val + 1;

  const uint32_t rng = genrand_int32();
  const int offset = static_cast<int>(rng % static_cast<uint32_t>(spread));
  return min_val + offset;
}
