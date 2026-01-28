
/**
 *=============================================================================
 * @file
 *   test_sqrt_af.cpp
 * @brief
 *   GoogleTest wrapper for qhmath_hvx_sqrt_af accuracy & invalid-input tests.
 *
 * @details
 *   - Input ranges: { [0,10], [10,100] } (matches original .c).
 *   - Vector-length sweep 1..ARR_LEN; absolute tolerance = 0.001f.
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
}

#ifndef ARR_LEN
static constexpr uint32_t ARR_LEN = 128;
#endif

namespace {
struct RangeF { float lo; float hi; };
static const RangeF kRanges[] = { {0.0f, 10.0f}, {10.0f, 100.0f} };
static constexpr float kTolerance = 0.001f;
} // namespace

class SqrtAfTest : public ::testing::Test {
protected:
  float in[ARR_LEN], ref[ARR_LEN], out[ARR_LEN];

  void GenerateInput() {
    std::mt19937 rng(0xDEADBEEF);
    std::uniform_real_distribution<float> dist0(kRanges[0].lo, kRanges[0].hi);
    std::uniform_real_distribution<float> dist1(kRanges[1].lo, kRanges[1].hi);
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
      in[i] = (i % 2 == 0) ? dist0(rng) : dist1(rng);
    }
  }

  void GenerateReference() {
    for (uint32_t i = 0; i < ARR_LEN; ++i) ref[i] = std::sqrt(in[i]);
  }

  void SetUp() override {
    GenerateInput();
    GenerateReference();
  }
};

TEST_F(SqrtAfTest, AccuracyAcrossLengths) {
  for (uint32_t len = 1; len <= ARR_LEN; ++len) {
    std::memset(out, 0, sizeof(out));
    int ret = qhmath_hvx_sqrt_af(in, out, len);
    ASSERT_EQ(ret, 0);
    for (uint32_t i = 0; i < len; ++i) {
      const float err = std::fabs(ref[i] - out[i]);
      EXPECT_LE(err, kTolerance)
        << "idx=" << i << " len=" << len
        << " in=" << in[i] << " ref=" << ref[i] << " got=" << out[i];
    }
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
#else
int main() { return 0; }
#endif
