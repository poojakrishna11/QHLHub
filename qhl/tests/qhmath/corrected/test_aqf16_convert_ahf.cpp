/**=============================================================================
@file
    test_aqf16_convert_ahf.cpp

@brief
    SNR-based test for qhmath_hvx_aqf16_convert_ahf (vector) function

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/
#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <iostream>

#if RUN_ON_HVX == 1
#include "qhmath_hvx.h"
#include "qhmath_hvx_cvt.h"
#endif

static int32_t qhl_aqf16_convert_ahf(__fp16 *input, qf16_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_aqf16_convert_ahf(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256

static const float ranges[][2] = {
    { -65504.0f, -1.0f },
    {     -1.0f,  1.0f },
    {      1.0f, 65504.0f }
};

static __fp16 input_arr[ARR_LEN];
static qf16_t output[ARR_LEN];
static qf16_t roundtrip[ARR_LEN];

static void fill_random_input(__fp16 *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const float lo = ranges[i % num_ranges][0];
        const float hi = ranges[i % num_ranges][1];
        arr[i] = static_cast<__fp16>(lo + (hi - lo) * ((float)rand() / (float)RAND_MAX));
    }
}

TEST(Aqf16ConvertAhfTest, InvalidInputs)
{
    EXPECT_EQ(qhl_aqf16_convert_ahf(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_aqf16_convert_ahf(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf16_convert_ahf(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf16_convert_ahf(nullptr,   nullptr, 0),       -1);
}

TEST(Aqf16ConvertAhfTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);

    EXPECT_EQ(qhl_aqf16_convert_ahf(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    __fp16 back[ARR_LEN];
    qhmath_hvx_ahf_convert_aqf16(output, back, ARR_LEN);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        float diff = static_cast<float>(input_arr[i]) - static_cast<float>(back[i]);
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
    std::cout << "No scalar kernel supported for qhl_aqf16_convert_ahf\n";
    return 0;
#endif
}
