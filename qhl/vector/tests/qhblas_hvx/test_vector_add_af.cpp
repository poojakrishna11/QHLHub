/**
 * GoogleTest Migration Notes for test_vector_add_af.c:
 * ---------------------------------------------------
 * Original logic tested qhblas_hvx_vector_add_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges)
 *   - Boundary checks (array length edge cases)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_FLOAT               -> fill_random_range() helper
 *   - TEST_INVALID_INPUT_A2          -> Explicit EXPECT_EQ checks for each invalid case
 *   - TEST_INPUT_QFLOAT32_A2_T       -> generate_ref_output() + tolerance‑based EXPECT_NEAR checks
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include "qhblas_hvx.h"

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
    { -1000.0f, -100.0f },
    { -100.0f,   100.0f },
    {  100.0f,  1000.0f }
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
/* Reference generation (mirrors element‑wise addition)                       */
/* -------------------------------------------------------------------------- */
static void generate_ref_output(const float *a, const float *b, float *ref, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        ref[i] = a[i] + b[i];
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixture – holds reusable buffers                                      */
/* -------------------------------------------------------------------------- */
class VectorAddAFTest : public ::testing::Test {
protected:
    float input_arr1[ARR_LEN];
    float input_arr2[ARR_LEN];
    float output[ARR_LEN];
    float ref_output[ARR_LEN];

    void SetUp() override {
        // Initialise both input arrays with random values in the defined ranges
        fill_random_range(input_arr1, ARR_LEN);
        fill_random_range(input_arr2, ARR_LEN);
        // Compute reference output for the whole buffer
        generate_ref_output(input_arr1, input_arr2, ref_output, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors test_data entries with expect_res = -1)       */
/* -------------------------------------------------------------------------- */
TEST_F(VectorAddAFTest, InvalidInputs) {
    // 1) length == 0, valid pointers
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, input_arr2, output, 0), -1);

    // 2) output NULL, valid inputs, non‑zero length
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, input_arr2, nullptr, ARR_LEN), -1);

    // 3) length == 0, output NULL
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, input_arr2, nullptr, 0), -1);

    // 4) input_arr2 NULL, valid input_arr1 and output
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, nullptr, output, ARR_LEN), -1);

    // 5) input_arr2 NULL, length == 0
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, nullptr, output, 0), -1);

    // 6) input_arr2 NULL, output NULL, non‑zero length
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, nullptr, nullptr, ARR_LEN), -1);

    // 7) input_arr2 NULL, output NULL, length == 0
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, nullptr, nullptr, 0), -1);

    // 8) input_arr1 NULL, valid input_arr2 and output
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, input_arr2, output, ARR_LEN), -1);

    // 9) input_arr1 NULL, length == 0
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, input_arr2, output, 0), -1);

    //10) input_arr1 NULL, output NULL, non‑zero length
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, input_arr2, nullptr, ARR_LEN), -1);

    //11) input_arr1 NULL, output NULL, length == 0
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, input_arr2, nullptr, 0), -1);

    //12) both inputs NULL, valid output
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, nullptr, output, ARR_LEN), -1);

    //13) both inputs NULL, length == 0
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, nullptr, output, 0), -1);

    //14) both inputs NULL, output NULL, non‑zero length
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, nullptr, nullptr, ARR_LEN), -1);

    //15) both inputs NULL, output NULL, length == 0
    EXPECT_EQ(qhblas_hvx_vector_add_af(nullptr, nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful test case)                        */
/* -------------------------------------------------------------------------- */
TEST_F(VectorAddAFTest, ValidInput) {
    // Execute the function under test
    EXPECT_EQ(qhblas_hvx_vector_add_af(input_arr1, input_arr2, output, ARR_LEN), 0);

    // Verify each element against the reference with a tolerance.
    // The original macro used a tolerance of 0.1f, we keep the same.
    const float tolerance = 0.1f;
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