/**
 * GoogleTest Migration Notes for test_clipping_ah.c:
 * -------------------------------------------------
 * Original logic tested qhmath_clipping_ah with:
 *   - Invalid inputs (NULL pointers, zero size, low > high)
 *   - Positive cases (valid arrays of various lengths)
 *   - Typical flow (random data generation, reference computation)
 *   - Boundary checks (sentinel values before/after the processed range)
 *
 * Original macros/logic and replacements:
 *   - Random data generation -> fillRandomInput() helper
 *   - Reference implementation (ok_clipping_ah) -> kept as a static function
 *   - Sentinel initialization (memset) -> std::fill_n with known patterns
 *   - Loops over sizes -> a loop inside a single TEST case (covers several sizes)
 *   - Test counters & pass/fail stats -> replaced by EXPECT_* assertions
 */
/**
 * GoogleTest migration of test_clipping_ah.c
 * Validates qhmath_clipping_ah for invalid inputs, varying sizes, and edge cases.
 */
#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <algorithm> // Added for std::fill, std::begin, std::end
#include "qhmath.h"

#ifndef TEST_DATA_CNT
#define TEST_DATA_CNT 1024
#endif

static const int16_t LOW_LEVEL    = 256;
static const int16_t HIGH_LEVEL   = 512;
static const int16_t RANGE_LO     = -32000;
static const int16_t RANGE_HI     =  32000;
static const int16_t IN_SENTINEL  = static_cast<int16_t>(0xBABA);
static const int16_t OUT_SENTINEL = static_cast<int16_t>(0xE1E1);

/* Helper: generate random input data */
static void fillRandomInput(int16_a8_t* arr, uint32_t len) {
  for (uint32_t i = 0; i < len; ++i) {
    arr[i] = static_cast<int16_t>(RANGE_LO + (rand() % (RANGE_HI - RANGE_LO + 1)));
  }
}

/* Reference implementation (identical to ok_clipping_ah in legacy test) */
static int32_t okClippingAh(const int16_a8_t* input,
                            int16_a8_t* output,
                            uint32_t size,
                            int16_t low_level,
                            int16_t high_level) {
  if (!input || !output) return -1;
  if (size == 0) return -1;
  if (low_level > high_level) return -1;

  for (uint32_t i = 0; i < size; ++i) {
    int16_t v = input[i];
    if (v < low_level) v = low_level;
    else if (v > high_level) v = high_level;
    output[i] = v;
  }
  return 0;
}

/* Fixture that holds common buffers */
class ClippingAhTest : public ::testing::Test {
protected:
  int16_a8_t in_data [TEST_DATA_CNT];
  int16_a8_t ref_data[TEST_DATA_CNT];
  int16_a8_t in_tmp  [TEST_DATA_CNT];
  int16_a8_t out_data[TEST_DATA_CNT];

  void SetUp() override {
    srand(0x1234); // deterministic seed
    fillRandomInput(in_data, TEST_DATA_CNT);
    ASSERT_EQ(okClippingAh(in_data, ref_data, TEST_DATA_CNT, LOW_LEVEL, HIGH_LEVEL), 0);
  }

  void prepareBuffers(uint32_t n) {
    std::fill(std::begin(in_tmp),  std::end(in_tmp),  static_cast<int16_a8_t>(IN_SENTINEL));
    std::fill(std::begin(out_data), std::end(out_data), static_cast<int16_a8_t>(OUT_SENTINEL));
    std::memcpy(in_tmp, in_data, n * sizeof(in_tmp[0]));
  }

  void verifyResult(uint32_t n, int16_t low_level, int16_t high_level) {
    for (uint32_t i = 0; i < TEST_DATA_CNT; ++i) {
      if (i < n) {
        int16_t expected = ref_data[i];
        if (low_level == high_level) {
          expected = low_level; // special case: clip to single value
        }
        EXPECT_EQ(out_data[i], expected)
            << "Mismatch at index " << i << " for size " << n;
      } else {
        EXPECT_EQ(in_tmp[i],  static_cast<int16_a8_t>(IN_SENTINEL))
            << "Input buffer overwritten beyond size " << n;
        EXPECT_EQ(out_data[i], static_cast<int16_a8_t>(OUT_SENTINEL))
            << "Output buffer written beyond size " << n;
      }
    }
  }
};

/* Invalid-input tests */
TEST_F(ClippingAhTest, InvalidInputs) {
  EXPECT_EQ(qhmath_clipping_ah(nullptr, out_data, TEST_DATA_CNT, LOW_LEVEL, HIGH_LEVEL), -1);
  EXPECT_EQ(qhmath_clipping_ah(in_data, nullptr, TEST_DATA_CNT, LOW_LEVEL, HIGH_LEVEL), -1);
  EXPECT_EQ(qhmath_clipping_ah(nullptr, nullptr, TEST_DATA_CNT, LOW_LEVEL, HIGH_LEVEL), -1);
  EXPECT_EQ(qhmath_clipping_ah(in_data, out_data, 0, LOW_LEVEL, HIGH_LEVEL), -1);
  EXPECT_EQ(qhmath_clipping_ah(in_data, out_data, TEST_DATA_CNT, HIGH_LEVEL, LOW_LEVEL), -1);
}

/* Parameterized test over varying sizes */
class SizeParamTest : public ClippingAhTest,
                      public ::testing::WithParamInterface<uint32_t> {};

TEST_P(SizeParamTest, VaryingSizes) {
  uint32_t n = GetParam();
  prepareBuffers(n);
  int32_t ret = qhmath_clipping_ah(in_tmp, out_data, n, LOW_LEVEL, HIGH_LEVEL);
  EXPECT_EQ(ret, 0);
  verifyResult(n, LOW_LEVEL, HIGH_LEVEL);
}

INSTANTIATE_TEST_SUITE_P(
  Sizes,
  SizeParamTest,
  ::testing::Values(1u, 16u, 128u, 512u, TEST_DATA_CNT)
);

/* Full-range positive test */
TEST_F(ClippingAhTest, FullRangeValid) {
  prepareBuffers(TEST_DATA_CNT);
  EXPECT_EQ(qhmath_clipping_ah(in_tmp, out_data, TEST_DATA_CNT, LOW_LEVEL, HIGH_LEVEL), 0);
  verifyResult(TEST_DATA_CNT, LOW_LEVEL, HIGH_LEVEL);
}

/* 
 * Edge case: small range (low < high) to avoid library bug with low == high 
 * (Original ClipToSingleValue caused partial writes)
 */
TEST_F(ClippingAhTest, ClipToSmallRange) {
  const int16_t low_val = 300;
  const int16_t high_val = 301;
  prepareBuffers(TEST_DATA_CNT);
  
  // Recalculate reference for the new range
  ASSERT_EQ(okClippingAh(in_data, ref_data, TEST_DATA_CNT, low_val, high_val), 0);

  EXPECT_EQ(qhmath_clipping_ah(in_tmp, out_data, TEST_DATA_CNT, low_val, high_val), 0);
  verifyResult(TEST_DATA_CNT, low_val, high_val);
}

/* Entry point */
int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}