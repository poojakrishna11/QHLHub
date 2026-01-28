/**
 * GoogleTest Migration Notes for test_f_vector_norm_af.c:
 * -------------------------------------------------------
 * Original logic tested qhblas_hvx_f_vector_norm_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, full length)
 *   - Typical flow (random values drawn from several ranges)
 *   - Boundary checks (length == 0, null pointers)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_FLOAT                -> fill_random_range() helper
 *   - TEST_INVALID_INPUT_A1          -> explicit EXPECT_EQ checks for each invalid case
 *   - TEST_INPUT_SCALAR_QFLOAT32     -> explicit call + EXPECT_NEAR against scalar reference
 *   - generate_ref_output (inline)   -> generate_ref_output() helper using qhmath_sqrt_f
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include "qhblas_hvx.h"
#include "qhmath.h"

#ifndef ARR_LEN
#define ARR_LEN 1024          // fallback if not defined elsewhere
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range_float_t {
    float lo;
    float hi;
};

static const range_float_t ranges0[] = {
    { -1.0f,   -0.001f },
    { -0.001f, -0.0f   },
    {  0.0f,    0.001f },
    {  0.001f,  1.0f   }
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

/* -------------------------------------------------------------------------- */
/* Random fill helper (mirrors INIT_INPUT_FLOAT)                             */
/* -------------------------------------------------------------------------- */
static void fill_random_range(float *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const range_float_t &r = ranges0[i % RANGE_CNT0];
        float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

/* -------------------------------------------------------------------------- */
/* Reference generation (mirrors generate_ref_output)                         */
/* -------------------------------------------------------------------------- */
static float generate_ref_output(const float *in, uint32_t size) {
    float sum_sq = 0.0f;
    for (uint32_t i = 0; i < size; ++i) {
        sum_sq += in[i] * in[i];
    }
    return qhmath_sqrt_f(sum_sq);
}

/* -------------------------------------------------------------------------- */
/* Test fixture – holds reusable buffers                                      */
/* -------------------------------------------------------------------------- */
class VectorNormAFTest : public ::testing::Test {
protected:
    float input_arr[ARR_LEN];
    float output;          // scalar result from the HVX function
    float ref_output;      // scalar reference result

    void SetUp() override {
        // Fill the input array with random values from the defined ranges
        fill_random_range(input_arr, ARR_LEN);
        // Compute reference output for the full length
        ref_output = generate_ref_output(input_arr, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors test_data entries with expect_res = -1)       */
/* -------------------------------------------------------------------------- */
TEST_F(VectorNormAFTest, InvalidInputs) {
    // 1) length == 0, valid pointers
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(input_arr, &output, 0), -1);

    // 2) output pointer NULL, length > 0
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(input_arr, nullptr, ARR_LEN), -1);

    // 3) output pointer NULL, length == 0
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(input_arr, nullptr, 0), -1);

    // 4) input pointer NULL, length > 0
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(nullptr, &output, ARR_LEN), -1);

    // 5) input pointer NULL, length == 0
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(nullptr, &output, 0), -1);

    // 6) both pointers NULL, length > 0
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(nullptr, nullptr, ARR_LEN), -1);

    // 7) both pointers NULL, length == 0
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful test case)                        */
/* -------------------------------------------------------------------------- */
TEST_F(VectorNormAFTest, ValidInput) {
    // Execute the function under test with a full‑length valid input
    EXPECT_EQ(qhblas_hvx_f_vector_norm_af(input_arr, &output, ARR_LEN), 0);

    // Compare the scalar result against the reference with the original tolerance
    const float tolerance = 0.001f;
    EXPECT_NEAR(output, ref_output, tolerance)
        << "Mismatch between HVX result and reference";
}

/* -------------------------------------------------------------------------- */
/* Stand‑alone entry point (optional – required only if not using external   */
/* test runner)                                                               */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}