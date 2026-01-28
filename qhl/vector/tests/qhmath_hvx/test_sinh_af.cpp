
/**
 *=============================================================================
 * @file
 *   test_sinh_af.cpp
 * @brief
 *   GoogleTest wrapper for qhmath_hvx_sinh_af accuracy tests.
 *
 * @details
 *   - Range: { [-80, 80] } (matches original .c).                 // turn12search1
 *   - Vector-length sweep (original loops effectively only ARR_LEN).
 *   - Reference uses scalar std::sinh().
 *   - Check uses percent error: |ref - got| / |ref| * 100 > 5% -> fail,   // turn12search1
 *     matching the original threshold.
 *   - Architecture guard and main() preserved.
 *=============================================================================
 */
#if __HEXAGON_ARCH__ >= 68

#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <random>
#include <algorithm>
#include <vector>

extern "C" {
#include "qhmath_hvx.h"
#include "qhblas_test.h"
}

#ifndef ARR_LEN
static constexpr std::size_t ARR_LEN = 256;
#endif

namespace {
struct RangeF { float lo; float hi; };
static const RangeF kRange = { -80.0f, 80.0f }; // from test_sinh_af.c // turn12search1
static constexpr float kPercentThreshold = 5.0f; // original threshold  // turn12search1
} // namespace

class SinhAfTest : public ::testing::Test {
protected:
  std::vector<float> in, out, ref;
  std::mt19937 rng{ std::random_device{}() };

  void SetUp() override {
    in.resize(ARR_LEN);
    out.resize(ARR_LEN);
    ref.resize(ARR_LEN);
    GenerateInputs();
    GenerateReference();
  }

  void GenerateInputs() {
    std::uniform_real_distribution<float> dist(kRange.lo, kRange.hi);
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      in[i] = dist(rng);
    }
  }

  void GenerateReference() {
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      ref[i] = std::sinh(in[i]); // matches original reference // turn12search1
    }
  }
};

TEST_F(SinhAfTest, AccuracyPercentThreshold) {
  // Original .c runs only for ARR_LEN; we additionally allow len sweep == ARR_LEN.
  const uint32_t len = static_cast<uint32_t>(ARR_LEN);
  std::fill(out.begin(), out.end(), 0.0f);
  qhmath_hvx_sinh_af(in.data(), out.data(), len);

  for (uint32_t i = 0; i < len; ++i) {
    const float r = ref[i];
    const float g = out[i];

    // Avoid divide-by-zero: if |ref| == 0, percent error is 0 by definition here.
    const float denom = std::fabs(r);
    const float pct_err = (denom > 0.0f) ? (std::fabs(r - g) / denom) * 100.0f : 0.0f;

    EXPECT_LE(pct_err, kPercentThreshold)
      << "idx=" << i << " len=" << len
      << " x=" << in[i]
      << " ref=" << r << " got=" << g
      << " percent_err=" << pct_err;
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
#else
int main() { return 0; }
#endif
