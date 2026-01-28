
/**
 *=============================================================================
 * @file
 *   test_modexp_af.cpp
 * @brief
 *   GoogleTest conversion for qhmath_hvx_modexp_af accuracy tests (float).
 *
 * @details
 *   - Input ranges and k values replicate the original C test.
 *   - Reference output computed by replacing IEEE-754 float exponent with (k+127),
 *     preserving sign and mantissa (bit-accurate match to original).
 *   - Vector-length sweep 1..ARR_LEN; bit-exact comparison.
 *   - DSP architecture guard and main() preserved.
 *=============================================================================
 */
#if __HEXAGON_ARCH__ >= 68

#include <gtest/gtest.h>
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

// Original float ranges
static const RangeF kRanges[] = {
  { -1000.0f, -100.0f },
  {  -100.0f,  100.0f },
  {   100.0f, 1000.0f }
};

// Original k values
static const int32_t kVals[] = { -25, 25 };

static constexpr std::size_t kRangeCount = sizeof(kRanges) / sizeof(kRanges[0]);
static constexpr std::size_t kKCount     = sizeof(kVals)   / sizeof(kVals[0]);

// Bit helpers for float
static inline uint32_t to_bits(float v) {
  uint32_t b; std::memcpy(&b, &v, sizeof(b)); return b;
}
static inline float from_bits(uint32_t b) {
  float v; std::memcpy(&v, &b, sizeof(v)); return v;
}

// Reference: set exponent to (k + 127), keep sign & mantissa
static inline float set_exponent_f(float in, int32_t k) {
  const uint32_t u         = to_bits(in);
  const uint32_t sign_mant = u & 0x807FFFFFu; // sign(31) + mantissa(0..22)
  const uint32_t exp_bits  = static_cast<uint32_t>((k + 127) & 0xFF) << 23;
  const uint32_t v         = sign_mant | exp_bits;
  return from_bits(v);
}
} // namespace

class ModExpAfTest : public ::testing::Test {
protected:
  std::vector<float> in, out;
  std::vector<float> ref0, ref1; // per-k references
  std::mt19937 rng{ std::random_device{}() };

  void SetUp() override {
    in.resize(ARR_LEN);
    out.resize(ARR_LEN);
    ref0.resize(ARR_LEN);
    ref1.resize(ARR_LEN);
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
      ref0[i] = set_exponent_f(in[i], kVals[0]);
      ref1[i] = set_exponent_f(in[i], kVals[1]);
    }
  }
};

TEST_F(ModExpAfTest, AccuracyAcrossLengthsAndK) {
  for (std::size_t kidx = 0; kidx < kKCount; ++kidx) {
    const int32_t kval = kVals[kidx];
    const std::vector<float>& ref = (kidx == 0) ? ref0 : ref1;

    for (uint32_t len = 1; len <= ARR_LEN; ++len) {
      std::fill(out.begin(), out.end(), 0.0f);
      int ret = qhmath_hvx_modexp_af(in.data(), out.data(), len, kval);
      ASSERT_EQ(ret, 0) << "qhmath_hvx_modexp_af returned non-zero";

      for (uint32_t i = 0; i < len; ++i) {
        const uint32_t got_bits = to_bits(out[i]);
        const uint32_t ref_bits = to_bits(ref[i]);
        EXPECT_EQ(got_bits, ref_bits)
          << "k=" << kval << " idx=" << i << " len=" << len
          << " in="   << in[i]
          << " ref="  << ref[i]
          << " got="  << out[i];
      }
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
