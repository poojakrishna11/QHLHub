/**=============================================================================
@file
    test_aqf16_convert_aub.cpp

@brief
    SNR-based test for qhmath_hvx_aqf16_convert_aub (vector) function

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

static int32_t qhl_aqf16_convert_aub(uint8_t *input, qf16_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_aqf16_convert_aub(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define SNR_THRESHOLD 15.0f

static uint8_t input_arr[ARR_LEN];
static qf16_t  output[ARR_LEN];
static qf16_t  ref_output[ARR_LEN];

static void fill_random_input(uint8_t *arr, size_t len)
{
    for (size_t i = 0; i < len; ++i)
        arr[i] = static_cast<uint8_t>((i >> 8) ^ (rand() & 0xFF));
}

TEST(Aqf16ConvertAubTest, InvalidInputs)
{
    EXPECT_EQ(qhl_aqf16_convert_aub(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_aqf16_convert_aub(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf16_convert_aub(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf16_convert_aub(nullptr,   nullptr, 0),       -1);
}

TEST(Aqf16ConvertAubTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);

    EXPECT_EQ(qhl_aqf16_convert_aub(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    qhmath_hvx_aqf16_convert_aub_ref(input_arr, ref_output, ARR_LEN);
    float snr = qhmath_hvx_cmp_qf16(ref_output, output, ARR_LEN);
    EXPECT_GE(snr, SNR_THRESHOLD);
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_aqf16_convert_aub\n";
    return 0;
#endif
}
