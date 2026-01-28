
/**
 * GoogleTest Migration Notes for test_exp10_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_hvx_exp10_af with:
 * - Invalid inputs (NULL pointers, zero size)
 * - Positive cases (valid arrays)
 * - Typical flow (varying vector lengths)
 * - Boundary checks (length = 0, length = ARR_LEN)
 *
 * Replacements:
 * - INIT_INPUT_FLOAT -> FillInputRandom() helper in SetUp()
 * - TEST_INVALID_INPUT_A1 -> explicit loop in TEST_F(InvalidInputs)
 * - generate_ref_output -> ComputeReference() helper
 * - memset + manual loops -> std::fill and EXPECT_NEAR checks
 * - Parameter loops over sizes -> simple for-loop inside a test case
 */
 
#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <random>
#include <algorithm>

// Include the library under test
extern "C" {
#include "qhmath_hvx.h"
#include "qhblas_test.h" // only needed for possible type definitions; not used directly
}

// If ARR_LEN isn't provided by headers, define a fallback
#ifndef ARR_LEN
constexpr std::size_t ARR_LEN = 256;
#endif

constexpr float TOLERANCE = 1.0f; // same tolerance as the legacy test

// Helper structures mirroring the legacy test data.
struct TestInvalid {
  float *input_arr;
  float *output;
  uint32_t length;
  int32_t expect_res;
};

// Test fixture – prepares input data and provides utility helpers.
class Exp10AfTest : public ::testing::Test {
protected:
  // Buffers used by all tests
  float input_arr[ARR_LEN];
  float output[ARR_LEN];
  float ref_output[ARR_LEN];

  // Ranges used to generate random inputs (same as legacy ranges0[])
  struct Range { float lo; float hi; };

  // Keep in‑class constexpr initializers (required in C++11/14)
  static constexpr Range ranges0[] = {
    { -5.0f, 0.0f },
    {  0.0f, 5.0f }
  };
  static constexpr std::size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

  // Random generator
  std::mt19937 rng{ std::random_device{}() };

  // Fill input_arr with random values drawn uniformly from the defined ranges
  void FillInputRandom() {
    std::uniform_int_distribution<std::size_t> range_selector(0, RANGE_CNT0 - 1);
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
      const Range &r = ranges0[range_selector(rng)];
      std::uniform_real_distribution<float> dist(r.lo, r.hi);
      input_arr[i] = dist(rng);
    }
  }

  // Compute reference output using std::pow(10, x) (equivalent to exp10f)
  void ComputeReference(std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
      ref_output[i] = std::pow(10.0f, input_arr[i]);
    }
  }

  // Helper to compare two floating‑point values within the legacy tolerance
  static void ExpectNear(float actual, float expected) {
    float diff = std::fabs(actual - expected);
    EXPECT_LE(diff, TOLERANCE) << "Actual: " << actual << ", Expected: " << expected;
  }

  // SetUp runs before each TEST_F; we initialise the input buffer here.
  void SetUp() override {
    FillInputRandom();
  }
};

// -------------------------------------------------------------------------
// Out-of-class definitions (NO initializers) for constexpr static members.
// These provide storage when ODR-used so Hexagon/CDSP loader can relocate.
// -------------------------------------------------------------------------
constexpr Exp10AfTest::Range Exp10AfTest::ranges0[];      // no initializer
constexpr std::size_t        Exp10AfTest::RANGE_CNT0;     // no initializer

// Invalid‑input test – mirrors TEST_INVALID_INPUT_A1 macro.
TEST_F(Exp10AfTest, InvalidInputs) {
  // Replicate the legacy test_data array
  TestInvalid test_data[] = {
    { input_arr, output, 0, -1 },
    { input_arr, nullptr, ARR_LEN, -1 },
    { input_arr, nullptr, 0, -1 },
    { nullptr,  output, ARR_LEN, -1 },
    { nullptr,  output, 0, -1 },
    { nullptr,  nullptr, ARR_LEN,-1 },
    { nullptr,  nullptr, 0, -1 },
    { input_arr, output, ARR_LEN, 0 } // valid case – expected success
  };

  for (const auto &tc : test_data) {
    int32_t ret = qhmath_hvx_exp10_af(tc.input_arr, tc.output, tc.length);
    EXPECT_EQ(ret, tc.expect_res) << "Failed for length=" << tc.length
                                  << " input=" << static_cast<const void*>(tc.input_arr)
                                  << " output=" << static_cast<const void*>(tc.output);
  }
}

// Accuracy / typical‑flow test – checks results for lengths 1 … ARR_LEN.
TEST_F(Exp10AfTest, Accuracy) {
  // For each possible vector length, compute reference and compare
  for (std::size_t len = 1; len <= ARR_LEN; ++len) {
    // Clear output buffer (mirrors memset in legacy code)
    std::fill(std::begin(output), std::end(output), 0.0f);

    // Call the function under test
    int32_t ret = qhmath_hvx_exp10_af(input_arr, output, static_cast<uint32_t>(len));
    ASSERT_EQ(ret, 0) << "Function returned error for length " << len;

    // Compute reference values for the current length
    ComputeReference(len);

    // Verify each element is within tolerance
    for (std::size_t i = 0; i < len; ++i) {
      ExpectNear(output[i], ref_output[i]);
    }
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

#else
// Non-HVX builds/hosts: compile a trivial main that skips tests.
int main() { return 0; }
#endif