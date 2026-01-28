/**
 * GoogleTest Migration Notes for test_vector_norm_af.c:
 * ----------------------------------------------------
 * Original logic tested qhblas_f_vector_norm_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, non‑zero size)
 *   - Typical flow (random ranges across the array)
 *   - Boundary checks (size == 0, null pointers)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_FLOAT   -> InitInputFloat() helper in SetUp()
 *   - TEST_INVALID_INPUT_A1 -> explicit EXPECT_EQ checks
 *   - TEST_INPUT_SCALAR_FLOAT -> call to qhblas_f_vector_norm_af and EXPECT_NEAR against GenerateReference()
 *   - generate_ref_output -> GenerateReferenceNorm() static method
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "qhmath.h"
#include "qhblas.h"

/* -------------------------------------------------------------------------- */
/* Configuration (mirrors what the original test harness expects)            */
static const size_t ARR_LEN = 128;          // same as ARR_LEN macro in qhblas_test.h

struct RangeF { float lo; float hi; };
static const RangeF ranges0[] = {
    { -1.0f,   -0.001f },
    { -0.001f, -0.0f   },
    {  0.0f,    0.001f },
    {  0.001f,  1.0f   }
};

/* -------------------------------------------------------------------------- */
/* Helper utilities                                                          */
static void InitInputFloat(float* arr, size_t len) {
    const size_t seg_cnt = sizeof(ranges0) / sizeof(ranges0[0]);
    const size_t seg_len = (len / seg_cnt) ? (len / seg_cnt) : 1;

    for (size_t i = 0; i < len; ++i) {
        size_t seg = std::min(i / seg_len, seg_cnt - 1);
        float lo = ranges0[seg].lo;
        float hi = ranges0[seg].hi;
        float rnd = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
        arr[i] = lo + (hi - lo) * rnd;
    }
}

/* Reference implementation – identical to the original generate_ref_output */
static float GenerateReferenceNorm(const float* arr, uint32_t size) {
    float acc = 0.0f;
    for (uint32_t i = 0; i < size; ++i) {
        acc += arr[i] * arr[i];
    }
    return qhmath_sqrt_f(acc);
}

/* -------------------------------------------------------------------------- */
/* Test fixture                                                               */
class VectorNormAfTest : public ::testing::Test {
protected:
    float input_arr[ARR_LEN];
    float output;   // scalar result from the BLAS call

    void SetUp() override {
        std::srand(12345);          // deterministic seed for reproducibility
        InitInputFloat(input_arr, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests                                                         */
TEST_F(VectorNormAfTest, InvalidInputs) {
    // size == 0
    EXPECT_EQ(qhblas_f_vector_norm_af(input_arr, &output, 0), -1);

    // nullptr output pointer
    EXPECT_EQ(qhblas_f_vector_norm_af(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_f_vector_norm_af(input_arr, nullptr, 0), -1);

    // nullptr input pointer
    EXPECT_EQ(qhblas_f_vector_norm_af(nullptr, &output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_f_vector_norm_af(nullptr, &output, 0), -1);

    // both pointers nullptr
    EXPECT_EQ(qhblas_f_vector_norm_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_f_vector_norm_af(nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test – normal (valid) case                                        */
TEST_F(VectorNormAfTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_f_vector_norm_af(input_arr, &output,
                                      static_cast<uint32_t>(ARR_LEN)), 0);

    float ref = GenerateReferenceNorm(input_arr,
                                      static_cast<uint32_t>(ARR_LEN));
    EXPECT_NEAR(output, ref, 1e-6f);
}

/* -------------------------------------------------------------------------- */
/* Randomized reseed – ensure function works with different data              */
TEST_F(VectorNormAfTest, RandomizedReseededAccuracy) {
    std::srand(54321);                 // change seed
    InitInputFloat(input_arr, ARR_LEN);

    ASSERT_EQ(qhblas_f_vector_norm_af(input_arr, &output,
                                      static_cast<uint32_t>(ARR_LEN)), 0);

    float ref = GenerateReferenceNorm(input_arr,
                                      static_cast<uint32_t>(ARR_LEN));
    EXPECT_NEAR(output, ref, 1e-6f);
}

/* -------------------------------------------------------------------------- */
/* Stand‑alone main (optional – omit if linking with gtest_main)               */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}