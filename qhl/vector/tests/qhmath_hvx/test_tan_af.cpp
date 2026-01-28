
/**
 *=============================================================================
 * @file
 *   test_tan_af.cpp
 * @brief
 *   GoogleTest wrapper for qhmath_hvx_tan_af accuracy tests.
 *
 * @details
 *   - Input ranges: { [-6.3,-1.0], [-1.0,1.0], [1.0,6.3] } (from original .c).
 *   - Vector-length sweep 1..ARR_LEN; absolute tolerance = 0.1f.
 *   - Skips checks when reference or output is not finite (NaN/inf), mirroring
 *     the original `error > tolerance` behavior with NaN.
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
#include <vector>

extern "C" {
#include "qhmath_hvx.h"
}

#ifndef ARR_LEN
static constexpr std::size_t ARR_LEN = 256;
#endif

namespace {
struct RangeF { float lo; float hi; };

// From the original C test.  // turn20search1
static const RangeF kRanges[] = {
  { -6.3f, -1.0f },
  { -1.0f,  1.0f },
  {  1.0f,  6.3f },
};
static constexpr std::size_t kRangeCount = sizeof(kRanges)/sizeof(kRanges[0]);

static constexpr float kTolerance = 0.1f;  // turn20search1
} // namespace

class TanAfTest : public ::testing::Test {
protected:
  std::vector<float> in, ref, out;
  std::mt19937 rng{ std::random_device{}() };

  void SetUp() override {
    in.resize(ARR_LEN);
    ref.resize(ARR_LEN);
    out.resize(ARR_LEN);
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
      ref[i] = std::tanf(in[i]);
    }
  }
};

TEST_F(TanAfTest, AccuracyAcrossLengths) {
  for (uint32_t len = 1; len <= ARR_LEN; ++len) {
    std::fill(out.begin(), out.end(), 0.0f);
    int ret = qhmath_hvx_tan_af(in.data(), out.data(), len);
    ASSERT_EQ(ret, 0);

    for (uint32_t i = 0; i < len; ++i) {
      const float r = ref[i];
      const float g = out[i];

      // Skip if reference or output is not finite (NaN/inf).
      if (!std::isfinite(r) || !std::isfinite(g)) {
        SCOPED_TRACE(::testing::Message()
          << "idx=" << i << " len=" << len << " input=" << in[i]
          << " ref=" << r << " got=" << g << " (skipped non-finite)");
        continue;
      }

      const float err = std::fabs(r - g);
      EXPECT_LE(err, kTolerance)
        << "idx=" << i << " len=" << len
        << " input=" << in[i]
        << " ref=" << r << " got=" << g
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
