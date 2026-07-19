/**=============================================================================
@file
    test_sqrt_aqf32.cpp

@brief
    Relative-percent test for qhmath_hvx_sqrt_aqf32 (vector) function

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
#include "qhmath_hvx_cvt.h"
#endif

static int32_t qhl_sqrt_aqf32(qf32_t *input, qf32_t *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhmath_hvx_sqrt_aqf32(input, output, size);
#else
    return 0;
#endif
}

#define ARR_LEN 256
#define REL_TOLERANCE_PERCENT 0.001f

static const float ranges[][2] = {
    { 1e-38f, 1e-30f }, { 1e-30f, 1e-25f }, { 1e-25f, 1e-20f }, { 1e-20f, 1e-15f },
    { 1e-15f, 1e-10f }, { 1e-10f, 1e-5f  }, { 1e-5f,  1e-1f  }, { 1e-1f,  1e0f   },
    { 1e0f,   1e1f   }, { 1e1f,   1e2f   }, { 1e2f,   1e5f   }, { 1e5f,   1e10f  },
    { 1e10f,  1e15f  }, { 1e15f,  1e20f  }, { 1e20f,  1e25f  }, { 1e25f,  1e30f  },
    { 1e30f,  1e35f  }, { 1e35f,  2.55e38f }, { 1.0f,   1000.0f }, { 0.001f, 1.0f }
};

static qf32_t input_arr[ARR_LEN];
static qf32_t output[ARR_LEN];
static float  ref_output[ARR_LEN];

#if RUN_ON_HVX == 1
static float seed_float[ARR_LEN];
#endif

static void fill_random_input(float *arr, size_t len)
{
    const size_t num_ranges = sizeof(ranges) / sizeof(ranges[0]);
    for (size_t i = 0; i < len; ++i) {
        const float lo = ranges[i % num_ranges][0];
        const float hi = ranges[i % num_ranges][1];
        arr[i] = lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
    }
}

TEST(SqrtAqf32Test, InvalidInputs)
{
    EXPECT_EQ(qhl_sqrt_aqf32(input_arr, output, 0),       -1);
    EXPECT_EQ(qhl_sqrt_aqf32(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_sqrt_aqf32(nullptr,   output,  ARR_LEN), -1);
    EXPECT_EQ(qhl_sqrt_aqf32(nullptr,   nullptr, 0),       -1);
}

TEST(SqrtAqf32Test, ValidInputs)
{
    srand(12345);

#if RUN_ON_HVX == 1
    fill_random_input(seed_float, ARR_LEN);
    qhmath_hvx_aqf32_convert_asf(seed_float, input_arr, ARR_LEN);
    for (uint32_t i = 0; i < ARR_LEN; ++i)
        ref_output[i] = sqrtf(seed_float[i]);
#endif

    EXPECT_EQ(qhl_sqrt_aqf32(input_arr, output, ARR_LEN), 0);

#if RUN_ON_HVX == 1
    float got_float[ARR_LEN];
    qhmath_hvx_asf_convert_aqf32(output, got_float, ARR_LEN);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        float ref = ref_output[i];
        float got = got_float[i];
        if (!std::isfinite(ref) || !std::isfinite(got)) {
            EXPECT_EQ(std::isfinite(ref), std::isfinite(got)) << "Mismatch at index " << i;
            continue;
        }
        float err_percent = (ref != 0.0f) ? fabsf((ref - got) / ref) * 100.0f
                                           : fabsf(got) * 100.0f;
        EXPECT_LE(err_percent, REL_TOLERANCE_PERCENT) << "Mismatch at index " << i;
    }
#endif
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if RUN_ON_HVX == 1
  #if __HEXAGON_ARCH__ >= 68 && __HEXAGON_ARCH__ < 79
    return RUN_ALL_TESTS();
  #else
    std::cout << "HVX qf32 not supported for this architecture\n";
    return 0;
  #endif
#else
    std::cout << "No scalar kernel supported for qhl_sqrt_aqf32\n";
    return 0;
#endif
}
