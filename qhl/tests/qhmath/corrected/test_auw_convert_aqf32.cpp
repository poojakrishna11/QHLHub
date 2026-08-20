/**=============================================================================
@file
    test_auw_convert_aqf32.cpp

@brief
    Bitwise test for qhmath_hvx_auw_convert_aqf32 (vector) function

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

static int32_t qhl_auw_convert_aqf32(qf32_t *input, uint32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_auw_convert_aqf32(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define TOL     1

static qf32_t   input_arr[ARR_LEN];
static uint32_t output[ARR_LEN];
static uint32_t ref_output[ARR_LEN];

#if RUN_ON_HVX == 1
static uint32_t seed_uint32[ARR_LEN];
#endif

static void fill_random_input(uint32_t *arr, size_t len)
{
    for (size_t i = 0; i < len; ++i)
        arr[i] = (static_cast<uint32_t>(i) << 6) ^ (static_cast<uint32_t>(rand()) & 0xFFFFu);
}

TEST(AuwConvertAqf32Test, InvalidInputs)
{
    EXPECT_EQ(qhl_auw_convert_aqf32(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_auw_convert_aqf32(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_auw_convert_aqf32(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_auw_convert_aqf32(nullptr,   nullptr, 0),       -1);
}

TEST(AuwConvertAqf32Test, ValidInputs)
{
    srand(12345);

#if RUN_ON_HVX == 1
    fill_random_input(seed_uint32, ARR_LEN);
    qhmath_hvx_aqf32_convert_auw_ref(seed_uint32, input_arr, ARR_LEN);
#endif

    EXPECT_EQ(qhl_auw_convert_aqf32(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    qhmath_hvx_auw_convert_aqf32_ref(input_arr, ref_output, ARR_LEN);
    int mismatch = qhmath_hvx_cmp_uw(ref_output, output, ARR_LEN, TOL);
    EXPECT_EQ(mismatch, 0);
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_auw_convert_aqf32\n";
    return 0;
#endif
}
