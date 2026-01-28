
/**
 *=============================================================================
 * @file
 *   test_pow_ahf.cpp
 * @brief
 *   GoogleTest wrapper for qhmath_hvx_pow_ahf accuracy tests.
 *
 * @details
 *   - Ranges match original .c for x and y; ref uses qhmath_pow_f.           // turn10search3
 *   - Vector-length sweep 1..ARR_LEN; absolute tolerance=13.0f (original).   // turn10search3
 *   - Parity with original .c:
 *       * If reference is not finite (NaN or ±inf), skip the tolerance check,
 *         because original error comparisons never failed for NaN.            // turn10search3
 *   - Optional SNR check via calculate_SNR_hf to mirror the original print.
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
#include "qhdsp_test_common.h"
}

#ifndef ARR_LEN
static constexpr std::size_t ARR_LEN = 256;
#endif

namespace {
struct RangeF { float lo; float hi; };

// From original .c (ranges0 and ranges1)                                       // turn10search3
static const RangeF kRangesX[] = {
  { -5.0f, -1.0f },
  {  0.0f,  1.0f },
  {  1.0f,  5.0f },
  {  0.0f,  5.0f },
  {  0.0f,  2.0f },
  {  2.0f,  5.0f },
};
static const RangeF kRangesY[] = {
  {  3.0f,  3.0f },
  {  0.0f,  1.0f },
  {  1.0f,  5.0f },
  { -5.0f, -0.0f },
  {  2.0f,  5.0f },
  {  0.0f,  2.0f },
};

static constexpr std::size_t kRangeCountX = sizeof(kRangesX) / sizeof(kRangesX[0]);
static constexpr std::size_t kRangeCountY = sizeof(kRangesY) / sizeof(kRangesY[0]);

static constexpr float kTolerance = 13.0f; // original tolerance                 // turn10search3
} // namespace

class PowAhfTest : public ::testing::Test {
protected:
  std::vector<__fp16> x, y, out, ref;
  std::mt19937 rng{ std::random_device{}() };

  void SetUp() override {
    x.resize(ARR_LEN);
    y.resize(ARR_LEN);
    out.resize(ARR_LEN);
    ref.resize(ARR_LEN);
    GenerateInputs();
    GenerateReference();
  }

  void GenerateInputs() {
    std::uniform_int_distribution<std::size_t> pickX(0, kRangeCountX - 1);
    std::uniform_int_distribution<std::size_t> pickY(0, kRangeCountY - 1);
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      const RangeF& rx = kRangesX[pickX(rng)];
      const RangeF& ry = kRangesY[pickY(rng)];
      std::uniform_real_distribution<float> distX(rx.lo, rx.hi);
      std::uniform_real_distribution<float> distY(ry.lo, ry.hi);
      x[i] = static_cast<__fp16>(distX(rng));
      y[i] = static_cast<__fp16>(distY(rng));
    }
  }

  void GenerateReference() {
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      const float xf = static_cast<float>(x[i]);
      const float yf = static_cast<float>(y[i]);
      const float pf = qhmath_pow_f(xf, yf);  // original ref path               // turn10search3
      ref[i] = static_cast<__fp16>(pf);
    }
  }
};

TEST_F(PowAhfTest, AccuracyAcrossLengths) {
  for (uint32_t len = 1; len <= ARR_LEN; ++len) {
    std::fill(out.begin(), out.end(), static_cast<__fp16>(0));
    qhmath_hvx_pow_ahf(x.data(), y.data(), out.data(), len);

    for (uint32_t i = 0; i < len; ++i) {
      const float r = static_cast<float>(ref[i]);
      const float g = static_cast<float>(out[i]);

      // Parity with original: skip when reference is NOT finite (NaN or ±inf).
      if (!std::isfinite(r)) {
        SCOPED_TRACE(::testing::Message()
          << "idx=" << i << " len=" << len
          << " x=" << static_cast<float>(x[i])
          << " y=" << static_cast<float>(y[i])
          << " ref=" << r << " got=" << g << " (skipped)");
        continue;
      }

      const float err = std::fabs(r - g);
      EXPECT_LE(err, kTolerance)
        << "idx=" << i << " len=" << len
        << " x=" << static_cast<float>(x[i])
        << " y=" << static_cast<float>(y[i])
        << " ref=" << r << " got=" << g
        << " err=" << err;
    }
  }

  // Optional SNR (as in original): ensure it's finite and non-negative.         // turn10search3
  const float snr = calculate_SNR_hf(out.data(), ref.data(), ARR_LEN);
  EXPECT_GE(snr, 0.0f) << "SNR check failed: snr=" << snr;
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
#else
int main() { return 0; }
#endif
