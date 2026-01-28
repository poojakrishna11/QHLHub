
/**
 * GoogleTest Migration Notes for test_clipping_af.c:
 * - Original logic tested qhmath_hvx_clipping_af with invalid inputs, typical ranges,
 *   and correctness against a scalar reference.
 * - We generate inputs from several intervals and verify outputs.
 */
#if defined(__HEXAGON_ARCH__) && (__HEXAGON_ARCH__ >= 68)

#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <random>
#include <algorithm>

#include "qhmath_hvx.h"
#include "qhblas_test.h"  // Provides ARR_LEN and range_float_t (fields: lo, hi)

// Invalid-case descriptor
struct TestInvalid {
  const float *input_arr;
  float *output;
  uint32_t length;
  int32_t expect_res;
};

// Ranges used to fill the input array (match legacy intent)
static const range_float_t ranges0[] = {
  { -100.0f, -10.0f },
  { -10.0f,  -0.001f },
  { -0.001f,  0.001f },
  {  0.001f,  10.0f  },
  { 10.0f,    100.0f }
};
static constexpr size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(*ranges0);

class ClippingAFTest : public ::testing::Test {
protected:
  // Buffers – size matches ARR_LEN
  float input_arr[ARR_LEN];
  float output[ARR_LEN];
  float ref_output[ARR_LEN];

  // Random generator
  std::mt19937 rng{std::random_device{}()};

  // Fill input_arr with random values across defined ranges
  void generateInput() {
    std::uniform_int_distribution<size_t> range_dist(0, RANGE_CNT0 - 1);
    for (size_t i = 0; i < ARR_LEN; ++i) {
      const auto &r = ranges0[range_dist(rng)];
      // range_float_t uses fields 'lo' and 'hi'
      std::uniform_real_distribution<float> dist(r.lo, r.hi);
      input_arr[i] = dist(rng);
    }
  }

  // Compute scalar reference: clip to [clip_lo, clip_hi] (example bounds)
  void generateReference(float clip_lo, float clip_hi) {
    for (size_t i = 0; i < ARR_LEN; ++i) {
      float x = input_arr[i];
      ref_output[i] = std::min(std::max(x, clip_lo), clip_hi);
    }
  }

  // Helper to run the function under test (adjust signature as needed)
  int runClippingAF(const float *in, float *out, uint32_t len,
                    float clip_lo, float clip_hi) {
    // If qhmath_hvx_clipping_af expects non-const input (float*), cast away const
    return qhmath_hvx_clipping_af(const_cast<float *>(in), out, len, clip_lo, clip_hi);
  }

  // Invalid test cases (example set; adapt to your API’s expected error returns)
  const TestInvalid invalid_cases[5] = {
    { input_arr, output, 0,        -1 },
    { input_arr, nullptr, ARR_LEN, -1 },
    { nullptr,   output,  ARR_LEN, -1 },
    { nullptr,   nullptr, ARR_LEN, -1 },
    { nullptr,   nullptr, 0,       -1 }
  };
};

// Invalid input tests
TEST_F(ClippingAFTest, InvalidInputs) {
  // Choose clipping bounds; match what the original test expects
  const float clip_lo = -50.0f;
  const float clip_hi =  50.0f;

  for (const auto &tc : invalid_cases) {
    int ret = runClippingAF(tc.input_arr, tc.output, tc.length, clip_lo, clip_hi);
    EXPECT_EQ(ret, tc.expect_res) << "Failed for case with "
                                  << "input="  << static_cast<const void*>(tc.input_arr)
                                  << ", output=" << static_cast<void*>(tc.output)
                                  << ", length=" << tc.length;
  }
}

// Positive case – clipping produces expected results
TEST_F(ClippingAFTest, ValidClippingAgainstReference) {
  // Define clipping bounds to test (match legacy)
  const float clip_lo = -50.0f;
  const float clip_hi =  50.0f;

  // Prepare data and reference
  generateInput();
  generateReference(clip_lo, clip_hi);

  // Run HVX implementation
  int ret = runClippingAF(input_arr, output, ARR_LEN, clip_lo, clip_hi);
  EXPECT_EQ(ret, 0) << "Function should succeed for valid inputs";

  // Verify element-wise against scalar reference
  for (size_t i = 0; i < ARR_LEN; ++i) {
    EXPECT_FLOAT_EQ(output[i], ref_output[i])
        << "Mismatch at index " << i
        << " (input=" << input_arr[i]
        << ", lo=" << clip_lo << ", hi=" << clip_hi << ")";
  }
}

// Explicit main so CDSP harness can invoke this test binary
int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

#else
int main() { return 0; }
#endif
