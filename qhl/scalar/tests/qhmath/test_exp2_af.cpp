/**
 * GoogleTest Migration Notes for test_exp2_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_exp2_af (vectorized) with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges, special values)
 *   - Boundary checks (special floating‑point values)
 *
 * Original macros/logic and replacements:
 *   - TEST_AF3_INIT_SPEC_VAL   -> Manual copy of spec_value into the first N elements
 *   - TEST_AF3_INIT_INPUT      -> fill_random() helper using ranges0
 *   - TEST_GEN_REF_AF3(qhmath_exp2_f) -> generate_ref() calling scalar qhmath_exp2_f
 *   - TEST_EXEC_PARAM_AF3 / TEST_EXEC_ACC_AF3 -> Direct calls to qhmath_exp2_af with EXPECT checks
 */

#include "qhmath.h"
#include "gtest/gtest.h"
#include <cstdlib>
#include <cstdint>
#include <cmath>

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

typedef struct {
    float lo;
    float hi;
} range0_t;

static const range0_t ranges0[] = {
    { -200.0f, -38.5f },
    { -38.5f,   0.0f },
    {  0.0f,  38.5f },
    { 38.5f, 200.0f }
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

static const float spec_value[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};

static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);

/* -------------------------------------------------------------------------- */
/* Random fill helper (mirrors TEST_AF3_INIT_INPUT)                           */
/* -------------------------------------------------------------------------- */
static void fill_random(float *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const range0_t &r = ranges0[i % RANGE_CNT0];
        float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

/* -------------------------------------------------------------------------- */
/* Reference generation (mirrors TEST_GEN_REF_AF3)                            */
/* -------------------------------------------------------------------------- */
static void generate_ref(const float *in, float *ref, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        ref[i] = qhmath_exp2_f(in[i]);   // scalar reference
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixture (optional, but keeps code tidy)                               */
/* -------------------------------------------------------------------------- */
class Exp2AFTest : public ::testing::Test {
protected:
    float input[ARR_LEN];
    float output[ARR_LEN];
    float reference[ARR_LEN];

    void SetUp() override {
        // 1) Initialise first NUM_SPEC_VALUE elements with special values
        for (size_t i = 0; i < NUM_SPEC_VALUE && i < ARR_LEN; ++i) {
            input[i] = spec_value[i];
        }
        // 2) Fill the remainder with random values from the defined ranges
        if (NUM_SPEC_VALUE < ARR_LEN) {
            fill_random(input + NUM_SPEC_VALUE, ARR_LEN - static_cast<uint32_t>(NUM_SPEC_VALUE));
        }
        // 3) Generate reference output using the scalar version
        generate_ref(input, reference, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors entries with expect_res == -1)                */
/* -------------------------------------------------------------------------- */
TEST_F(Exp2AFTest, InvalidInputs) {
    // length == 0
    EXPECT_EQ(qhmath_exp2_af(input, output, 0), -1);

    // output == nullptr
    EXPECT_EQ(qhmath_exp2_af(input, nullptr, ARR_LEN), -1);

    // input == nullptr, valid length
    EXPECT_EQ(qhmath_exp2_af(nullptr, output, ARR_LEN), -1);

    // both pointers nullptr, length zero
    EXPECT_EQ(qhmath_exp2_af(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (mirrors the successful case)                             */
/* -------------------------------------------------------------------------- */
TEST_F(Exp2AFTest, ValidInput) {
    // Execute the vectorized function
    EXPECT_EQ(qhmath_exp2_af(input, output, ARR_LEN), 0);

    // Verify each element against the reference within a reasonable tolerance
    const float tolerance = 1e-5f;   // adjust if the implementation has larger error
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        // NaN comparisons need special handling – both should be NaN
        if (std::isnan(reference[i])) {
            EXPECT_TRUE(std::isnan(output[i]))
			<< "index " << i << ": expected NaN";
        } else if (std::isinf(reference[i])) {
            EXPECT_TRUE(std::isinf(output[i]) &&
                        (std::signbit(reference[i]) == std::signbit(output[i])))
						<< "index " << i << ": expected " << reference[i];
        } else {
            EXPECT_NEAR(output[i], reference[i], tolerance)
			<< "index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Stand‑alone test runner                                                    */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}