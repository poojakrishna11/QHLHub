/**=============================================================================
@file
    test_aqf32_convert_auw.cpp

@brief
    SNR-based test for qhmath_hvx_aqf32_convert_auw (vector) function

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

static int32_t qhl_aqf32_convert_auw(uint32_t *input, qf32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_aqf32_convert_auw(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define SNR_THRESHOLD 23.0f

static uint32_t input_arr[ARR_LEN];
static qf32_t   output[ARR_LEN];
static qf32_t   ref_output[ARR_LEN];

static void fill_random_input(uint32_t *arr, size_t len)
{
    for (size_t i = 0; i < len; ++i)
        arr[i] = (static_cast<uint32_t>(i) << 8) ^ (static_cast<uint32_t>(rand()) & 0xFFFFu);
}

TEST(Aqf32ConvertAuwTest, InvalidInputs)
{
    EXPECT_EQ(qhl_aqf32_convert_auw(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_aqf32_convert_auw(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf32_convert_auw(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf32_convert_auw(nullptr,   nullptr, 0),       -1);
}

TEST(Aqf32ConvertAuwTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);

    EXPECT_EQ(qhl_aqf32_convert_auw(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    qhmath_hvx_aqf32_convert_auw_ref(input_arr, ref_output, ARR_LEN);
    float snr = qhmath_hvx_cmp_qf32(ref_output, output, ARR_LEN);
    EXPECT_GE(snr, SNR_THRESHOLD);
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_aqf32_convert_auw\n";
    return 0;
#endif
}
