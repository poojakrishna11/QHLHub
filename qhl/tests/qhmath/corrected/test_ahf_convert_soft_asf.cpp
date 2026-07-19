/**=============================================================================
@file
    test_ahf_convert_soft_asf.cpp

@brief
    Bit-exact test for qhmath_hvx_ahf_convert_soft_asf (vector) function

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

static int32_t qhl_ahf_convert_soft_asf(float *input, __fp16 *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_ahf_convert_soft_asf(input, output, size);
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

static float  input_arr[ARR_LEN];
static __fp16 output[ARR_LEN];
static __fp16 ref_output[ARR_LEN];

static void fill_random_input(float *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const float lo = ranges[i % num_ranges][0];
        const float hi = ranges[i % num_ranges][1];
        arr[i] = lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
    }
}

static void generate_ref_output(uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i)
        ref_output[i] = static_cast<__fp16>(input_arr[i]);
}

TEST(AhfConvertSoftAsfTest, InvalidInputs)
{
    EXPECT_EQ(qhl_ahf_convert_soft_asf(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_ahf_convert_soft_asf(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_ahf_convert_soft_asf(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_ahf_convert_soft_asf(nullptr,   nullptr, 0),       -1);
}

TEST(AhfConvertSoftAsfTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_arr, ARR_LEN);
    generate_ref_output(ARR_LEN);

    EXPECT_EQ(qhl_ahf_convert_soft_asf(input_arr, output, ARR_LEN), 0);

    for (size_t i = 0; i < ARR_LEN; ++i)
        EXPECT_EQ(output[i], ref_output[i]) << "Mismatch at index " << i;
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
    std::cout << "No scalar kernel supported for qhl_ahf_convert_soft_asf\n";
    return 0;
#endif
}
