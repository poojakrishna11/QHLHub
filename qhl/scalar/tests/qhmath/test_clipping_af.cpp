
/**
 * GoogleTest wrapper for qhmath_clipping_af
 * Maintains exact API synchronization with qhmath.h:
 *   int32_t qhmath_clipping_af(float_a8_t* input, float_a8_t* output, uint32_t size,
 *                              float low_level, float high_level);
 */
#include "gtest/gtest.h"
#include "qhmath.h"

#include <cmath>
#include <cstdint>
#include <algorithm>

#ifndef TEST_INPUTS_CNT
#define TEST_INPUTS_CNT 1024
#endif

static float_a8_t in_buf[TEST_INPUTS_CNT];
static float_a8_t out_buf[TEST_INPUTS_CNT];
static float_a8_t ref_buf[TEST_INPUTS_CNT];

static void fill_inputs() {
  srand(0);
  for (uint32_t i = 0; i < TEST_INPUTS_CNT; ++i) {
    float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    float v = -10.0f + 20.0f * r;
    in_buf[i] = v;
  }
}

static void make_reference(float low, float high, uint32_t n) {
  for (uint32_t i = 0; i < n; ++i) {
    float v = static_cast<float>(in_buf[i]);
    ref_buf[i] = (v < low) ? low : (v > high ? high : v);
  }
}

TEST(ClippingAf, InvalidInputs) {
  fill_inputs();
  EXPECT_EQ(qhmath_clipping_af(nullptr, out_buf, TEST_INPUTS_CNT, -1.0f, 3.3f), -1);
  EXPECT_EQ(qhmath_clipping_af(in_buf, nullptr, TEST_INPUTS_CNT, -1.0f, 3.3f), -1);
  EXPECT_EQ(qhmath_clipping_af(nullptr, nullptr, TEST_INPUTS_CNT, -1.0f, 3.3f), -1);
  EXPECT_EQ(qhmath_clipping_af(in_buf, out_buf, 0u, -1.0f, 3.3f), -1);
}

TEST(ClippingAf, BoundaryThresholds) {
  const float low = -1.1f;
  const float high = 3.3f;
  float_a8_t local_in[6] = { low - 1e-6f, low, low + 1e-6f, high - 1e-6f, high, high + 1e-6f };
  float_a8_t local_out[6] = {0};
  float_a8_t local_ref[6] = {0};
  for (int i = 0; i < 6; ++i) {
    float v = static_cast<float>(local_in[i]);
    local_ref[i] = (v < low) ? low : (v > high ? high : v);
  }
  ASSERT_EQ(qhmath_clipping_af(local_in, local_out, 6u, low, high), 0);
  for (int i = 0; i < 6; ++i) {
    EXPECT_EQ(static_cast<float>(local_out[i]), static_cast<float>(local_ref[i])) << "Index " << i;
  }
}

TEST(ClippingAf, FullRangeRandom) {
  const float low = -1.1f, high = 3.3f;
  fill_inputs();
  make_reference(low, high, TEST_INPUTS_CNT);
  ASSERT_EQ(qhmath_clipping_af(in_buf, out_buf, TEST_INPUTS_CNT, low, high), 0);
  for (uint32_t i = 0; i < TEST_INPUTS_CNT; ++i) {
    EXPECT_FLOAT_EQ(static_cast<float>(out_buf[i]), static_cast<float>(ref_buf[i])) << "Index " << i;
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
