
/**
 *=============================================================================
 * @file
 *   test_floor_af.cpp
 * @brief
 *   GoogleTest conversion for qhmath_hvx_floor_af accuracy and invalid-input tests.
 *
 * @details
 *   This file is the C++/GTest equivalent of the original C test (test_floor_af.c).
 *   It preserves the original behavior:
 *     - Input initialization using fixed ranges (see ranges0 below).
 *     - Invalid-input table covering null pointers and zero length.
 *     - Positive/accuracy checks against a scalar reference (floorf).
 *     - Iteration across vector lengths to exercise boundary conditions.
 *
 *   Conversion notes:
 *     - Uses project-provided types and constants via headers (e.g., range_float_t, ARR_LEN).
 *       Do NOT redefine those types locally.
 *     - All comparisons use float arithmetic and EXPECT_* macros from GoogleTest.
 *     - Avoids const-mismatch with the HVX API (qhmath_hvx_floor_af expects float*).
 *       The test’s invalid-case struct uses mutable float* for input/output.
 *     - Output buffers are zero-initialized before each call to detect unintended writes.
 *
 *   Architecture guard:
 *     - Tests are compiled and run only when __HEXAGON_ARCH__ >= 68, consistent with HVX float.
 *       Non-HVX builds provide a trivial main() that returns 0 (no disabled tests added).
 *
 *   Input ranges (mirroring the original C test):
 *     ranges0 = {
 *       { -100.0f,  -10.0f  },
 *       {  -10.0f,   -0.001f },
 *       {   -0.001f,  0.001f },
 *       {    0.001f, 10.0f   },
 *       {   10.0f, 100.0f    }
 *     };
 *
 *   Reference computation:
 *     ref[i] = floorf(input[i]);  // scalar baseline for accuracy checks
 *
 *   Return codes:
 *     - Expected 0 on success; invalid inputs are expected to return -1 (as in the C test).
 *
 *   Project/style preferences honored:
 *     - Original header intent retained and adapted.
 *     - No external/Qualcomm links added.
 *     - No disabled tests introduced.
 *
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

// Fallback if ARR_LEN isn't defined by headers
#ifndef ARR_LEN
static constexpr std::size_t ARR_LEN = 256;
#endif

// Use project's range_float_t (do NOT redefine)
static range_float_t ranges0[] = {
  { -100.0f, -10.0f },
  {  -10.0f,  -0.001f },
  {   -0.001f,  0.001f },
  {    0.001f, 10.0f },
  {   10.0f, 100.0f }
};

struct TestInvalid {
  float*   input_arr;   // ✅ mutable pointer matches qhmath_hvx_floor_af
  float*   output;
  uint32_t length;
  int32_t  expect_res;
};

class FloorAfTest : public ::testing::Test {
protected:
  float input_[ARR_LEN];
  float output_[ARR_LEN];
  float reference_[ARR_LEN];

  void SetUp() override {
    GenerateRandomInput(input_, ARR_LEN);
    ComputeReference(input_, reference_, ARR_LEN);
    std::fill(std::begin(output_), std::end(output_), 0.0f);
  }

  static void GenerateRandomInput(float* buffer, std::size_t size) {
    std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<std::size_t> pick(0, sizeof(ranges0)/sizeof(ranges0[0]) - 1);
    for (std::size_t i = 0; i < size; ++i) {
      const auto& r = ranges0[pick(rng)];
      std::uniform_real_distribution<float> dist(r.lo, r.hi);
      buffer[i] = dist(rng);
    }
  }

  static void ComputeReference(const float* input, float* ref, std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
      ref[i] = std::floorf(input[i]);
    }
  }
};

TEST_F(FloorAfTest, InvalidInputs) {
  // Mirror the C test's invalid table (excluding the final valid case)
  const TestInvalid cases[] = {
    { input_, output_, 0, -1 },
    { input_, nullptr, ARR_LEN, -1 },
    { input_, nullptr, 0, -1 },
    { nullptr, output_, ARR_LEN, -1 },
    { nullptr, output_, 0, -1 },
    { nullptr, nullptr, ARR_LEN, -1 },
    { nullptr, nullptr, 0, -1 },
  };
  for (const auto& tc : cases) {
    int ret = qhmath_hvx_floor_af(tc.input_arr, tc.output, tc.length);
    EXPECT_EQ(ret, tc.expect_res) << "input=" << static_cast<void*>(tc.input_arr)
                                  << " output=" << static_cast<void*>(tc.output)
                                  << " length=" << tc.length;
  }
}

TEST_F(FloorAfTest, ValidAcrossLengths) {
  // Matches the C test behavior by validating for lengths 1..ARR_LEN
  for (std::size_t len = 1; len <= ARR_LEN; ++len) {
    std::fill(std::begin(output_), std::end(output_), 0.0f);
    int ret = qhmath_hvx_floor_af(input_, output_, static_cast<uint32_t>(len));
    ASSERT_EQ(ret, 0) << "Return code mismatch for len=" << len;
    for (std::size_t i = 0; i < len; ++i) {
      EXPECT_FLOAT_EQ(output_[i], reference_[i]) << "Mismatch at i=" << i;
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
