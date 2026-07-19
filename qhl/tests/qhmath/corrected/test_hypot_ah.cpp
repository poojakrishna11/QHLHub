/**=============================================================================
@file
    test_hypot_ah.cpp

@brief
    Fixed-point (Q15/Q14) test for qhmath_hvx_hypot_ah (vector) function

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

static int32_t qhl_hypot_ah(int16_t *input_a, int16_t *input_b, int16_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_hypot_ah(input_a, input_b, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define SCALE_Q15 32768.0f
#define SCALE_Q14 16384.0f
#define TOLERANCE 408

static int16_t input_a[ARR_LEN];
static int16_t input_b[ARR_LEN];
static int16_t output[ARR_LEN];
static int16_t ref_output[ARR_LEN];

static void fill_random_input(int16_t *arr, size_t len)
{
    int k = -16384;
    for (size_t i = 0; i < len; ++i) {
        arr[i] = static_cast<int16_t>(k);
        k += 128;
        if (k >= 16384) k = -16384;
    }
}

static void generate_ref_output(uint32_t size)
{
    for (uint32_t i = 0; i < size; ++i) {
        float a_q15 = input_a[i] / SCALE_Q15;
        float b_q15 = input_b[i] / SCALE_Q15;
        float h = sqrtf(a_q15 * a_q15 + b_q15 * b_q15);
        ref_output[i] = static_cast<int16_t>(h * SCALE_Q14);
    }
}

TEST(HypotAhTest, InvalidInputs)
{
    EXPECT_EQ(qhl_hypot_ah(input_a, input_b, output, 0),       -1);
    EXPECT_EQ(qhl_hypot_ah(input_a, input_b, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_hypot_ah(nullptr,  input_b, output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_hypot_ah(input_a,  nullptr, output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_hypot_ah(nullptr,  nullptr, nullptr, 0),       -1);
}

TEST(HypotAhTest, ValidInputs)
{
    srand(12345);
    fill_random_input(input_a, ARR_LEN);
    fill_random_input(input_b, ARR_LEN);
    generate_ref_output(ARR_LEN);

    EXPECT_EQ(qhl_hypot_ah(input_a, input_b, output, ARR_LEN), 0);

    for (size_t i = 0; i < ARR_LEN; ++i) {
        int32_t diff = std::abs(static_cast<int32_t>(output[i]) - static_cast<int32_t>(ref_output[i]));
        EXPECT_LE(diff, TOLERANCE) << "Mismatch at index " << i;
    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
    return RUN_ALL_TESTS();
#else
    std::cout << "No scalar kernel supported for qhl_hypot_ah\n";
    return 0;
#endif
}
