/**=============================================================================
@file
    test_div_aw.cpp

@brief
    Fixed-point (Q31/Q16) test for qhmath_hvx_div_aw (vector) function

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
#endif

static int32_t qhl_div_aw(int32_t *input_num, int32_t *input_den, int32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_div_aw(input_num, input_den, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define SCALE_Q31 2147483648.0f
#define SCALE_Q16 65536.0f
#define TOLERANCE 256

static const int64_t ranges[][2] = {
    { -1000000000LL, -1000LL },
    {      1000LL,   1000000000LL }
};

static int32_t input_num[ARR_LEN];
static int32_t input_den[ARR_LEN];
static int32_t output[ARR_LEN];
static int32_t ref_output[ARR_LEN];

static void fill_random_input(int32_t *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const int64_t lo = ranges[i % num_ranges][0];
        const int64_t hi = ranges[i % num_ranges][1];
        int64_t span = hi - lo;
        int64_t v = lo + (static_cast<int64_t>(rand()) % (span == 0 ? 1 : span));
        if (v == 0) v = 1;
        arr[i] = static_cast<int32_t>(v);
    }
}

static void generate_ref_output(uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i) {
        float num_q31 = input_num[i] / SCALE_Q31;
        float den_q31 = input_den[i] / SCALE_Q31;
        float q = num_q31 / den_q31;
        ref_output[i] = static_cast<int32_t>(q * SCALE_Q16);
    }
}

TEST(DivAwTest, InvalidInputs)
{
    EXPECT_EQ(qhl_div_aw(input_num, input_den, output, 0),       -1);
    EXPECT_EQ(qhl_div_aw(input_num, input_den, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_div_aw(nullptr,   input_den, output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_div_aw(input_num, nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_div_aw(nullptr,   nullptr,   nullptr, 0),       -1);
}

TEST(DivAwTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_num, ARR_LEN);
    fill_random_input(input_den, ARR_LEN);
    generate_ref_output(ARR_LEN);

    EXPECT_EQ(qhl_div_aw(input_num, input_den, output, ARR_LEN), 0);

    for (size_t i = 0; i < ARR_LEN; ++i) {
        int64_t diff = std::abs(static_cast<int64_t>(output[i]) - static_cast<int64_t>(ref_output[i]));
        EXPECT_LE(diff, TOLERANCE) << "Mismatch at index " << i;
    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_div_aw\n";
    return 0;
#endif
}
