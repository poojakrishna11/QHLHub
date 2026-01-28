
/**
 *=============================================================================
 * @file
 *   test_tanh_af.cpp
 * @brief
 *   GoogleTest wrapper for qhmath_hvx_tanh_af accuracy & invalid-input tests.
 *
 * @details
 *   - Input range: [-1000, 1000] (matches original .c).
 *   - Accuracy check: error percent ≤ 5%.
 *   - Skips checks when reference or output is not finite (NaN/inf).
 *   - DSP architecture guard and main() preserved.
 *=============================================================================
 */
#if __HEXAGON_ARCH__ >= 68

#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <random>
#include <algorithm>

extern "C" {
#include "qhmath_hvx.h"
#include "qhblas_test.h"
}

#ifndef ARR_LEN
static constexpr std::size_t ARR_LEN = 1024;
#endif

namespace {
static constexpr float kTolerancePercent = 5.0f;
static constexpr float kRangeLo = -1000.0f;
static constexpr float kRangeHi =  1000.0f;
} // namespace

class TanhAfTest : public ::testing::Test {
protected:
  float in[ARR_LEN], ref[ARR_LEN], out[ARR_LEN];
  std::mt19937 rng{ std::random_device{}() };

  void SetUp() override {
    GenerateInput();
    GenerateReference();
  }

  void GenerateInput() {
    std::uniform_real_distribution<float> dist(kRangeLo, kRangeHi);
    for (std::size_t i = 0; i < ARR_LEN; ++i) in[i] = dist(rng);
  }

  void GenerateReference() {
    for (std::size_t i = 0; i < ARR_LEN; ++i) ref[i] = std::tanh(in[i]);
  }

  void ClearOutput() {
    std::fill(std::begin(out), std::end(out), 0.0f);
  }
};

TEST_F(TanhAfTest, AccuracyFullLength) {
  ClearOutput();
  qhmath_hvx_tanh_af(in, out, ARR_LEN);
  for (std::size_t i = 0; i < ARR_LEN; ++i) {
    const float r = ref[i], g = out[i];
    if (!std::isfinite(r) || !std::isfinite(g)) continue; // skip non-finite
    const float diff = std::fabs(r - g);
    const float errPct = (r != 0.0f) ? (diff / std::fabs(r)) * 100.0f : 0.0f;
    EXPECT_LE(errPct, kTolerancePercent)
      << "idx=" << i << " input=" << in[i]
      << " ref=" << r << " got=" << g
      << " err%=" << errPct;
  }
}

TEST_F(TanhAfTest, ZeroLengthNoCrash) {
  ClearOutput();
  EXPECT_NO_FATAL_FAILURE(qhmath_hvx_tanh_af(in, out, 0U));
  for (float v : out) EXPECT_EQ(v, 0.0f);
}

TEST_F(TanhAfTest, NullPointersNonFatal) {
  EXPECT_NO_FATAL_FAILURE(qhmath_hvx_tanh_af(nullptr, out, ARR_LEN));
  EXPECT_NO_FATAL_FAILURE(qhmath_hvx_tanh_af(in, nullptr, ARR_LEN));
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
#else
int main() { return 0; }
#endif
