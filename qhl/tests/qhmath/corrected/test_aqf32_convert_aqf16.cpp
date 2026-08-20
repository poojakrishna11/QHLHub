/**=============================================================================
@file
    test_aqf32_convert_aqf16.cpp

@brief
    Chained SNR-based test for qhmath_hvx_aqf32_convert_aqf16 (vector) function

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

static int32_t qhl_aqf32_convert_aqf16(qf16_t *input, qf32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_aqf32_convert_aqf16(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define SNR_THRESHOLD 14.0f

static qf16_t input_arr[ARR_LEN];
static qf32_t output[ARR_LEN];
static qf32_t ref_output[ARR_LEN];

#if RUN_ON_HVX == 1
static int32_t seed_int32[ARR_LEN];
#endif

static void fill_random_input(int32_t *arr, size_t len)
{
    int k = -512;
    for (size_t i = 0; i < len; ++i) {
        arr[i] = k;
        ++k;
        if (k == 512) k = -512;
    }
}

TEST(Aqf32ConvertAqf16Test, InvalidInputs)
{
    EXPECT_EQ(qhl_aqf32_convert_aqf16(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_aqf32_convert_aqf16(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf32_convert_aqf16(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_aqf32_convert_aqf16(nullptr,   nullptr, 0),       -1);
}

TEST(Aqf32ConvertAqf16Test, ValidInputs)
{
    srand(12345);

#if RUN_ON_HVX == 1
    fill_random_input(seed_int32, ARR_LEN);
    qhmath_hvx_aqf16_convert_aw_ref(seed_int32, input_arr, ARR_LEN);
#endif

    EXPECT_EQ(qhl_aqf32_convert_aqf16(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    qhmath_hvx_aqf32_convert_aw_ref(seed_int32, ref_output, ARR_LEN);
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
    std::cout << "No scalar kernel supported for qhl_aqf32_convert_aqf16\n";
    return 0;
#endif
}
