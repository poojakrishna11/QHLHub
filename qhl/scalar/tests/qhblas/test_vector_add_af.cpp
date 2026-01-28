/**
 * GoogleTest Migration Notes for test_vector_add_af.c:
 * ----------------------------------------------------
 * Original logic tested qhblas_vector_add_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges/equivalence)
 *   - Boundary checks (special floating‑point values)
 *
 * Original macros/logic and replacements:
 *   - TEST_INIT_SPEC_VAL      -> InitSpecValues() helper (fills array with special values)
 *   - INIT_INPUT_FLOAT_INDEX -> InitInputFloat() helper (fills array with random values in ranges)
 *   - TEST_INVALID_INPUT_A2  -> Explicit EXPECT_EQ checks for each invalid combination
 *   - TEST_INPUT_AF2          -> Compute reference output and compare with EXPECT_NEAR
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "qhmath.h"
#undef isnan
#undef isinf
#undef signbit
#include "qhblas.h"

#ifndef ARR_LEN
#define ARR_LEN 128
#endif
 

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
struct RangeF { float lo; float hi; };
static const RangeF ranges0[] = {
    { -1.0f,   -0.001f },
    { -0.001f, -0.0f   },
    {  0.0f,    0.001f },
    {  0.001f,  1.0f   }
};

static const float spec_value[] = { 0.0f, -0.0f, -INFINITY, INFINITY, NAN };
static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);
static const size_t RANGE_CNT0    = sizeof(ranges0) / sizeof(ranges0[0]);

/* -------------------------------------------------------------------------- */
/* Test fixture                                                               */
class VectorAddAfTest : public ::testing::Test {
protected:
    float_a8_t input_arr1[ARR_LEN];
    float_a8_t input_arr2[ARR_LEN];
    float_a8_t output[ARR_LEN];
    float_a8_t ref_output[ARR_LEN];

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        InitSpecValues(input_arr1);
        InitSpecValues(input_arr2);
        InitInputFloat(input_arr1);
        InitInputFloat(input_arr2);
    }

    /* Fill the whole array with a mixture of normal random values and the
       special floating‑point values defined in spec_value[]. */
    void InitSpecValues(float_a8_t* arr) {
        for (size_t i = 0; i < ARR_LEN; ++i) {
            // Every 20th element gets a special value (wrap around if needed)
            if (i % 20 == 0) {
                arr[i] = spec_value[(i / 20) % NUM_SPEC_VALUE];
            } else {
                arr[i] = 0.0f; // placeholder, will be overwritten by InitInputFloat
            }
        }
    }

    /* Populate array with random floats inside the defined ranges. */
    void InitInputFloat(float_a8_t* arr) {
        const size_t seg_len = (ARR_LEN / RANGE_CNT0) ? (ARR_LEN / RANGE_CNT0) : 1;
        for (size_t i = 0; i < ARR_LEN; ++i) {
            size_t seg = std::min(i / seg_len, RANGE_CNT0 - 1);
            float lo = ranges0[seg].lo;
            float hi = ranges0[seg].hi;
            float rnd = lo + (hi - lo) *
                (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX));
            // Preserve any special value already placed by InitSpecValues
            if (!std::isnan(arr[i]) && !std::isinf(arr[i])) {
                arr[i] = rnd;
            }
        }
    }

    /* Compute reference output: element‑wise addition. */
    void GenerateReferenceOutput(uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ref_output[i] = input_arr1[i] + input_arr2[i];
        }
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input test                                                          */
TEST_F(VectorAddAfTest, InvalidInputs) {
    // Helper lambda to call the function and check the return code.
    auto call = [&](float_a8_t* a, float_a8_t* b,
                    float_a8_t* out, uint32_t sz) -> int {
        return qhblas_vector_add_af(a, b, out, sz);
    };

    // All combinations taken from the original test_data array.
    EXPECT_EQ(call(input_arr1, input_arr2, output, 0),          -1);
    EXPECT_EQ(call(input_arr1, input_arr2, nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(input_arr1, input_arr2, nullptr, 0),       -1);
    EXPECT_EQ(call(input_arr1, nullptr,   output, ARR_LEN), -1);
    EXPECT_EQ(call(input_arr1, nullptr,   output, 0),       -1);
    EXPECT_EQ(call(input_arr1, nullptr,   nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(input_arr1, nullptr,   nullptr, 0),       -1);
    EXPECT_EQ(call(nullptr,   input_arr2, output, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr,   input_arr2, output, 0),       -1);
    EXPECT_EQ(call(nullptr,   input_arr2, nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr,   input_arr2, nullptr, 0),       -1);
    EXPECT_EQ(call(nullptr,   nullptr,   output, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr,   nullptr,   output, 0),       -1);
    EXPECT_EQ(call(nullptr,   nullptr,   nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr,   nullptr,   nullptr, 0),       -1);

    // Valid case – should succeed and produce correct output.
    ASSERT_EQ(call(input_arr1, input_arr2, output, static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReferenceOutput(static_cast<uint32_t>(ARR_LEN));
    for (size_t i = 0; i < ARR_LEN; ++i) {
        // Use a small tolerance to accommodate floating‑point rounding.
        // EXPECT_NEAR(output[i], ref_output[i], 1e-6f) << "Mismatch at index " << i;
        float out  = output[i];
        float ref  = ref_output[i];

        if (std::isnan(ref)) {
            // Both should be NaN
            EXPECT_TRUE(std::isnan(out)) << "Expected NaN at index " << i
                                        << " but got " << out;
        } else if (std::isinf(ref)) {
            // Both should be the same infinity sign
            EXPECT_TRUE(std::isinf(out)) << "Expected Inf at index " << i
                                        << " but got " << out;
            // Optional: also check sign
            if (std::isinf(out)) {
                EXPECT_EQ(std::signbit(ref), std::signbit(out))
                    << "Infinity sign mismatch at index " << i;
            }
        } else {
            EXPECT_NEAR(out, ref, 1e-6f) << "Mismatch at index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Accuracy test for full length                                               */
TEST_F(VectorAddAfTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_vector_add_af(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReferenceOutput(static_cast<uint32_t>(ARR_LEN));
    for (size_t i = 0; i < ARR_LEN; ++i) {
        // EXPECT_NEAR(output[i], ref_output[i], 1e-6f) << "Mismatch at index " << i;
        float out  = output[i];
        float ref  = ref_output[i];

        if (std::isnan(ref)) {
            // Both should be NaN
            EXPECT_TRUE(std::isnan(out)) << "Expected NaN at index " << i
                                        << " but got " << out;
        } else if (std::isinf(ref)) {
            // Both should be the same infinity sign
            EXPECT_TRUE(std::isinf(out)) << "Expected Inf at index " << i
                                        << " but got " << out;
            // Optional: also check sign
            if (std::isinf(out)) {
                EXPECT_EQ(std::signbit(ref), std::signbit(out))
                    << "Infinity sign mismatch at index " << i;
            }
        } else {
            EXPECT_NEAR(out, ref, 1e-6f) << "Mismatch at index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Randomized reseed test – checks that different seeds still give correct   */
/* results.                                                                    */
TEST_F(VectorAddAfTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // new deterministic seed
    InitInputFloat(input_arr1);
    InitInputFloat(input_arr2);
    // (spec values remain untouched – they are still part of the arrays)

    ASSERT_EQ(qhblas_vector_add_af(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReferenceOutput(static_cast<uint32_t>(ARR_LEN));
    for (size_t i = 0; i < ARR_LEN; ++i) {
        float out  = output[i];
        float ref  = ref_output[i];

        if (std::isnan(ref)) {
            EXPECT_TRUE(std::isnan(out)) << "Expected NaN at index " << i << " but got " << out;
        } else if (std::isinf(ref)) {
            EXPECT_TRUE(std::isinf(out)) << "Expected Inf at index " << i << " but got " << out;
            if (std::isinf(out)) {
                EXPECT_EQ(std::signbit(ref), std::signbit(out))
                    << "Infinity sign mismatch at index " << i;
            }
        } else {
            EXPECT_NEAR(out, ref, 1e-6f) << "Mismatch at index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Main entry point – can be omitted if linked with gtest_main                */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}