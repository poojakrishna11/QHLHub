/**=============================================================================
@file
    test_clipping_aw.cpp

@brief
    Bit-exact test for qhmath_hvx_clipping_aw (vector) function

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/
#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <iostream>

#if RUN_ON_HVX == 1
#include "qhmath_hvx.h"
#endif

static int32_t qhl_clipping_aw(int32_t *input, int32_t *output, uint32_t size, int32_t low_level, int32_t high_level) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_clipping_aw(input, output, size, low_level, high_level);
#else
    return 0;
#endif
}

#define ARR_LEN 256

static const int32_t low_level  = -1010;
static const int32_t high_level = 1010;

static const int64_t ranges[][2] = {
    { -200000, -10000 },
    {  -10000,  -1000 },
    {   -1000,   1000 },
    {    1000,  10000 },
    {   10000, 200000 }
};

static int32_t input_arr[ARR_LEN];
static int32_t output[ARR_LEN];
static int32_t ref_output[ARR_LEN];

static void fill_random_input(int32_t *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const int64_t lo = ranges[i % num_ranges][0];
        const int64_t hi = ranges[i % num_ranges][1];
        int64_t span = hi - lo;
        arr[i] = static_cast<int32_t>(lo + (rand() % (span == 0 ? 1 : span)));
    }
}

static void generate_ref_output(uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i) {
        int32_t v = input_arr[i];
        if (v < low_level) v = low_level;
        if (v > high_level) v = high_level;
        ref_output[i] = v;
    }
}

TEST(ClippingAwTest, InvalidInputs)
{
    EXPECT_EQ(qhl_clipping_aw(input_arr, output, 0,       low_level, high_level), -1);
    EXPECT_EQ(qhl_clipping_aw(input_arr, nullptr, ARR_LEN, low_level, high_level), -1);
    EXPECT_EQ(qhl_clipping_aw(nullptr,   output,  ARR_LEN, low_level, high_level), -1);
    EXPECT_EQ(qhl_clipping_aw(nullptr,   nullptr, 0,       low_level, high_level), -1);
}

TEST(ClippingAwTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);
    generate_ref_output(ARR_LEN);

    EXPECT_EQ(qhl_clipping_aw(input_arr, output, ARR_LEN, low_level, high_level), 0);

    for (size_t i = 0; i < ARR_LEN; ++i)
        EXPECT_EQ(output[i], ref_output[i]) << "Mismatch at index " << i;
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_clipping_aw\n";
    return 0;
#endif
}
