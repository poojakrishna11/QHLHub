/**
 * GoogleTest Migration Notes for test_f_vector_self_max_af.c:
 * ---------------------------------------------------------
 * Original logic tested qhblas_hvx_f_vector_self_max_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, expected max)
 *   - Typical flow (random ranges for input values)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_FLOAT          -> fill_random_range() helper
 *   - TEST_INVALID_INPUT_A1    -> Explicit EXPECT_EQ checks for each invalid scenario
 *   - TEST_INPUT_SCALAR_QFLOAT32-> generate_ref_output() helper and element‑wise EXPECT_FLOAT_EQ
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
    float max_val = in[0];
    for (uint32_t i = 1; i < size; ++i) {
        if (in[i] > max_val) {
            max_val = in[i];
        }
    }
    return max_val;
}

/* -------------------------------------------------------------------------- */
/* Test fixture – holds reusable buffers                                      */
/* -------------------------------------------------------------------------- */
class VectorSelfMaxAFTest : public ::testing::Test {
protected:
    float input_arr[ARR_LEN];
    float output;   // scalar output from the HVX routine

    void SetUp() override {
        // Initialise the whole array with random values in the defined ranges
        fill_random_range(input_arr, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors test_data entries with expect_res = -1)       */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSelfMaxAFTest, InvalidInputs) {
    // 1) length == 0 (valid pointers)
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(input_arr, &output, 0), -1);

    // 2) output pointer NULL
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(input_arr, nullptr, ARR_LEN), -1);

    // 3) both pointers valid but length == 0 (already covered above)
    //    (re‑checking for clarity)
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(input_arr, &output, 0), -1);

    // 4) input pointer NULL, output valid
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(nullptr, &output, ARR_LEN), -1);

    // 5) input pointer NULL, length == 0
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(nullptr, &output, 0), -1);

    // 6) both pointers NULL, length > 0
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(nullptr, nullptr, ARR_LEN), -1);

    // 7) both pointers NULL, length == 0
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful test case)                        */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSelfMaxAFTest, ValidInput) {
    // Execute the function under test
    EXPECT_EQ(qhblas_hvx_f_vector_self_max_af(input_arr, &output, ARR_LEN), 0);

    // Compute reference max using scalar logic
    float ref = generate_ref_output(input_arr, ARR_LEN);

    // Verify the scalar output matches the reference within a small tolerance
    const float tolerance = 1e-6f;
    EXPECT_NEAR(output, ref, tolerance) << "Expected max: " << ref << ", got: " << output;
}

/* -------------------------------------------------------------------------- */
/* Entry point for standalone execution                                        */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}