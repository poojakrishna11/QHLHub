
/**
 *=============================================================================
 * @file
 *   test_sin_af.cpp
 * @brief
 *   GoogleTest wrapper for qhmath_hvx_sin_af accuracy tests.
 *
 * @details
 *   - Ranges: { [-100,-1], [-3.14,3.14], [1,100] } (matches original .c). // turn12search2
 *   - Vector-length sweep 1..ARR_LEN; absolute tolerance = 0.000016f.      // turn12search2
 *   - Reference uses scalar sinf() (parity with original).                  // turn12search2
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

static const RangeF kRanges[] = {
  { -100.0f, -1.0f },
  { -3.14f,  3.14f },
  {  1.0f, 100.0f },
}; // from test_sin_af.c                        // turn12search2
static constexpr std::size_t kRangeCount = sizeof(kRanges) / sizeof(kRanges[0]);

static constexpr float kTolerance = 0.000016f; // original tolerance // turn12search2
} // namespace

class SinAfTest : public ::testing::Test {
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
    std::uniform_int_distribution<std::size_t> pick(0, kRangeCount - 1);
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      const RangeF& r = kRanges[pick(rng)];
      std::uniform_real_distribution<float> dist(r.lo, r.hi);
      in[i] = dist(rng);
    }
  }

  void GenerateReference() {
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      ref[i] = std::sinf(in[i]); // matches original reference // turn12search2
    }
  }
};

TEST_F(SinAfTest, AccuracyAcrossLengths) {
  for (uint32_t len = 1; len <= ARR_LEN; ++len) {
    std::fill(out.begin(), out.end(), 0.0f);
    qhmath_hvx_sin_af(in.data(), out.data(), len);

    for (uint32_t i = 0; i < len; ++i) {
      const float err = std::fabs(ref[i] - out[i]);
      EXPECT_LE(err, kTolerance)
        << "idx=" << i << " len=" << len
        << " x=" << in[i]
        << " ref=" << ref[i] << " got=" << out[i]
        << " err=" << err;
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
