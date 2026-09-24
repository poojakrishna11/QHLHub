/**=============================================================================
@file
    test_cexp_acf.cpp

@brief
    Accuracy test for qhcomplex_hvx_cexp_acf (vector) and
                qhcomplex_cexp_acf (scalar) function

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#include <gtest/gtest.h>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstddef>
#include <cstdlib>
extern "C" {
#if RUN_ON_HVX != 1
#include "qhcomplex.h"
#else
#include "qhcomplex_hvx.h"
#endif
}
#ifdef complex
#undef complex
#endif
#ifdef I
#undef I
#endif
#ifdef _Complex_I
#undef _Complex_I
#endif
#include "qhl_common.h"

#ifndef ARR_LEN
#define ARR_LEN 100
#endif

static int32_t qhl_cexp_acf(_Complex float *input, _Complex float *output, uint32_t size) {
#if (RUN_ON_HVX == 1)
    return qhcomplex_hvx_cexp_acf(input, output, size);
#else
    return qhcomplex_cexp_acf(input, output, size);
#endif
}

#if (RUN_ON_HVX == 1)
static _Complex float input[ARR_LEN] __attribute__((aligned(128)));
static _Complex float output[ARR_LEN] __attribute__((aligned(128)));
#else
static _Complex float input[ARR_LEN];
static _Complex float output[ARR_LEN];
#endif
static _Complex float ref[ARR_LEN];

#if (RUN_ON_HVX != 1)
// Special floating point values exercised only by the scalar build, since the
// HVX polynomial approximation isn't expected to handle these exactly.
static const _Complex float spec_value[] = {
    (_Complex float){0.0f, 0.0f},
    (_Complex float){-0.0f, -0.0f},
    (_Complex float){INFINITY, 0.0f},
    (_Complex float){-INFINITY, 0.0f},
    (_Complex float){0.0f, INFINITY},
    (_Complex float){NAN, 0.0f},
    (_Complex float){0.0f, NAN}
};

static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);
#endif

static void fill_input(_Complex float *arr, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++) {
        float real = (float)(i % 20) / 10.0f - 1.0f;
        float imag = (float)(i % 30) / 15.0f - 1.0f;
        arr[i] = (_Complex float){real, imag};
    }

#if (RUN_ON_HVX != 1)
    for (size_t i = 0; i < NUM_SPEC_VALUE && i < length; i++) {
        arr[i] = spec_value[i];
    }
#endif
}

static void generate_ref_output(const _Complex float *in, _Complex float *out, uint32_t length)
{
    for (uint32_t i = 0; i < length; i++) {
        std::complex<float> r = std::exp(std::complex<float>(__real__ in[i], __imag__ in[i]));
        out[i] = (_Complex float){r.real(), r.imag()};
    }
}

TEST(QhcomplexCexpAcf, InvalidInputs)
{
    EXPECT_EQ(qhl_cexp_acf(nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhl_cexp_acf(input, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_cexp_acf(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhl_cexp_acf(input, output, 0), -1);
    EXPECT_EQ(qhl_cexp_acf(nullptr, output, 0), -1);
    EXPECT_EQ(qhl_cexp_acf(input, nullptr, 0), -1);
    EXPECT_EQ(qhl_cexp_acf(nullptr, nullptr, 0), -1);
}

TEST(QhcomplexCexpAcf, ValidInputs)
{
    fill_input(input, ARR_LEN);
    generate_ref_output(input, ref, ARR_LEN);

    EXPECT_EQ(qhl_cexp_acf(input, output, ARR_LEN), 0);

    for (uint32_t i = 0; i < ARR_LEN; i++) {
        float dut_real = __real__ output[i];
        float dut_imag = __imag__ output[i];
        float ref_real = __real__ ref[i];
        float ref_imag = __imag__ ref[i];

        if (std::isnan(ref_real) || std::isnan(ref_imag)) {
            continue;
        }

        if (std::isinf(ref_real) || std::isinf(ref_imag)) {
            continue;
        }

        float real_diff = std::fabs(dut_real - ref_real);
        float imag_diff = std::fabs(dut_imag - ref_imag);
        float ref_mag = std::sqrt(ref_real * ref_real + ref_imag * ref_imag);
        float rel_error = std::sqrt(real_diff * real_diff + imag_diff * imag_diff) / (ref_mag + 1e-10f);

        // Tolerance: 1% relative error, matching the source kernel's documented
        // max relative error of 0.33% for the polynomial approximation.
        EXPECT_LE(rel_error, 0.01f)
            << "Index " << i
            << " Input (" << __real__ input[i] << ", " << __imag__ input[i] << ")"
            << " dut=(" << dut_real << ", " << dut_imag << ")"
            << " ref=(" << ref_real << ", " << ref_imag << ")";
    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#if (RUN_ON_HVX == 1)
  #if __HEXAGON_ARCH__ >= 68
    return RUN_ALL_TESTS();
  #else
    std::cout << "HVX complex not supported for this architecture\n";
    return 0;
  #endif
#else
    return RUN_ALL_TESTS();
#endif
}
