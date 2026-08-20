/**=============================================================================
@file
    test_aqf32_convert_asf.cpp

@brief
    Round-trip test for qhmath_hvx_aqf32_convert_asf (vector) function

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

static int32_t qhl_aqf32_convert_asf(float *input, qf32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_aqf32_convert_asf(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256

static const float ranges[][2] = {
    { -1000.0f, -1.0f },
    {     -1.0f,  1.0f },
    {      1.0f, 1000.0f }
};

static float  input_arr[ARR_LEN];
static qf32_t output[ARR_LEN];
static float  roundtrip[ARR_LEN];

static void fill_random_input(float *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const float lo = ranges[i % num_ranges][0];
        const float hi = ranges[i % num_ranges][1];
        arr[i] = lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
    }
}

TEST(Aqf32ConvertAsfTest, InvalidInputs)
{
    EXPECT_EQ(qhl_aqf32_convert_asf(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_aqf32_convert_asf(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf32_convert_asf(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf32_convert_asf(nullptr,   nullptr, 0),       -1);
}

TEST(Aqf32ConvertAsfTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);

    EXPECT_EQ(qhl_aqf32_convert_asf(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    qhmath_hvx_asf_convert_aqf32(output, roundtrip, ARR_LEN);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        float diff = input_arr[i] - roundtrip[i];
        EXPECT_LT(fabsf(diff), 1.0f) << "Mismatch at index " << i;
    }
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_aqf32_convert_asf\n";
    return 0;
#endif
}
