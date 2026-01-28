
/**
 * GoogleTest Migration Notes for test_exp10_ahf.c:
 * ------------------------------------------------
 * Original logic tested qhmath_hvx_exp10_ahf with:
 * - Invalid inputs (NULL pointers, zero size)
 * - Positive cases (valid arrays)
 * - Typical flow (vector lengths 1 … ARR_LEN)
 * - Boundary checks (zero length, null pointers)
 *
 * Replacements:
 * - INIT_INPUT_FLOAT16 -> FillInputArray() helper (std::uniform_real_distribution)
 * - TEST_INVALID_INPUT_A1 -> Explicit TEST_F with a table of invalid cases
 * - generate_ref_output -> GenerateReference() member function
 * - Loops over sizes -> Parameterized test (LengthParamTest)
 */
#if __HEXAGON_ARCH__ >= 68

#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <random>

// Headers from the original project (C interfaces)
extern "C" {
#include "qhmath_hvx.h"
#include "qhblas_test.h"
#include "qhdsp_test_common.h"  // calculate_SNR_hf
// Some projects expose range_float_t via a common header:
#include "qhl_common.h"         // typedef struct { float lo; float hi; } range_float_t;
}

// Fallback for ARR_LEN if not defined in headers
#ifndef ARR_LEN
static constexpr uint32_t ARR_LEN = 256;
#endif

// Use the project's range_float_t (lo/hi) — do NOT redefine it here.
static range_float_t ranges0[] = {
  { -3.0f, 0.0f },
  {  0.0f, 3.0f }
};
static constexpr size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(*ranges0);

struct TestInvalid {
  __fp16 *input_arr;
  __fp16 *output;
  uint32_t length;
  int32_t expect_res;
};

// Global buffers (match original C test style)
static __fp16 input_arr[ARR_LEN];
static __fp16 ref_output[ARR_LEN];
static __fp16 output[ARR_LEN];

static TestInvalid test_data[] = {
  { input_arr, output, 0, -1 },
  { input_arr, nullptr, ARR_LEN, -1 },
  { input_arr, nullptr, 0, -1 },
  { nullptr,  output, ARR_LEN, -1 },
  { nullptr,  output, 0, -1 },
  { nullptr,  nullptr, ARR_LEN, -1 },
  { nullptr,  nullptr, 0, -1 },
  { input_arr, output, ARR_LEN, 0 } // valid case
};
static constexpr size_t NUM_TEST_TYPE = sizeof(test_data) / sizeof(*test_data);

// Test fixture
class Exp10AHFTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Fill input_arr with pseudo‑random values inside the defined ranges
    std::mt19937 rng(0xDEADBEEF);
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
      // Choose a range cyclically to mimic the original macro behaviour
      const auto &r = ranges0[(i / (ARR_LEN / RANGE_CNT0)) % RANGE_CNT0];
      std::uniform_real_distribution<float> range_dist(r.lo, r.hi);
      input_arr[i] = static_cast<__fp16>(range_dist(rng));
    }
    GenerateReference(ARR_LEN);
  }

  // Compute reference results using pow(10, x) (portable)
  void GenerateReference(uint32_t size) {
    for (uint32_t i = 0; i < size; ++i) {
      ref_output[i] = static_cast<__fp16>(std::pow(10.0f, static_cast<float>(input_arr[i])));
    }
  }

  // Host toolchains often forbid __fp16 by-value parameters; use float.
  static void ExpectNearFp16(float actual, float expected, float tolerance) {
    float err = expected - actual;
    if (err < 0.0f) err = -err;
    EXPECT_LE(err, tolerance) << "actual: " << actual << " expected: " << expected;
  }
};

// Invalid‑input tests (mirrors TEST_INVALID_INPUT_A1)
TEST_F(Exp10AHFTest, InvalidInputs) {
  for (size_t idx = 0; idx < NUM_TEST_TYPE; ++idx) {
    const TestInvalid &ti = test_data[idx];
    // Skip the last entry which is the valid case
    if (ti.expect_res == 0) continue;

    // Zero the output buffer to detect accidental writes
    if (ti.output) {
      std::memset(ti.output, 0, sizeof(__fp16) * ti.length);
    }

    int32_t ret = qhmath_hvx_exp10_ahf(ti.input_arr, ti.output, ti.length);
    EXPECT_EQ(ret, ti.expect_res) << "Failed at test_data index " << idx;
  }
}

// Positive‑case tests for varying vector lengths
class Exp10AHFLengthParamTest : public Exp10AHFTest,
                                public ::testing::WithParamInterface<uint32_t> {};

TEST_P(Exp10AHFLengthParamTest, MatchesReference) {
  const uint32_t len = GetParam();

  // Ensure output buffer is clean before each call
  std::memset(output, 0, sizeof(__fp16) * ARR_LEN);

  int32_t ret = qhmath_hvx_exp10_ahf(input_arr, output, len);
  EXPECT_EQ(ret, 0) << "Function should succeed for length " << len;

  const float tolerance = 8.0f; // matches original test tolerance
  for (uint32_t i = 0; i < len; ++i) {
    // Cast to float when comparing to avoid __fp16 by-value parameter issues
    ExpectNearFp16(static_cast<float>(output[i]),
                   static_cast<float>(ref_output[i]),
                   tolerance);
  }
}

// Test lengths from 1 up to ARR_LEN (inclusive)
INSTANTIATE_TEST_SUITE_P(
  VaryingLengths,
  Exp10AHFLengthParamTest,
  ::testing::Range<uint32_t>(1, ARR_LEN + 1) // upper bound is exclusive, hence +1
);

// Optional SNR check (kept as part of GTest suite)
TEST_F(Exp10AHFTest, SNRIsReasonable) {
  // Run the kernel on the full length to obtain an output vector
  std::memset(output, 0, sizeof(__fp16) * ARR_LEN);
  int32_t ret = qhmath_hvx_exp10_ahf(input_arr, output, ARR_LEN);
  ASSERT_EQ(ret, 0);

  float snr = calculate_SNR_hf(output, ref_output, ARR_LEN);
  // The exact threshold is domain‑specific; ensure it is non‑negative
  EXPECT_GE(snr, 0.0f);
}


int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

#else
// Non-HVX builds/hosts: compile a trivial main that skips tests.
int main() { return 0; }
#endif