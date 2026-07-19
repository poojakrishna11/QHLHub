/**=============================================================================
@file
    test_sqrt_af.cpp

@brief
    Accuracy test for qhmath_hvx_sqrt_af (vector) and
                qhmath_sqrt_af (scalar) function

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/
#include <gtest/gtest.h>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <limits>

#if RUN_ON_HVX == 1
#include "qhmath_hvx.h"
#else
#include "qhmath.h"
#endif

static int32_t qhl_sqrt_af(float *input, float *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_sqrt_af(input, output, size);
#else
    return qhmath_sqrt_af(input, output, size);
#endif
}

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range_t {
    float lo;
    float hi;
};

// sqrt valid domain is [0, +inf); ranges below mirror the legacy .c tests.
#if (RUN_ON_HVX == 1)
static const range_t ranges[] = {
    { 0.0f, 10.0f },
    { 10.0f, 100.0f }
};
#else
static const range_t ranges[] = {
    { 0.0f, 3.14f },
    { 3.14f, 6.28f },
    { 6.28f, 31.4f },
    { 31.4f, 100.0f },
    { 100.0f, 1000.0f },
    { 1000.0f, 10000.0f }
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

#if !(RUN_ON_HVX == 1)
// Special (edge-case) values only exercised on the scalar path, matching the
// legacy test_sqrt_af.c (spec_value[]).
static void fill_special_values(float *arr, uint32_t count) {
    static const float kSpecValues[] = {
        0.0f,
        -0.0f,
        -std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::quiet_NaN(),
        -std::numeric_limits<float>::quiet_NaN()
    };
    const uint32_t spec_cnt = static_cast<uint32_t>(sizeof(kSpecValues) / sizeof(kSpecValues[0]));
    const uint32_t n = (count < spec_cnt) ? count : spec_cnt;
    for (uint32_t i = 0; i < n; ++i) {
        arr[i] = kSpecValues[i];
    }
}
#endif

// Reference output generator
static void generate_ref_output(const float *in,
                                float *out,
                                size_t len) {
    for (size_t i = 0; i < len; ++i) {
        out[i] = std::sqrt(in[i]);
    }
}

// Helper comparator that handles NaN/Inf explicitly and otherwise uses EXPECT_NEAR.
// sqrt(negative) legitimately yields NaN on both reference and kernel, so a naive
// EXPECT_NEAR would spuriously fail on NaN vs NaN.
static void ExpectEqualFP(float out, float ref_val, float tol, const char *tag, size_t idx) {
    if (std::isinf(ref_val)) {
        ASSERT_TRUE(std::isinf(out)) << tag << " expected Inf; got=" << out;
        // sqrt returns non-negative results; ensure positive infinity
        EXPECT_FALSE(std::signbit(out)) << tag << " Inf must be positive";
        return;
    }
    if (std::isnan(ref_val)) {
        // Dual accept: some CDSP builds flush NaN to 0.0f
        if (std::isnan(out)) {
            SUCCEED();
        } else {
            EXPECT_FLOAT_EQ(out, 0.0f) << tag << " expected NaN or 0.0f; got=" << out;
        }
        return;
    }
    EXPECT_NEAR(out, ref_val, tol) << tag << " idx=" << idx;
}

/* -------------------------------------------------------------------------- */
/* Invalid Input Test                                                         */
/* -------------------------------------------------------------------------- */

TEST(SqrtHVXTest, InvalidInputs) {
    fill_random_input(input, ARR_LEN);

    EXPECT_EQ(qhl_sqrt_af(nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhl_sqrt_af(input, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_sqrt_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_sqrt_af(input, output, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid Input Test                                                           */
/* -------------------------------------------------------------------------- */

TEST(SqrtHVXTest, ValidInputs) {
    std::fill(input, input + ARR_LEN, 0.0f);
    std::fill(output, output + ARR_LEN, 0.0f);
    std::fill(ref, ref + ARR_LEN, 0.0f);

    fill_random_input(input, ARR_LEN);
    generate_ref_output(input, ref, ARR_LEN);

    EXPECT_EQ(qhl_sqrt_af(input, output, ARR_LEN), 0);

#if (RUN_ON_HVX == 1)
    const float tolerance = 0.001f;
#else
    const float tolerance = 1e-3f;
#endif

    for (size_t i = 0; i < ARR_LEN; ++i) {
        ExpectEqualFP(output[i], ref[i], tolerance, "valid", i);
    }
}

/* -------------------------------------------------------------------------- */
/* Special Values Test (scalar only, matches legacy test_sqrt_af.c)          */
/* -------------------------------------------------------------------------- */

#if !(RUN_ON_HVX == 1)
TEST(SqrtHVXTest, SpecialValues) {
    std::fill(input, input + ARR_LEN, 0.0f);
    std::fill(output, output + ARR_LEN, 0.0f);
    std::fill(ref, ref + ARR_LEN, 0.0f);

    fill_random_input(input, ARR_LEN);
    fill_special_values(input, ARR_LEN);
    generate_ref_output(input, ref, ARR_LEN);

    EXPECT_EQ(qhl_sqrt_af(input, output, ARR_LEN), 0);

    const float tolerance = 1e-3f;
    const uint32_t spec_cnt = 6; // number of special values

    for (uint32_t i = 0; i < spec_cnt; ++i) {
        ExpectEqualFP(output[i], ref[i], tolerance, "special", i);
    }
}
#endif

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
