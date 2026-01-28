/**
 * GoogleTest Migration Notes for test_vector_scaling_af.c:
 * -------------------------------------------------------
 * Original logic tested qhblas_hvx_vector_scaling_af with:
 *   - Invalid inputs (NULL pointers, zero length)
 *   - Positive case (valid input and output arrays)
 *   - Typical flow (random ranges for input values)
 *   - Boundary checks (none explicit beyond invalid/valid)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_FLOAT          -> fill_random_range() helper
 *   - TEST_INVALID_INPUT_SCALE  -> Explicit EXPECT_EQ checks for each invalid scenario
 *   - TEST_INPUT_SCALE_QFLOAT32_T -> generate_ref_output() using scalar multiplication and
 *                                    element‑wise EXPECT_NEAR with tolerance 0.0001f
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include "qhmath.h"
#include "qhblas_hvx.h"

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range_float_t {
    float lo;
    float hi;
};

static const range_float_t ranges0[] = {
    { -1000.0f, -100.0f },
    { -100.0f,   100.0f },
    {  100.0f,  1000.0f }
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);
static const float scale_factor = 0.3f;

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
/* Reference generation (scalar version of the scaling)                      */
/* -------------------------------------------------------------------------- */
static void generate_ref_output(const float *in, float *ref, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        ref[i] = in[i] * scale_factor;
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixture – holds reusable buffers                                      */
/* -------------------------------------------------------------------------- */
class VectorScalingAFTest : public ::testing::Test {
protected:
    float input_arr[ARR_LEN];
    float output[ARR_LEN];
    float ref_output[ARR_LEN];

    void SetUp() override {
        /* Initialise input with random values in the defined ranges */
        fill_random_range(input_arr, ARR_LEN);
        /* Compute reference output */
        generate_ref_output(input_arr, ref_output, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors test_data entries with expect_res = -1)       */
/* -------------------------------------------------------------------------- */
TEST_F(VectorScalingAFTest, InvalidInputs) {
    /* 1) length == 0, valid pointers */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(input_arr, scale_factor, output, 0), -1);

    /* 2) output NULL, non‑zero length */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(input_arr, scale_factor, nullptr, ARR_LEN), -1);

    /* 3) output NULL, length == 0 */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(input_arr, scale_factor, nullptr, 0), -1);

    /* 4) input NULL, valid output */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(nullptr, scale_factor, output, ARR_LEN), -1);

    /* 5) input NULL, length == 0 */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(nullptr, scale_factor, output, 0), -1);

    /* 6) both input and output NULL, non‑zero length */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(nullptr, scale_factor, nullptr, ARR_LEN), -1);

    /* 7) both input and output NULL, length == 0 */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(nullptr, scale_factor, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful test case)                        */
/* -------------------------------------------------------------------------- */
TEST_F(VectorScalingAFTest, ValidInput) {
    /* Execute the function under test */
    EXPECT_EQ(qhblas_hvx_vector_scaling_af(input_arr, scale_factor, output, ARR_LEN), 0);

    /* Verify each element against the reference with a tolerance */
    const float tolerance = 0.0001f;   // matches TEST_INPUT_SCALE_QFLOAT32_T tolerance
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_NEAR(output[i], ref_output[i], tolerance) << "index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Entry point for standalone execution                                        */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}