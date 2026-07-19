/**=============================================================================
@file
    test_hypot_af.cpp

@brief
    Tolerance-based test for qhmath_hvx_hypot_af (vector) function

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

static int32_t qhl_hypot_af(float *input_a, float *input_b, float *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_hypot_af(input_a, input_b, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define TOLERANCE 0.01f

static const float ranges[][2] = {
    { -10.0f, -1.0f },
    {  -1.0f,  1.0f },
    {   1.0f, 10.0f }
};

static float input_a[ARR_LEN];
static float input_b[ARR_LEN];
static float output[ARR_LEN];
static float ref_output[ARR_LEN];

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
        ref_output[i] = sqrtf(input_a[i] * input_a[i] + input_b[i] * input_b[i]);
}

TEST(HypotAfTest, InvalidInputs)
{
    EXPECT_EQ(qhl_hypot_af(input_a, input_b, output, 0),       -1);
    EXPECT_EQ(qhl_hypot_af(input_a, input_b, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_hypot_af(nullptr,  input_b, output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_hypot_af(input_a,  nullptr, output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_hypot_af(nullptr,  nullptr, nullptr, 0),       -1);
}

TEST(HypotAfTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_a, ARR_LEN);
    fill_random_input(input_b, ARR_LEN);
    generate_ref_output(ARR_LEN);

    EXPECT_EQ(qhl_hypot_af(input_a, input_b, output, ARR_LEN), 0);

    for (size_t i = 0; i < ARR_LEN; ++i) {
        float diff = fabsf(output[i] - ref_output[i]);
        EXPECT_LE(diff, TOLERANCE * fabsf(ref_output[i])) << "Mismatch at index " << i;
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
    std::cout << "No scalar kernel supported for qhl_hypot_af\n";
    return 0;
#endif
}
