/**
 * GoogleTest Migration Notes for test_acos_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_acos_af (vectorized acos) with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges, equivalence)
 *   - Boundary checks (special values: 0, -0, +/-INF, NaN)
 *
 * Original macros/logic and replacements:
 *   - TEST_AF3_INIT_SPEC_VAL   -> Fill first N elements with special values
 *   - TEST_AF3_INIT_INPUT      -> Fill the rest of the input array with random values
 *   - TEST_GEN_REF_AF3         -> Generate reference output using qhmath_acos_f
 *   - TEST_EXEC_PARAM_AF3      -> Execute function and check return code for each test case
 *   - TEST_EXEC_ACC_AF3        -> Compare output array against reference with tolerance
 *
 * The migration uses explicit helper functions and GoogleTest TEST cases.
 */

/**
 * GoogleTest migration of test_acos_af.c
 */

#include "qhmath.h"
#include "gtest/gtest.h"

#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <algorithm>

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

// ----- Ranges and special values (from original C) -----
typedef struct {
  float lo;
  float hi;
} range0_t;

static const range0_t ranges0[] = {
  { -2.0f, 2.0f }
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

static const float spec_value[] = {
  0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};

static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);

// ----- Global buffers (match library types) -----
static float_a8_t input_data[ARR_LEN];
static float_a8_t output_data[ARR_LEN];
static float_a8_t ref_data[ARR_LEN];

// ----- Test matrix (invalid + valid cases) -----
typedef struct {
  float_a8_t* input_arr;    // input pointer
  float_a8_t* output_arr;   // output pointer
  uint32_t    length;       // number of elements
  int32_t     expect_res;   // expected return code
} test_t;

static const test_t test_data[] = {
  { input_data, output_data, 0,        -1 },
  { input_data, nullptr,     ARR_LEN,  -1 },
  { input_data, nullptr,     0,        -1 },
  { nullptr,    output_data, ARR_LEN,  -1 },
  { nullptr,    output_data, 0,        -1 },
  { nullptr,    nullptr,     ARR_LEN,  -1 },
  { nullptr,    nullptr,     0,        -1 },
  { input_data, output_data, ARR_LEN,   0 },
};

// ----- Helpers -----
static void fill_special_values(float_a8_t* arr) {
  for (size_t i = 0; i < NUM_SPEC_VALUE && i < ARR_LEN; ++i) {
    arr[i] = spec_value[i];
  }
}

static void fill_random(float_a8_t* arr, size_t offset = 0) {
  for (size_t i = offset; i < ARR_LEN; ++i) {
    const range0_t& r = ranges0[i % RANGE_CNT0];
    float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    arr[i] = r.lo + rnd * (r.hi - r.lo);
  }
}

static void generate_reference() {
  for (size_t i = 0; i < ARR_LEN; ++i) {
    // If float_a8_t is not 'float', adjust the cast or overload accordingly.
    ref_data[i] = qhmath_acos_f(static_cast<float>(input_data[i]));
  }
}

static bool float_equal(float a, float b, float tol = 1e-5f) {
  if (std::isnan(a) && std::isnan(b)) return true;
  if (std::isinf(a) && std::isinf(b) && (std::signbit(a) == std::signbit(b))) return true;
  return std::fabs(a - b) <= tol;
}

// ----- Tests -----
TEST(AcosAF, InvalidInputs) {
  // Prepare input (some calls pass non-null input with len=0)
  fill_special_values(input_data);
  fill_random(input_data, NUM_SPEC_VALUE);

  for (const auto& tc : test_data) {
    if (tc.expect_res != -1) continue; // only invalid cases here
    float_a8_t* in_ptr  = tc.input_arr;   // non-const, matches signature
    float_a8_t* out_ptr = tc.output_arr;  // matches signature
    uint32_t len = tc.length;

    int32_t ret = qhmath_acos_af(in_ptr, out_ptr, len);
    EXPECT_EQ(ret, -1) << "Invalid input should fail: len=" << len
                       << " in=" << (void*)in_ptr << " out=" << (void*)out_ptr;
  }
}

TEST(AcosAF, ValidInputAndAccuracy) {
  srand(0); // reproducible
  fill_special_values(input_data);
  fill_random(input_data, NUM_SPEC_VALUE);

  generate_reference();

  int32_t ret = qhmath_acos_af(input_data, output_data, ARR_LEN);
  EXPECT_EQ(ret, 0) << "Valid input should return 0";

  for (size_t i = 0; i < ARR_LEN; ++i) {
    EXPECT_TRUE(float_equal(static_cast<float>(output_data[i]),
                            static_cast<float>(ref_data[i])))
        << "Mismatch at " << i << ": got " << static_cast<float>(output_data[i])
        << ", expected " << static_cast<float>(ref_data[i]);
  }
}

// ----- Main (standalone) -----
int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  srand(0);
  return RUN_ALL_TESTS();
}

