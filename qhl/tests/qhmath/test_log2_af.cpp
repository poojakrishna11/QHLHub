/**=============================================================================
@file
    test_log2_af.cpp

@brief
    Accuracy test for qhmath_hvx_log2_af (vector) and
                qhmath_log2_af (scalar) function

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/
#include <gtest/gtest.h>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <iostream>

#if RUN_ON_HVX == 1
#include "qhmath_hvx.h"
#endif
#include "qhmath.h"

static int32_t qhl_log2_af(float *input, float *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_log2_af(input, output, size);
#else
    return qhmath_log2_af(input, output, size);
#endif
}

#ifndef ARR_LEN
#define ARR_LEN 1000
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range_t {
    float lo;
    float hi;
};

// log2 domain: positive reals. Ranges below are taken verbatim from the
// legacy test files for each build variant.
#if (RUN_ON_HVX == 1)
// From legacy libs/qhl_hvx/tests/qhmath_hvx/test_log2_af.c
static const range_t ranges[] = {
    { 0.0f,     5.0f },
    { 5.0f,    10.0f },
    { 10.0f,  100.0f },
    { 100.0f, 1000.0f }
};
#else
// From legacy libs/qhl/tests/qhmath/test_log2_af.c
static const range_t ranges[] = {
    { 0.0f,   0.707f },
    { 0.707f, 10000.0f }
};
#endif

#if (RUN_ON_HVX == 1)
static float input[ARR_LEN] __attribute__((aligned(128)));
static float output[ARR_LEN] __attribute__((aligned(128)));
static float ref[ARR_LEN];
#else
static float_a8_t input[ARR_LEN];
static float_a8_t output[ARR_LEN];
static float_a8_t ref[ARR_LEN];
#endif

static const size_t RANGE_CNT = sizeof(ranges) / sizeof(ranges[0]);

// Special floating-point values exercised by the legacy scalar test.
// Not used by the HVX legacy test, so only compiled in for that build to
// avoid an unused-function build failure under -Werror.
#if (RUN_ON_HVX != 1)
static const float spec_value[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};
static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);

static void init_special_values(float_a8_t *arr) {
    for (size_t i = 0; i < NUM_SPEC_VALUE && i < ARR_LEN; ++i) {
        arr[i] = spec_value[i];
    }
}
#endif

/* -------------------------------------------------------------------------- */
/* Helper functions                                                           */
/* -------------------------------------------------------------------------- */

// Random input generator
static void fill_random_input(float *arr, size_t len) {
    for (size_t i = 0; i < len; ++i) {
        const range_t &r = ranges[i % RANGE_CNT];
        float rnd = static_cast<float>(rand()) /
                    static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

// Reference output generator (scalar qhmath_log2_f is used for both build
// variants so the same reference is compared against in each case).
static void generate_ref_output(const float *in,
                                float *out,
                                size_t len) {
    for (size_t i = 0; i < len; ++i) {
        out[i] = qhmath_log2_f(in[i]);
    }
}

/* -------------------------------------------------------------------------- */
/* Invalid Input Test                                                         */
/* -------------------------------------------------------------------------- */

TEST(Log2HVXTest, InvalidInputs) {
    fill_random_input(input, ARR_LEN);

    EXPECT_EQ(qhl_log2_af(input, output, 0), -1);
    EXPECT_EQ(qhl_log2_af(input, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_log2_af(input, nullptr, 0), -1);
    EXPECT_EQ(qhl_log2_af(nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhl_log2_af(nullptr, output, 0), -1);
    EXPECT_EQ(qhl_log2_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_log2_af(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid Input Test                                                           */
/* -------------------------------------------------------------------------- */

TEST(Log2HVXTest, ValidInputs) {
    std::fill(input, input + ARR_LEN, 0.0f);
    std::fill(output, output + ARR_LEN, 0.0f);
    std::fill(ref, ref + ARR_LEN, 0.0f);

    fill_random_input(input, ARR_LEN);
#if (RUN_ON_HVX != 1)
    // Matches legacy scalar test: overwrite the first few entries with
    // special values (0, -0, -inf, inf, NaN).
    init_special_values(input);
#endif
    generate_ref_output(input, ref, ARR_LEN);

    EXPECT_EQ(qhl_log2_af(input, output, ARR_LEN), 0);

#if (RUN_ON_HVX == 1)
    // Absolute tolerance carried over from the legacy HVX test.
    const float tolerance = 1.0f;
#else
    // Absolute tolerance carried over from the legacy scalar test's intent.
    const float tolerance = 1e-5f;
#endif

    for (size_t i = 0; i < ARR_LEN; ++i) {
        // log2(x) legitimately produces NaN (x < 0) or -Inf (x == 0) for
        // parts of the tested domain, so guard against spurious EXPECT_NEAR
        // failures on NaN/Inf comparisons.
        if (std::isnan(ref[i])) {
            EXPECT_TRUE(std::isnan(output[i]))
                << "Index " << i
                << " Input " << input[i];
        } else if (std::isinf(ref[i])) {
            EXPECT_TRUE(std::isinf(output[i]) &&
                        (std::signbit(ref[i]) == std::signbit(output[i])))
                << "Index " << i
                << " Input " << input[i];
        } else {
            EXPECT_NEAR(output[i], ref[i], tolerance)
                << "Index " << i
                << " Input " << input[i];
        }
    }
}
int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
  #if __HEXAGON_ARCH__ >= 68
    return RUN_ALL_TESTS();
  #else
    std::cout << "HVX float not supported for this architecture\n";
    return 0;
  #endif
#else
    return RUN_ALL_TESTS();
#endif
}
