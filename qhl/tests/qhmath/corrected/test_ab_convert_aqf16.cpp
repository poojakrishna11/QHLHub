/**=============================================================================
@file
    test_ab_convert_aqf16.cpp

@brief
    Bitwise test for qhmath_hvx_ab_convert_aqf16 (vector) function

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

static int32_t qhl_ab_convert_aqf16(qf16_t *input, int8_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_ab_convert_aqf16(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define TOL     1

static qf16_t  input_arr[ARR_LEN];
static int8_t  output[ARR_LEN];
static int8_t  ref_output[ARR_LEN];

#if RUN_ON_HVX == 1
static int8_t seed_int8[ARR_LEN];
#endif

static void fill_random_input(int8_t *arr, size_t len)
{
    int k = -128;
    for (size_t i = 0; i < len; ++i) {
        arr[i] = static_cast<int8_t>(k);
        ++k;
        if (k == 128) k = -128;
    }
}

TEST(AbConvertAqf16Test, InvalidInputs)
{
    EXPECT_EQ(qhl_ab_convert_aqf16(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_ab_convert_aqf16(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_ab_convert_aqf16(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_ab_convert_aqf16(nullptr,   nullptr, 0),       -1);
}

TEST(AbConvertAqf16Test, ValidInputs)
{
    srand(12345);

#if RUN_ON_HVX == 1
    fill_random_input(seed_int8, ARR_LEN);
    qhmath_hvx_aqf16_convert_ab_ref(seed_int8, input_arr, ARR_LEN);
#endif

    EXPECT_EQ(qhl_ab_convert_aqf16(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    qhmath_hvx_ab_convert_aqf16_ref(input_arr, ref_output, ARR_LEN);
    int mismatch = qhmath_hvx_cmp_b(ref_output, output, ARR_LEN, TOL);
    EXPECT_EQ(mismatch, 0);
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_ab_convert_aqf16\n";
    return 0;
#endif
}
