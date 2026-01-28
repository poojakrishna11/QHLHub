/**
 * GoogleTest Migration Notes for test_h_vector_self_max_ah.c:
 * ---------------------------------------------------------
 * Original logic tested qhblas_hvx_h_vector_self_max_ah with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, valid output scalar)
 *   - Typical flow (random ranges for int16 values)
 *   - Boundary checks (INT16_MIN / INT16_MAX ranges)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_INT16          -> fill_random_range() helper
 *   - TEST_INVALID_INPUT_A1    -> explicit EXPECT_EQ checks for each invalid case
 *   - TEST_INPUT_SCALAR_INT16   -> explicit call, EXPECT_EQ for return, and scalar comparison
 *   - generate_ref_output       -> generate_ref_max() helper (scalar max computation)
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <climits>
#include "qhmath.h"
#include "qhblas_hvx.h"

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range_int16_t {
    int16_t lo;
    int16_t hi;
};

static const range_int16_t ranges0[] = {
    { INT16_MIN, static_cast<int16_t>(-1000) },
    { static_cast<int16_t>(-1000), static_cast<int16_t>(1000) },
    { static_cast<int16_t>(1000), INT16_MAX }
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

/* -------------------------------------------------------------------------- */
/* Random fill helper (mirrors INIT_INPUT_INT16)                              */
/* -------------------------------------------------------------------------- */
static void fill_random_range(int16_t *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const range_int16_t &r = ranges0[i % RANGE_CNT0];
        // generate a random value in [lo, hi]
        int32_t span = static_cast<int32_t>(r.hi) - static_cast<int32_t>(r.lo);
        int16_t rnd = static_cast<int16_t>(rand() % (span + 1));
        arr[i] = static_cast<int16_t>(r.lo + rnd);
    }
}

/* -------------------------------------------------------------------------- */
/* Reference generation (mirrors generate_ref_output)                         */
/* -------------------------------------------------------------------------- */
static int16_t generate_ref_max(const int16_t *in, uint32_t size) {
    int16_t max_val = in[0];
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
class HVectorSelfMaxAHTest : public ::testing::Test {
protected:
    int16_t input_arr[ARR_LEN];
    int16_t output;   // scalar output

    void SetUp() override {
        fill_random_range(input_arr, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors test_data entries with expect_res = -1)       */
/* -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMaxAHTest, InvalidInputs) {
    // 1) length == 0 (valid pointers)
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(input_arr, &output, 0), -1);

    // 2) output pointer NULL
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(input_arr, nullptr, ARR_LEN), -1);

    // 3) both output NULL and length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(input_arr, nullptr, 0), -1);

    // 4) input pointer NULL, valid output
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(nullptr, &output, ARR_LEN), -1);

    // 5) input NULL, length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(nullptr, &output, 0), -1);

    // 6) both pointers NULL, length > 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(nullptr, nullptr, ARR_LEN), -1);

    // 7) both pointers NULL, length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful test case)                        */
/* -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMaxAHTest, ValidInput) {
    // Execute the function under test
    EXPECT_EQ(qhblas_hvx_h_vector_self_max_ah(input_arr, &output, ARR_LEN), 0);

    // Compute reference max and compare
    int16_t ref = generate_ref_max(input_arr, ARR_LEN);
    EXPECT_EQ(output, ref) << "Computed max does not match reference";
}

/* -------------------------------------------------------------------------- */
/* Entry point for standalone execution                                        */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}