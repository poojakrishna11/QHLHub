/**
 * GoogleTest Migration Notes for test_log2_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_log2_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid input/output arrays)
 *   - Typical flow (random ranges, special values)
 *   - Boundary checks (special floating‑point values)
 *
 * Original macros/logic and replacements:
 *   - TEST_AF3_INIT_SPEC_VAL   -> Manual initialization of first N elements
 *                                 with special values (0, -0, -inf, inf, NaN).
 *   - TEST_AF3_INIT_INPUT      -> fill_random() helper using ranges0.
 *   - TEST_GEN_REF_AF3(qhmath_log2_f) -> generate_ref() calling scalar qhmath_log2_f.
 *   - TEST_EXEC_PARAM_AF3 / TEST_EXEC_ACC_AF3 -> Direct calls to qhmath_log2_af
 *                                                with EXPECT_EQ / EXPECT_NEAR checks.
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include "qhmath.h"

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range0_t {
    float lo;
    float hi;
};

static const range0_t ranges0[] = {
    {0.0f,   0.707f},
    {0.707f, 10000.0f}
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

static const float spec_value[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};
static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);

/* -------------------------------------------------------------------------- */
/* Test fixture                                                               */
/* -------------------------------------------------------------------------- */

class Log2AFTest : public ::testing::Test {
protected:
    float input_data[ARR_LEN];
    float output_data[ARR_LEN];
    float ref_data[ARR_LEN];

    // Fill the array with random values taken from the defined ranges.
    void fill_random(float *arr, uint32_t len) {
        for (uint32_t i = 0; i < len; ++i) {
            const range0_t &r = ranges0[i % RANGE_CNT0];
            float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
            arr[i] = r.lo + rnd * (r.hi - r.lo);
        }
    }

    // Initialise the first NUM_SPEC_VALUE elements with the special values.
    void init_special_values(float *arr) {
        for (size_t i = 0; i < NUM_SPEC_VALUE && i < ARR_LEN; ++i) {
            arr[i] = spec_value[i];
        }
    }

    // Generate reference output using the scalar version qhmath_log2_f.
    void generate_ref(uint32_t len) {
        for (uint32_t i = 0; i < len; ++i) {
            ref_data[i] = qhmath_log2_f(input_data[i]);
        }
    }

    void SetUp() override {
        // deterministic seed for reproducibility
        srand(0);
        // initialise whole array with random values
        fill_random(input_data, ARR_LEN);
        // overwrite the first few entries with special values
        init_special_values(input_data);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests                                                         */
/* -------------------------------------------------------------------------- */

TEST_F(Log2AFTest, InvalidInputs) {
    // (input, output, length) combos that should return -1
    EXPECT_EQ(qhmath_log2_af(nullptr, output_data, ARR_LEN), -1);
    EXPECT_EQ(qhmath_log2_af(input_data, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhmath_log2_af(input_data, output_data, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (accuracy)                                                */
/* -------------------------------------------------------------------------- */

TEST_F(Log2AFTest, ValidInputAccuracy) {
    // generate reference using scalar implementation
    generate_ref(ARR_LEN);

    // call the vectorised function
    EXPECT_EQ(qhmath_log2_af(input_data, output_data, ARR_LEN), 0);

    // compare each element; tolerance chosen to match typical float accuracy
    const float tolerance = 1e-5f;
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        // NaN comparisons: both should be NaN
        if (std::isnan(ref_data[i])) {
            EXPECT_TRUE(std::isnan(output_data[i]))
			<< "index " << i << ": expected NaN";
        } else if (std::isinf(ref_data[i])) {
            EXPECT_TRUE(std::isinf(output_data[i]) &&
                        (std::signbit(ref_data[i]) == std::signbit(output_data[i])))
						<< "index " << i << ": expected " << ref_data[i];
        } else {
            EXPECT_NEAR(output_data[i], ref_data[i], tolerance)
			<< "index " << i;
        }
    }
}
/* -------------------------------------------------------------------------- */
/* Main entry point                                                            */
/* -------------------------------------------------------------------------- */

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}