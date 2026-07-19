/**=============================================================================
@file
    test_sinh_ahf.cpp

@brief
    Percent-error test for qhmath_hvx_sinh_ahf (vector) function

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

static int32_t qhl_sinh_ahf(__fp16 *input, __fp16 *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_sinh_ahf(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define ERROR_PERCENT_THRESHOLD 5.0f

static const float ranges[][2] = {
    { -20.0f, -1.0f },
    {  -1.0f,  1.0f },
    {   1.0f, 20.0f }
};

static __fp16 input_arr[ARR_LEN];
static __fp16 output[ARR_LEN];
static float  ref_output[ARR_LEN];

static void fill_random_input(__fp16 *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const float lo = ranges[i % num_ranges][0];
        const float hi = ranges[i % num_ranges][1];
        arr[i] = static_cast<__fp16>(lo + (hi - lo) * ((float)rand() / (float)RAND_MAX));
    }
}

static void generate_ref_output(uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i)
        ref_output[i] = sinhf(static_cast<float>(input_arr[i]));
}

TEST(SinhAhfTest, InvalidInputs)
{
    EXPECT_EQ(qhl_sinh_ahf(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_sinh_ahf(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_sinh_ahf(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_sinh_ahf(nullptr,   nullptr, 0),       -1);
}

TEST(SinhAhfTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);
    generate_ref_output(ARR_LEN);

    EXPECT_EQ(qhl_sinh_ahf(input_arr, output, ARR_LEN), 0);

    for (size_t i = 0; i < ARR_LEN; ++i) {
        float got = static_cast<float>(output[i]);
        float ref = ref_output[i];
        bool ref_fin = std::isfinite(ref) && fabsf(ref) < 65504.0f;
        bool got_fin = std::isfinite(got);
        if (!ref_fin || !got_fin) {
            EXPECT_EQ(ref_fin, got_fin) << "Mismatch at index " << i;
            continue;
        }
        float err_percent = (ref != 0.0f) ? fabsf((ref - got) / ref) * 100.0f
                                           : fabsf(got) * 100.0f;
        EXPECT_LE(err_percent, ERROR_PERCENT_THRESHOLD) << "Mismatch at index " << i;
    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
  #if __HEXAGON_ARCH__ >= 68
    return RUN_ALL_TESTS();
  #else
    std::cout << "HVX float not supported for this architecture\n";
    return 0;
  #endif
#else
    std::cout << "No scalar kernel supported for qhl_sinh_ahf\n";
    return 0;
#endif
}
