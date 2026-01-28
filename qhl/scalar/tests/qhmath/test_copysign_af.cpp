
/**
 * GoogleTest wrapper for qhmath_copysign_af
 * Maintains exact API synchronization with qhmath.h:
 *   int32_t qhmath_copysign_af(float_a8_t* input, float_a8_t* output, uint32_t size, float y);
 */
#include "gtest/gtest.h"
#include "qhmath.h"

#include <cmath>
#include <cstdint>
#include <algorithm>

#ifndef TEST_DATA_CNT
#define TEST_DATA_CNT 1024
#endif

static float_a8_t in_data[TEST_DATA_CNT];
static float_a8_t out_data[TEST_DATA_CNT];
static float_a8_t ref_data[TEST_DATA_CNT];

static void make_inputs() {
  for (uint32_t i = 0; i < TEST_DATA_CNT; ++i) {
    float v = static_cast<float>((static_cast<int>(i % 17) - 8)) * 1.25f;
    if (i % 13 == 0) v = 0.0f;
    if (i % 29 == 0) v = -0.0f;
    in_data[i] = v;
  }
}

static void build_reference(float y) {
  const bool y_sign = std::signbit(y);
  for (uint32_t i = 0; i < TEST_DATA_CNT; ++i) {
    float mag = std::fabs(static_cast<float>(in_data[i]));
    ref_data[i] = std::copysign(mag, y_sign ? -1.0f : +1.0f);
  }
}

TEST(CopysignAf, InvalidInputs) {
  make_inputs();
  EXPECT_EQ(qhmath_copysign_af(nullptr, out_data, TEST_DATA_CNT, +1.0f), -1);
  EXPECT_EQ(qhmath_copysign_af(in_data, nullptr, TEST_DATA_CNT, +1.0f), -1);
  EXPECT_EQ(qhmath_copysign_af(nullptr, nullptr, TEST_DATA_CNT, +1.0f), -1);
  EXPECT_EQ(qhmath_copysign_af(in_data, out_data, 0u, +1.0f), -1);
}

TEST(CopysignAf, SignSweep) {
  make_inputs();
  const float ys[] = { +1.0f, -1.0f, +0.0f, -0.0f, +INFINITY, -INFINITY, NAN };
  for (float y : ys) {
    std::fill(std::begin(out_data), std::end(out_data), static_cast<float_a8_t>(0.0f));
    build_reference(y);
    ASSERT_EQ(qhmath_copysign_af(in_data, out_data, TEST_DATA_CNT, y), 0);
    for (uint32_t i = 0; i < TEST_DATA_CNT; ++i) {
      EXPECT_EQ(std::fabs(static_cast<float>(out_data[i])), std::fabs(static_cast<float>(ref_data[i])))
        << "Magnitude mismatch at i=" << i;
      EXPECT_EQ(std::signbit(static_cast<float>(out_data[i])), std::signbit(static_cast<float>(ref_data[i])))
        << "Sign mismatch at i=" << i;
    }
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
