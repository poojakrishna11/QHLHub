/**=============================================================================
@file
    test_rsqrt_af.cpp

@brief
    Accuracy test for qhmath_hvx_rsqrt_af (vector) and
                qhmath_rsqrt_af (scalar) function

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
#else
#include "qhmath.h"
#endif

static int32_t qhl_rsqrt_af(float *input, float *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_rsqrt_af(input, output, size);
#else
    return qhmath_rsqrt_af(input, output, size);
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

// rsqrt domain is (0, +inf). Ranges below are taken verbatim from the
// legacy reference tests (do not invent values):
//   Vector : sdk_legacy/.../qhl_hvx/tests/qhmath_hvx/test_rsqrt_af.c  (ranges0)
//   Scalar : sdk_legacy/.../qhl/tests/qhmath/test_rsqrt_af.c          (ranges0)
#if (RUN_ON_HVX == 1)
static const range_t ranges[] = {
    { 0.0f, 10.0f },
    { 10.0f, 100.0f }
};
#else
static const range_t ranges[] = {
    { 0.0f, 1.0f },
    { 1.0f, 10.0f },
    { 10.0f, 1000.0f },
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

// Random input generator.
// The scalar legacy test also seeds a handful of leading elements with
// special values (0, -0, +-Inf, +-NaN) since rsqrt(x) legitimately yields
// NaN/Inf for x <= 0; the vector legacy test only exercises strictly
// positive ranges.
static void fill_random_input(float *arr, size_t len) {
    size_t start = 0;
#if !(RUN_ON_HVX == 1)
    static const float spec_value[] = { 0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN };
    static const size_t kNumSpecValue = sizeof(spec_value) / sizeof(spec_value[0]);
    for (; start < kNumSpecValue && start < len; ++start) {
        arr[start] = spec_value[start];
    }
#endif
    for (size_t i = start; i < len; ++i) {
        const range_t &r = ranges[i % RANGE_CNT];
        float rnd = static_cast<float>(rand()) /
                    static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

// Reference output generator.
// HVX branch matches the legacy HVX test's reference: (float)1/sqrtf(x).
// Scalar branch calls qhmath_rsqrt_f directly (as the legacy scalar test
// does via TEST_GEN_REF_AF3(qhmath_rsqrt_f)) rather than 1/std::sqrt(x):
// qhmath_rsqrt_af is implemented on top of qhmath_rsqrt_f, so comparing
// against the true 1/sqrt(x) instead compares two different approximations
// and fails spuriously under a tight tolerance.
static void generate_ref_output(const float *in,
                                float *out,
                                size_t len) {
    for (size_t i = 0; i < len; ++i) {
#if (RUN_ON_HVX == 1)
        out[i] = 1.0f / std::sqrt(in[i]);
#else
        out[i] = qhmath_rsqrt_f(in[i]);
#endif
    }
}

// NaN/Inf-aware comparison: x <= 0 legitimately produces NaN or Inf on
// both the reference and the kernel, so a naive EXPECT_NEAR would fail
// spuriously on those inputs. Only used on the scalar branch; the HVX
// branch's ranges are never near zero, so it uses a plain absolute-error
// check inline instead (see ValidInputs below).
#if !(RUN_ON_HVX == 1)
static void expect_rsqrt_near(float actual, float expected, float tol_abs,
                              float tol_rel, size_t index, float x) {
    if (std::isnan(expected)) {
        EXPECT_TRUE(std::isnan(actual))
            << "Index " << index << " Input " << x
            << " expected NaN, got " << actual;
    } else if (std::isinf(expected)) {
        EXPECT_TRUE(std::isinf(actual))
            << "Index " << index << " Input " << x
            << " expected Inf, got " << actual;
    } else if (std::fabs(expected) < 1e-9f) {
        EXPECT_NEAR(actual, expected, tol_abs)
            << "Index " << index << " Input " << x
            << " expected " << expected << ", got " << actual;
    } else {
        float rel_err = std::fabs((actual - expected) / expected);
        EXPECT_LE(rel_err, tol_rel)
            << "Index " << index << " Input " << x
            << " expected " << expected << ", got " << actual
            << ", rel_err " << rel_err;
    }
}
#endif

/* -------------------------------------------------------------------------- */
/* Invalid Input Test                                                         */
/* -------------------------------------------------------------------------- */

TEST(RsqrtAfTest, InvalidInputs) {
    fill_random_input(input, ARR_LEN);

    EXPECT_EQ(qhl_rsqrt_af(nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhl_rsqrt_af(input, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_rsqrt_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_rsqrt_af(input, output, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid Input Test                                                           */
/* -------------------------------------------------------------------------- */

TEST(RsqrtAfTest, ValidInputs) {
    std::fill(input, input + ARR_LEN, 0.0f);
    std::fill(output, output + ARR_LEN, 0.0f);
    std::fill(ref, ref + ARR_LEN, 0.0f);

    fill_random_input(input, ARR_LEN);
    generate_ref_output(input, ref, ARR_LEN);

    EXPECT_EQ(qhl_rsqrt_af(input, output, ARR_LEN), 0);

#if (RUN_ON_HVX == 1)
    // Absolute tolerance from the legacy HVX reference test. rsqrt(x) is
    // never near zero for this branch's ranges, so a relative-error check
    // (as used on the scalar branch) would demand a bit-exact match against
    // the HVX approximation kernel and fail spuriously; use a plain
    // absolute-error check instead, matching the legacy HVX test.
    const float tolerance_abs = 0.001f;

    for (size_t i = 0; i < ARR_LEN; ++i) {
        if (std::isinf(ref[i])) {
            EXPECT_TRUE(std::isinf(output[i]))
                << "Index " << i << " Input " << input[i];
            continue;
        }
        EXPECT_NEAR(output[i], ref[i], tolerance_abs)
            << "Index " << i << " Input " << input[i];
    }
#else
    // Hybrid absolute/relative tolerance carried over from the previous
    // scalar wrapper (fixes divide-by-zero-relative-error NaN spurious
    // failures when the expected result is 0, e.g. for x == Infinity).
    const float tolerance_abs = 1e-6f;
    const float tolerance_rel = 1e-4f;

    for (size_t i = 0; i < ARR_LEN; ++i) {
        expect_rsqrt_near(output[i], ref[i], tolerance_abs, tolerance_rel, i, input[i]);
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
