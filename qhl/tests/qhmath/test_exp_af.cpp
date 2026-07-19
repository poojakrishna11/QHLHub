/**=============================================================================
@file
    test_exp_af.cpp

@brief
    Accuracy test for qhmath_hvx_exp_af (vector) and
                qhmath_exp_af (scalar) function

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

static int32_t qhl_exp_af(float *input, float *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_exp_af(input, output, size);
#else
    return qhmath_exp_af(input, output, size);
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

// exp input ranges (from legacy ranges0[])
static const range_t ranges[] = {
#if (RUN_ON_HVX != 1)
    { -200.0f, -38.5f },
    {  -38.5f,   0.0f },
    {    0.0f,  38.5f },
    {   38.5f, 200.0f }
#else
    { -10.0f, -5.0f },
    {  -5.0f,  0.0f },
    {   0.0f,  5.0f },
    {   5.0f, 10.0f }
#endif
};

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

#if (RUN_ON_HVX != 1)
// Special floating point values exercised only by the scalar build (mirrors
// the legacy spec_value[] table used by TEST_AF3_INIT_SPEC_VAL).
static const float spec_value[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};

static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);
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

#if (RUN_ON_HVX != 1)
    // Seed the leading elements with special floating point values, mirroring
    // the legacy scalar test's TEST_AF3_INIT_SPEC_VAL behaviour.
    for (size_t i = 0; i < NUM_SPEC_VALUE && i < len; ++i) {
        arr[i] = spec_value[i];
    }
#endif
}

// Reference output generator. Uses the scalar qhmath_exp_f() helper (declared
// in qhmath.h) as the reference for both build variants.
static void generate_ref_output(const float *in,
                                float *out,
                                size_t len) {
    for (size_t i = 0; i < len; ++i) {
        out[i] = qhmath_exp_f(in[i]);
    }
}

/* -------------------------------------------------------------------------- */
/* Invalid Input Test                                                         */
/* -------------------------------------------------------------------------- */

TEST(ExpHVXTest, InvalidInputs) {
    fill_random_input(input, ARR_LEN);

    EXPECT_EQ(qhl_exp_af(nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhl_exp_af(input, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_exp_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_exp_af(input, output, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid Input Test                                                           */
/* -------------------------------------------------------------------------- */

TEST(ExpHVXTest, ValidInputs) {
    std::fill(input, input + ARR_LEN, 0.0f);
    std::fill(output, output + ARR_LEN, 0.0f);
    std::fill(ref, ref + ARR_LEN, 0.0f);

    fill_random_input(input, ARR_LEN);
    generate_ref_output(input, ref, ARR_LEN);

    EXPECT_EQ(qhl_exp_af(input, output, ARR_LEN), 0);

#if (RUN_ON_HVX == 1)
    // Matches the tolerance used by the legacy vector test (0.01%).
    const float error_percent_threshold = 0.01f;

    for (size_t i = 0; i < ARR_LEN; ++i) {
        if (std::isinf(ref[i])) {
            // exp(x) can legitimately overflow to +/-Inf for large |x|.
            // Avoid an Inf-Inf subtraction (which yields NaN) and instead
            // require both sides to be infinite with matching sign.
            EXPECT_TRUE(std::isinf(output[i]) &&
                        (std::signbit(ref[i]) == std::signbit(output[i])))
                << "Index " << i
                << " Input " << input[i];
            continue;
        }

        float error_percent = std::fabs((ref[i] - output[i]) / ref[i]) * 100.0f;
        EXPECT_LE(error_percent, error_percent_threshold)
            << "Index " << i
            << " Input " << input[i];
    }
#else
    const float tolerance = 1e-5f;

    for (size_t i = 0; i < ARR_LEN; ++i) {
        if (std::isnan(ref[i])) {
            EXPECT_TRUE(std::isnan(output[i]))
                << "Index " << i
                << " Input " << input[i];
            continue;
        }

        if (std::isinf(ref[i])) {
            // exp(x) can legitimately overflow to +/-Inf for large |x| (and
            // for the +/-INFINITY special values). Guard against an
            // Inf-Inf subtraction (which yields NaN) by comparing sign and
            // infiniteness directly instead of using EXPECT_NEAR.
            EXPECT_TRUE(std::isinf(output[i]) &&
                        (std::signbit(ref[i]) == std::signbit(output[i])))
                << "Index " << i
                << " Input " << input[i];
            continue;
        }

        EXPECT_NEAR(output[i], ref[i], tolerance)
            << "Index " << i
            << " Input " << input[i];
    }
#endif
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
