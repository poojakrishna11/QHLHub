/**
 * GoogleTest Migration Notes for test_log_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_log_af (vectorized log) with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges)
 *   - Boundary checks (special floating‑point values)
 *
 * Original macros/logic and replacements:
 *   - TEST_AF3_INIT_SPEC_VAL   -> fill_spec_values() helper
 *   - TEST_AF3_INIT_INPUT      -> fill_random() helper
 *   - TEST_GEN_REF_AF3(qhmath_log_f) -> generate_ref() using scalar qhmath_log_f
 *   - TEST_EXEC_PARAM_AF3      -> Direct call + EXPECT_EQ on return code
 *   - TEST_EXEC_ACC_AF3        -> Compare each output element with reference via EXPECT_NEAR
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include "qhmath.h"

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* Range definitions used for random input generation */
typedef struct {
    float lo;
    float hi;
} range0_t;

static const range0_t ranges0[] = {
    {0.0f,   0.707f},
    {0.707f, 10000.0f}
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

/* Helper: fill an array with pseudo‑random values drawn from the defined ranges */
static void fill_random(float *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const range0_t &r = ranges0[i % RANGE_CNT0];
        float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

/* Special floating‑point values used to test edge conditions */
static const float spec_value[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};
static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);

/* Helper: place the special values at the beginning of the array */
static void fill_spec_values(float *arr, uint32_t len) {
    uint32_t cnt = static_cast<uint32_t>(std::min(len, static_cast<uint32_t>(NUM_SPEC_VALUE)));
    for (uint32_t i = 0; i < cnt; ++i) {
        arr[i] = spec_value[i];
    }
}

/* Helper: generate reference results using the scalar implementation */
static void generate_ref(const float *in, float *ref, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        ref[i] = qhmath_log_f(in[i]);   // scalar reference
    }
}

/* -------------------------------------------------------------------------- */
/* Test suite for qhmath_log_af                                               */
/* -------------------------------------------------------------------------- */

TEST(LogAF, InvalidInputs) {
    float input[ARR_LEN];
    float output[ARR_LEN];
    fill_random(input, ARR_LEN);

    /* 1. Null input pointer */
    EXPECT_EQ(qhmath_log_af(nullptr, output, ARR_LEN), -1);

    /* 2. Null output pointer */
    EXPECT_EQ(qhmath_log_af(input, nullptr, ARR_LEN), -1);

    /* 3. Zero length */
    EXPECT_EQ(qhmath_log_af(input, output, 0), -1);

    /* 4. Both pointers null */
    EXPECT_EQ(qhmath_log_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhmath_log_af(nullptr, nullptr, 0), -1);
}

/* Test that the function correctly handles the special edge values */
TEST(LogAF, SpecialValues) {
    float input[ARR_LEN];
    float output[ARR_LEN];
    float ref[ARR_LEN];

    /* Initialise the whole array with random data, then overwrite the first N entries */
    fill_random(input, ARR_LEN);
    fill_spec_values(input, ARR_LEN);
    generate_ref(input, ref, ARR_LEN);

    EXPECT_EQ(qhmath_log_af(input, output, ARR_LEN), 0);

    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        /* Use a relatively loose tolerance for NaN/Inf comparisons */
        if (std::isnan(ref[i])) {
            EXPECT_TRUE(std::isnan(output[i])) << "index " << i;
        } else if (std::isinf(ref[i])) {
            EXPECT_TRUE(std::isinf(output[i]) && (std::signbit(ref[i]) == std::signbit(output[i])))
                << "index " << i;
        } else {
            EXPECT_NEAR(output[i], ref[i], 1e-5f) << "index " << i;
        }
    }
}

/* Typical random data flow with accuracy verification */
TEST(LogAF, ValidRandom) {
    float input[ARR_LEN];
    float output[ARR_LEN];
    float ref[ARR_LEN];

    fill_random(input, ARR_LEN);
    generate_ref(input, ref, ARR_LEN);

    EXPECT_EQ(qhmath_log_af(input, output, ARR_LEN), 0);

    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_NEAR(output[i], ref[i], 1e-5f) << "index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Main entry point for the test binary                                        */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}