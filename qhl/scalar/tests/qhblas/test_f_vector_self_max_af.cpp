/**
 * GoogleTest Migration Notes for test_vector_max_af.c:
 * ----------------------------------------------------
 * This version migrates the legacy accuracy test for
 *   qhblas_f_vector_self_max_af
 * preserving coverage of:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, non‑zero size)
 *   - Typical flow (randomized data across defined ranges)
 *   - Boundary checks (size == 0, null pointers)
 *
 * Replacements performed:
 *   - INIT_INPUT_FLOAT   -> InitInputFloat() helper in SetUp()
 *   - TEST_INVALID_INPUT_A1 -> explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_SCALAR_FLOAT -> explicit call + reference generation + EXPECT_NEAR
 *   - generate_ref_output -> GenerateReferenceMax() static helper
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include "qhmath.h"
#include "qhblas.h"

static const size_t ARR_LEN = 128;

/* Range definition used to fill the input array with diverse values */
struct RangeF { float lo; float hi; };
static const RangeF ranges0[] = {
    { -1.0f,   -0.001f },
    { -0.001f, -0.0f   },
    {  0.0f,    0.001f },
    {  0.001f,  1.0f   }
};

class VectorMaxAfTest : public ::testing::Test {
protected:
    float input_arr[ARR_LEN];
    float output;   // scalar result from the kernel

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        InitInputFloat(input_arr, ARR_LEN);
    }

    /* Fill an array with random floats drawn from the defined ranges */
    void InitInputFloat(float* arr, size_t len) {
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

    /* Reference implementation: maximum value in the first 'size' elements */
    static float GenerateReferenceMax(const float* arr, uint32_t size) {
        float max_val = arr[0];
        for (uint32_t i = 0; i < size; ++i) {
            if (arr[i] > max_val) max_val = arr[i];
        }
        return max_val;
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid input tests – mirrors the legacy test_invalid_f1 table               */
TEST_F(VectorMaxAfTest, InvalidInputsExplicit) {
    /* 1. size == 0 */
    EXPECT_EQ(qhblas_f_vector_self_max_af(input_arr, &output, 0), -1);

    /* 2. output pointer NULL */
    EXPECT_EQ(qhblas_f_vector_self_max_af(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_f_vector_self_max_af(input_arr, nullptr, 0), -1);

    /* 3. input pointer NULL */
    EXPECT_EQ(qhblas_f_vector_self_max_af(nullptr, &output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_f_vector_self_max_af(nullptr, &output, 0), -1);
    EXPECT_EQ(qhblas_f_vector_self_max_af(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_f_vector_self_max_af(nullptr, nullptr, 0), -1);

    /* 4. Valid case – should succeed */
    output = 0.0f;
    ASSERT_EQ(qhblas_f_vector_self_max_af(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    float ref = GenerateReferenceMax(input_arr,
                                      static_cast<uint32_t>(ARR_LEN));
    EXPECT_NEAR(output, ref, 1e-6f);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test with the default deterministic seed */
TEST_F(VectorMaxAfTest, AccuracyFullLength) {
    output = 0.0f;
    ASSERT_EQ(qhblas_f_vector_self_max_af(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    float ref = GenerateReferenceMax(input_arr,
                                      static_cast<uint32_t>(ARR_LEN));
    EXPECT_NEAR(output, ref, 1e-6f);
}

/* -------------------------------------------------------------------------- */
/* Randomized test – reseed and re‑initialize inputs to verify robustness */
TEST_F(VectorMaxAfTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // different seed
    InitInputFloat(input_arr, ARR_LEN);    // refill with new random data

    output = 0.0f;
    ASSERT_EQ(qhblas_f_vector_self_max_af(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    float ref = GenerateReferenceMax(input_arr,
                                      static_cast<uint32_t>(ARR_LEN));
    EXPECT_NEAR(output, ref, 1e-6f);
}

/* -------------------------------------------------------------------------- */
/* Main entry point – required only when not linking against gtest_main */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}