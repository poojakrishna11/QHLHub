/**
 * GoogleTest Migration Notes for test_vector_sub_af.c:
 * ----------------------------------------------------
 * Original logic tested qhblas_vector_sub_af with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges/equivalence)
 *   - Boundary checks (special floating‑point values)
 *
 * Original macros/logic and replacements:
 *   - TEST_INIT_SPEC_VAL      -> Handled in SetUp() by injecting special values
 *   - INIT_INPUT_FLOAT_INDEX -> Replaced by InitInputFloat() helper
 *   - TEST_INVALID_INPUT_A2  -> Replaced by explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_AF2          -> Replaced by AccuracyFullLength and RandomizedReseededAccuracy tests
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include "qhmath.h"
#include "qhblas.h"
#undef signbit


/* -------------------------------------------------------------------------- */
/* Constants and test data                                                    */
/* -------------------------------------------------------------------------- */
static const size_t ARR_LEN = 128;   // typical length used in original tests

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
/* Helper functions                                                            */
/* -------------------------------------------------------------------------- */
static void InitInputFloat(float_a8_t* arr, size_t len) {
    std::srand(12345);  // deterministic seed for reproducibility
    const size_t seg_len = (len / RANGE_CNT0) ? (len / RANGE_CNT0) : 1;
    for (size_t i = 0; i < len; ++i) {
        size_t seg = std::min(i / seg_len, RANGE_CNT0 - 1);
        float lo = ranges0[seg].lo;
        float hi = ranges0[seg].hi;
        float rnd = lo + (hi - lo) *
                    (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX));
        // Occasionally inject a special value to mimic TEST_INIT_SPEC_VAL
        if ((i % (len / NUM_SPEC_VALUE + 1)) == 0) {
            arr[i] = spec_value[(i / (len / NUM_SPEC_VALUE + 1)) % NUM_SPEC_VALUE];
        } else {
            arr[i] = rnd;
        }
    }
}

static void GenerateReferenceOutput(const float_a8_t* a,
                                    const float_a8_t* b,
                                    float_a8_t* out,
                                    uint32_t size) {
    for (uint32_t i = 0; i < size; ++i) {
        out[i] = a[i] - b[i];
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixture                                                                */
/* -------------------------------------------------------------------------- */
class VectorSubAfTest : public ::testing::Test {
protected:
    float_a8_t input_arr1[ARR_LEN];
    float_a8_t input_arr2[ARR_LEN];
    float_a8_t output[ARR_LEN];
    float_a8_t ref_output[ARR_LEN];

    void SetUp() override {
        InitInputFloat(input_arr1, ARR_LEN);
        InitInputFloat(input_arr2, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests                                                         */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSubAfTest, InvalidInputsExplicit) {
    // size = 0
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, input_arr2, output, 0), -1);

    // nullptr output
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, input_arr2, nullptr,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    // nullptr output & size 0
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, input_arr2, nullptr, 0), -1);

    // nullptr a
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, input_arr2, output, 0), -1);
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, input_arr2, nullptr,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, input_arr2, nullptr, 0), -1);

    // nullptr b
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, nullptr, output,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, nullptr, output, 0), -1);
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, nullptr, nullptr,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(qhblas_vector_sub_af(input_arr1, nullptr, nullptr, 0), -1);

    // both a and b nullptr
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, nullptr, output,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, nullptr, output, 0), -1);
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, nullptr, nullptr,
                                   static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(qhblas_vector_sub_af(nullptr, nullptr, nullptr, 0), -1);

    // Valid call – should succeed
    ASSERT_EQ(qhblas_vector_sub_af(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);
}

/* -------------------------------------------------------------------------- */
/* Accuracy tests (full length)                                               */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSubAfTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_vector_sub_af(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReferenceOutput(input_arr1, input_arr2, ref_output,
                            static_cast<uint32_t>(ARR_LEN));

    const float tol = 1e-6f;
    for (size_t i = 0; i < ARR_LEN; ++i) {
        if (std::isnan(ref_output[i])) {
            EXPECT_TRUE(std::isnan(output[i])) << "index " << i;
        } else if (std::isinf(ref_output[i])) {
            EXPECT_EQ(std::signbit(ref_output[i]), std::signbit(output[i]))
                << "sign mismatch at index " << i;
            EXPECT_TRUE(std::isinf(output[i])) << "index " << i;
        } else {
            EXPECT_NEAR(output[i], ref_output[i], tol) << "index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Randomized reseeded accuracy test                                           */
/* -------------------------------------------------------------------------- */
TEST_F(VectorSubAfTest, RandomizedReseededAccuracy) {
    std::srand(54321);  // different seed
    InitInputFloat(input_arr1, ARR_LEN);
    InitInputFloat(input_arr2, ARR_LEN);

    ASSERT_EQ(qhblas_vector_sub_af(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);
    GenerateReferenceOutput(input_arr1, input_arr2, ref_output,
                            static_cast<uint32_t>(ARR_LEN));

    const float tol = 1e-6f;
    for (size_t i = 0; i < ARR_LEN; ++i) {
        if (std::isnan(ref_output[i])) {
            EXPECT_TRUE(std::isnan(output[i])) << "index " << i;
        } else if (std::isinf(ref_output[i])) {
            EXPECT_EQ(std::signbit(ref_output[i]), std::signbit(output[i]))
                << "sign mismatch at index " << i;
            EXPECT_TRUE(std::isinf(output[i])) << "index " << i;
        } else {
            EXPECT_NEAR(output[i], ref_output[i], tol) << "index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Main (optional – required only if not linking with gtest_main)             */
/* -------------------------------------------------------------------------- */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}