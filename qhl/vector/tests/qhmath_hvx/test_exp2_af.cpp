
/**
 * GoogleTest Migration Notes for test_exp2_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_hvx_exp2_af with:
 * - Invalid inputs (NULL pointers, zero size)
 * - Positive cases (valid arrays)
 * - Typical flow (vector lengths from 1 .. ARR_LEN)
 * - Boundary checks (length = 0, length = ARR_LEN)
 *
 * Replacements:
 * - Deterministic GenerateRandomInput()
 * - Legacy invalid macro -> explicit invalid matrix (ADSP-safe)
 * - Reference via exp2f
 * - std::fill + GTest assertions
 */

#if __HEXAGON_ARCH__ >= 68

#include <gtest/gtest.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <random>
#include <algorithm>

#include "qhmath_hvx.h"
#include "qhblas_test.h"  // provides ARR_LEN and range_float_t

// Fallback for array size when compiling under -std=c++14
#ifndef ARRAY_SIZE
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
#endif

namespace {

// Ranges (match your project's typedef layout: lo/hi)
static const range_float_t ranges0[] = {
    { -10.0f, -5.0f },
    {  -5.0f,  0.0f },
    {   0.0f,  5.0f },
    {   5.0f, 10.0f },
};

// Buffers
static float input_arr[ARR_LEN];
static float ref_output[ARR_LEN];
static float output[ARR_LEN];

// Invalid matrix (mirrors original intent)
struct TestInvalid {
    float*   input_arr;
    float*   output;
    uint32_t length;
    int32_t  expect_res;
};

static const TestInvalid test_data[] = {
    { input_arr, output,        0, -1 },
    { input_arr, nullptr, ARR_LEN, -1 },
    { input_arr, nullptr,       0, -1 },
    { nullptr,   output,  ARR_LEN, -1 },
    { nullptr,   output,        0, -1 },
    { nullptr,   nullptr, ARR_LEN, -1 },
    { nullptr,   nullptr,       0, -1 },
    { input_arr, output,  ARR_LEN,  0 } // valid case
};

static constexpr float kTolerance = 1.0f;

// Deterministic input generation
static void GenerateRandomInput() {
    std::mt19937 rng(12345);  // deterministic seed
    std::uniform_int_distribution<std::size_t> pick(0, ARRAY_SIZE(ranges0) - 1);
    for (std::size_t i = 0; i < ARR_LEN; ++i) {
        const range_float_t& r = ranges0[pick(rng)];
        std::uniform_real_distribution<float> dist(r.lo, r.hi);
        input_arr[i] = dist(rng);
    }
}

static void GenerateReferenceOutput(std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        ref_output[i] = std::exp2f(input_arr[i]);
    }
}

class Exp2AfTest : public ::testing::Test {
protected:
    void SetUp() override {
        GenerateRandomInput();
    }
};

} // namespace

// Invalid inputs (ADSP-safe):
// On ADSP, calling the kernel with nonzero length and nullptr may crash if the
// implementation touches pointers before length checks. If your run defines
// RUN_ON_ADSP, we only exercise nullptr cases with len==0 here.
TEST_F(Exp2AfTest, InvalidInputs) {
    for (const auto& ti : test_data) {
#if defined(RUN_ON_ADSP)
        if ((ti.input_arr == nullptr || ti.output == nullptr) && ti.length != 0) {
            continue; // skip risky invalid-pointer cases on ADSP
        }
#endif
        if (ti.expect_res == 0) continue; // valid case handled separately

        int32_t ret = qhmath_hvx_exp2_af(ti.input_arr, ti.output, ti.length);
        EXPECT_EQ(ret, ti.expect_res)
            << "Failed for input_arr=" << static_cast<const void*>(ti.input_arr)
            << " output=" << static_cast<const void*>(ti.output)
            << " length=" << ti.length;
    }
}

TEST_F(Exp2AfTest, ValidOutputsWithinTolerance) {
    const TestInvalid& valid = test_data[ARRAY_SIZE(test_data) - 1];
    ASSERT_NE(valid.input_arr, nullptr);
    ASSERT_NE(valid.output, nullptr);
    ASSERT_GT(valid.length, 0u);

    GenerateReferenceOutput(ARR_LEN);

    for (std::size_t len = 1; len <= valid.length; ++len) {
        std::fill(std::begin(output), std::end(output), 0.0f);

        int32_t ret = qhmath_hvx_exp2_af(valid.input_arr, valid.output,
                                         static_cast<uint32_t>(len));
        EXPECT_EQ(ret, 0) << "Function returned error for length " << len;

        for (std::size_t i = 0; i < len; ++i) {
            EXPECT_NEAR(valid.output[i], ref_output[i], kTolerance)
                << "Mismatch at index " << i
                << " (len=" << len << ", input=" << valid.input_arr[i] << ")";
        }
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

#else
int main() { return 0; }
#endif
