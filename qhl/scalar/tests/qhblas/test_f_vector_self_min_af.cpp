/**
 * GoogleTest Migration Notes for test_vector_min_af.c:
 * ----------------------------------------------------
 * Original logic tested qhblas_f_vector_self_min_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, valid output pointer)
 *   - Typical flow (randomized input values across several ranges)
 *   - Boundary checks (size = 0, null pointers)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_FLOAT   -> InitInputFloat() helper in SetUp()
 *   - TEST_INVALID_INPUT_A1 -> Explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_SCALAR_FLOAT -> Explicit call + reference generation + EXPECT_FLOAT_EQ
 *   - generate_ref_output -> GenerateReferenceMin() static helper
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "qhmath.h"
#include "qhblas.h"

static const size_t ARR_LEN = 128;   // same as the original test suite

struct RangeF { float lo; float hi; };
static const RangeF ranges0[] = {
    { -1.0f,   -0.001f },
    { -0.001f, -0.0f   },
    {  0.0f,    0.001f },
    {  0.001f,  1.0f   }
};

class VectorSelfMinAfTest : public ::testing::Test {
protected:
    float_a8_t input_arr[ARR_LEN];
    float     output;   // scalar result from the kernel

    // Fill `arr` with random floats spread over the defined ranges.
    void InitInputFloat(float_a8_t* arr, size_t len) {
        const size_t seg_cnt = sizeof(ranges0) / sizeof(ranges0[0]);
        const size_t seg_len = (len / seg_cnt) ? (len / seg_cnt) : 1;
        for (size_t i = 0; i < len; ++i) {
            size_t seg = std::min(i / seg_len, seg_cnt - 1);
            float lo = ranges0[seg].lo;
            float hi = ranges0[seg].hi;
            float rnd = lo + (hi - lo) *
                (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX));
            arr[i] = rnd;
        }
    }

    // Reference implementation: minimum of the first `size` elements.
    static float GenerateReferenceMin(const float_a8_t* arr, uint32_t size) {
        float min_val = arr[0];
        for (uint32_t i = 0; i < size; ++i) {
            if (arr[i] < min_val) min_val = arr[i];
        }
        return min_val;
    }

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        InitInputFloat(input_arr, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests – mirrors TEST_INVALID_INPUT_A1 macro                 */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSelfMinAfTest, InvalidInputs) {
    // Helper lambda to avoid repetition
    auto call = [&](float_a8_t* in, float* out, uint32_t sz) {
        return qhblas_f_vector_self_min_af(in, out, sz);
    };

    // size = 0
    EXPECT_EQ(call(input_arr, &output, 0), -1);

    // output pointer null
    EXPECT_EQ(call(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(input_arr, nullptr, 0), -1);

    // input pointer null
    EXPECT_EQ(call(nullptr, &output, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr, &output, 0), -1);
    EXPECT_EQ(call(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr, nullptr, 0), -1);

    // Valid case – should succeed (return 0)
    EXPECT_EQ(call(input_arr, &output, static_cast<uint32_t>(ARR_LEN)), 0);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test – mirrors TEST_INPUT_SCALAR_FLOAT macro                      */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSelfMinAfTest, AccuracyFullLength) {
    // Execute kernel
    ASSERT_EQ(qhblas_f_vector_self_min_af(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);

    // Compute reference result
    float ref = GenerateReferenceMin(input_arr,
                                     static_cast<uint32_t>(ARR_LEN));

    // Compare with a tight tolerance (float equality is acceptable here)
    EXPECT_FLOAT_EQ(output, ref);
}

/* -------------------------------------------------------------------------- */
/* Randomized reseed test – ensures robustness with different data patterns   */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSelfMinAfTest, RandomizedReseededAccuracy) {
    std::srand(54321);                 // different seed
    InitInputFloat(input_arr, ARR_LEN);

    ASSERT_EQ(qhblas_f_vector_self_min_af(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);

    float ref = GenerateReferenceMin(input_arr,
                                     static_cast<uint32_t>(ARR_LEN));
    EXPECT_FLOAT_EQ(output, ref);
}

/* -------------------------------------------------------------------------- */
/* Main entry point – required only when not linking against gtest_main      */
/* -------------------------------------------------------------------------- */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}