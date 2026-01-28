/**
 * GoogleTest Migration Notes for test_h_vector_self_min_ah.c:
 * ---------------------------------------------------------
 * Original logic tested qhblas_hvx_h_vector_self_min_ah with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges)
 *   - Boundary checks (int16 min/max ranges)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_INT16          -> fill_random_range_int16() helper
 *   - TEST_INVALID_INPUT_A1    -> Explicit EXPECT_EQ checks for each invalid case
 *   - TEST_INPUT_SCALAR_INT16   -> Explicit call, EXPECT_EQ for return value,
 *                                  then element‑wise EXPECT_EQ against reference
 *   - generate_ref_output       -> generate_ref_output() helper (scalar min)
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <limits>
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
    { std::numeric_limits<int16_t>::min(), static_cast<int16_t>(-1000) },
    { static_cast<int16_t>(-1000), static_cast<int16_t>(1000) },
    { static_cast<int16_t>(1000), std::numeric_limits<int16_t>::max() }
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

/* -------------------------------------------------------------------------- */
/* Random fill helper (mirrors INIT_INPUT_INT16)                             */
/* -------------------------------------------------------------------------- */
static void fill_random_range_int16(int16_t *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const range_int16_t &r = ranges0[i % RANGE_CNT0];
        // generate a random value within [lo, hi]
        int32_t span = static_cast<int32_t>(r.hi) - static_cast<int32_t>(r.lo);
        int32_t rnd = static_cast<int32_t>(rand()) % (span + 1);
        arr[i] = static_cast<int16_t>(r.lo + rnd);
    }
}

/* -------------------------------------------------------------------------- */
/* Reference generation (mirrors generate_ref_output)                         */
/* -------------------------------------------------------------------------- */
static int16_t generate_ref_output(const int16_t *in, uint32_t size) {
    int16_t min_val = in[0];
    for (uint32_t i = 1; i < size; ++i) {
        if (in[i] < min_val) {
            min_val = in[i];
        }
    }
    return min_val;
}

/* -------------------------------------------------------------------------- */
/* Test fixture – holds reusable buffers                                      */
/* -------------------------------------------------------------------------- */
class HVectorSelfMinAHTest : public ::testing::Test {
protected:
    int16_t input_arr[ARR_LEN];
    int16_t output;          // scalar output
    int16_t ref_output;      // reference scalar result

    void SetUp() override {
        // Initialise the whole array with random values in the defined ranges
        fill_random_range_int16(input_arr, ARR_LEN);
        // Compute reference result for the whole buffer
        ref_output = generate_ref_output(input_arr, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors test_data entries with expect_res = -1)       */
/* -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMinAHTest, InvalidInputs) {
    // 1) valid input, valid output pointer, length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(input_arr, &output, 0), -1);

    // 2) valid input, NULL output pointer, non‑zero length
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(input_arr, nullptr, ARR_LEN), -1);

    // 3) valid input, NULL output pointer, length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(input_arr, nullptr, 0), -1);

    // 4) NULL input pointer, valid output pointer, non‑zero length
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(nullptr, &output, ARR_LEN), -1);

    // 5) NULL input pointer, valid output pointer, length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(nullptr, &output, 0), -1);

    // 6) NULL input pointer, NULL output pointer, non‑zero length
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(nullptr, nullptr, ARR_LEN), -1);

    // 7) NULL input pointer, NULL output pointer, length == 0
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful test case)                        */
/* -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMinAHTest, ValidInput) {
    // Execute the function under test
    EXPECT_EQ(qhblas_hvx_h_vector_self_min_ah(input_arr, &output, ARR_LEN), 0);

    // Verify the scalar output against the reference value
    EXPECT_EQ(output, ref_output);
}

/* -------------------------------------------------------------------------- */
/* Entry point for standalone execution                                        */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}