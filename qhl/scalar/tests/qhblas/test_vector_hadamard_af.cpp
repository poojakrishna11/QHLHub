/**
 * GoogleTest Migration Notes for test_vector_hadamard_af.c:
 * ---------------------------------------------------------
 * Original logic tested qhblas_vector_hadamard_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges/equivalence)
 *   - Boundary checks (special float values)
 *
 * Original macros/logic and replacements:
 *   - TEST_INIT_SPEC_VAL   -> FillSpecValues() helper (cycles through special values)
 *   - INIT_INPUT_FLOAT_INDEX -> InitInputFloat() helper (random values within ranges)
 *   - TEST_INVALID_INPUT_A2 -> Explicit EXPECT_EQ checks for each invalid case
 *   - TEST_INPUT_AF2       -> Valid case wrapped in ASSERT/EXPECT checks
 *   - generate_ref_output -> GenerateReference() inline helper
 *   - Parameter loops       -> Hand‑written test cases (invalid + two accuracy tests)
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>        // for INFINITY, NAN
#include "qhmath.h"
#include "qhblas.h"

static const size_t ARR_LEN = 128;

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
class VectorHadamardAfTest : public ::testing::Test {
protected:
    float_a8_t input_arr1[ARR_LEN];
    float_a8_t input_arr2[ARR_LEN];
    float_a8_t output[ARR_LEN];
    float_a8_t ref_output[ARR_LEN];

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        FillSpecValues(input_arr1, ARR_LEN);
        FillSpecValues(input_arr2, ARR_LEN);
        InitInputFloat(input_arr1, ARR_LEN);
        InitInputFloat(input_arr2, ARR_LEN);
    }

    /* Fill each element with a cycling special value (0, -0, -inf, inf, NaN) */
    void FillSpecValues(float_a8_t* arr, size_t len) {
        for (size_t i = 0; i < len; ++i) {
            arr[i] = spec_value[i % NUM_SPEC_VALUE];
        }
    }

    /* Populate array with random floats inside the defined ranges */
    void InitInputFloat(float_a8_t* arr, size_t len) {
        const size_t seg_len = (len / RANGE_CNT0) ? (len / RANGE_CNT0) : 1;
        for (size_t i = 0; i < len; ++i) {
            size_t seg = std::min(i / seg_len, RANGE_CNT0 - 1);
            float lo = ranges0[seg].lo;
            float hi = ranges0[seg].hi;
            float rnd = lo + (hi - lo) *
                (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX));
            arr[i] = rnd;
        }
    }

    /* Reference Hadamard (element‑wise) product */
    void GenerateReference(uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ref_output[i] = input_arr1[i] * input_arr2[i];
        }
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input test                                                          */
TEST_F(VectorHadamardAfTest, InvalidInputs) {
    // size = 0
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, input_arr2, output, 0), -1);

    // nullptr output
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, input_arr2, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, input_arr2, nullptr, 0), -1);

    // nullptr second input
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, nullptr, output, 0), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(input_arr1, nullptr, nullptr, 0), -1);

    // nullptr first input
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, input_arr2, output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, input_arr2, output, 0), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, input_arr2, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, input_arr2, nullptr, 0), -1);

    // both inputs nullptr
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, nullptr, output, 0), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_hadamard_af(nullptr, nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test – full length                                                 */
TEST_F(VectorHadamardAfTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_vector_hadamard_af(input_arr1, input_arr2, output,
                                        static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReference(static_cast<uint32_t>(ARR_LEN));
    for (size_t i = 0; i < ARR_LEN; ++i) {
        // Use EXPECT_NEAR to tolerate floating‑point rounding
        EXPECT_NEAR(output[i], ref_output[i], 1e-6f) << "Mismatch at index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Accuracy test – reseeded random data                                        */
TEST_F(VectorHadamardAfTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // different deterministic seed
    InitInputFloat(input_arr1, ARR_LEN);
    InitInputFloat(input_arr2, ARR_LEN);

    ASSERT_EQ(qhblas_vector_hadamard_af(input_arr1, input_arr2, output,
                                        static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReference(static_cast<uint32_t>(ARR_LEN));
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_NEAR(output[i], ref_output[i], 1e-6f) << "Mismatch at index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Main entry point (optional – omit if linking with gtest_main)               */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}