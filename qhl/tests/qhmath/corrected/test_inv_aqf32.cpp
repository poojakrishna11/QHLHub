/**=============================================================================
@file
    test_inv_aqf32.cpp

@brief
    Tolerance-based test for qhmath_hvx_inv_aqf32 (vector) function

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/
#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <cmath>
#include <iostream>

#if RUN_ON_HVX == 1
#include "qhmath_hvx.h"
#include "qhmath_hvx_cvt.h"
#endif

static int32_t qhl_inv_aqf32(qf32_t *input, qf32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_inv_aqf32(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define TOLERANCE 0.05f

static const float ranges[][2] = {
    { -1000.0f, -100.0f },
    {  -100.0f,  100.0f },
    {   100.0f, 1000.0f }
};

static qf32_t input_arr[ARR_LEN];
static qf32_t output[ARR_LEN];
static float  ref_output[ARR_LEN];

#if RUN_ON_HVX == 1
static float seed_float[ARR_LEN];
#endif

static void fill_random_input(float *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const float lo = ranges[i % num_ranges][0];
        const float hi = ranges[i % num_ranges][1];
        float v = lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
        if (v == 0.0f) v = 1.0f;
        arr[i] = v;
    }
}

TEST(InvAqf32Test, InvalidInputs)
{
    EXPECT_EQ(qhl_inv_aqf32(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_inv_aqf32(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_inv_aqf32(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_inv_aqf32(nullptr,   nullptr, 0),       -1);
}

TEST(InvAqf32Test, ValidInputs)
{
    srand(12345);

#if RUN_ON_HVX == 1
    fill_random_input(seed_float, ARR_LEN);
    qhmath_hvx_aqf32_convert_asf(seed_float, input_arr, ARR_LEN);
    for (uint32_t i = 0; i < ARR_LEN; ++i)
        ref_output[i] = 1.0f / seed_float[i];
#endif

    EXPECT_EQ(qhl_inv_aqf32(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    float got_float[ARR_LEN];
    qhmath_hvx_asf_convert_aqf32(output, got_float, ARR_LEN);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        float diff = fabsf(got_float[i] - ref_output[i]);
        EXPECT_LE(diff, TOLERANCE * fabsf(ref_output[i])) << "Mismatch at index " << i;
    }
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
  #if __HEXAGON_ARCH__ >= 68 && __HEXAGON_ARCH__ < 79
    return RUN_ALL_TESTS();
  #else
    std::cout << "HVX qf32 not supported for this architecture\n";
    return 0;
  #endif
#else
    std::cout << "No scalar kernel supported for qhl_inv_aqf32\n";
    return 0;
#endif
}
