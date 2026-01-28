/**
 * GoogleTest Migration Notes for test_vector_add_ah.c:
 * ----------------------------------------------------
 * Original logic tested qhblas_vector_add_ah with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges/equivalence)
 *   - Boundary checks (int16 saturation)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_INT16   -> InitInputInt16() helper in SetUp()
 *   - TEST_INVALID_INPUT_A2 -> Explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_AH2    -> Explicit accuracy test in AccuracyFullLength
 *   - generate_ref_output -> GenerateReferenceOutput() static helper
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "qhmath.h"
#include "qhblas.h"

/* -------------------------------------------------------------------------- */
/* Constants & Types (mirroring original test environment)                  */
static const size_t ARR_LEN = 128;          // assumed length used by original tests

struct RangeU16 {
    int16_t lo;
    int16_t hi;
};

static const RangeU16 ranges0[] = {
    { INT16_MIN, static_cast<int16_t>(-100) },
    { static_cast<int16_t>(-100), static_cast<int16_t>(100) },
    { static_cast<int16_t>(100), INT16_MAX }
};

/* -------------------------------------------------------------------------- */
/* Helper functions                                                          */
static void InitInputInt16(int16_a8_t* arr, size_t len) {
    const size_t seg_cnt = sizeof(ranges0) / sizeof(ranges0[0]);
    const size_t seg_len = (len / seg_cnt) ? (len / seg_cnt) : 1;

    for (size_t i = 0; i < len; ++i) {
        size_t seg = std::min(i / seg_len, seg_cnt - 1);
        int16_t lo = ranges0[seg].lo;
        int16_t hi = ranges0[seg].hi;
        int32_t range = static_cast<int32_t>(hi) - static_cast<int32_t>(lo);
        int16_t val = static_cast<int16_t>(lo + (std::rand() % (range + 1)));
        arr[i] = val;
    }
}

/* Reference implementation with saturation to int16 limits */
static void GenerateReferenceOutput(const int16_a8_t* a,
                                    const int16_a8_t* b,
                                    int16_a8_t* ref,
                                    uint32_t size) {
    for (uint32_t i = 0; i < size; ++i) {
        int32_t sum = static_cast<int32_t>(a[i]) + static_cast<int32_t>(b[i]);
        if (sum > 32767) sum = 32767;
        else if (sum < -32768) sum = -32768;
        ref[i] = static_cast<int16_t>(sum);
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixture                                                               */
class VectorAddAhTest : public ::testing::Test {
protected:
    int16_a8_t input_arr1[ARR_LEN];
    int16_a8_t input_arr2[ARR_LEN];
    int16_a8_t output[ARR_LEN];
    int16_a8_t ref_output[ARR_LEN];

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        InitInputInt16(input_arr1, ARR_LEN);
        InitInputInt16(input_arr2, ARR_LEN);
        std::memset(output, 0, sizeof(output));
        std::memset(ref_output, 0, sizeof(ref_output));
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid input tests                                                         */
TEST_F(VectorAddAhTest, InvalidInputs) {
    // size == 0
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, input_arr2, output, 0), -1);
    // output == nullptr
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, input_arr2, nullptr, ARR_LEN), -1);
    // size == 0 && output == nullptr
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, input_arr2, nullptr, 0), -1);
    // a == nullptr
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, input_arr2, output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, input_arr2, output, 0), -1);
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, input_arr2, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, input_arr2, nullptr, 0), -1);
    // b == nullptr
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, nullptr, output, 0), -1);
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_add_ah(input_arr1, nullptr, nullptr, 0), -1);
    // both a and b nullptr
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, nullptr, output, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, nullptr, output, 0), -1);
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(qhblas_vector_add_ah(nullptr, nullptr, nullptr, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test for a full‑length valid call                                 */
TEST_F(VectorAddAhTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_vector_add_ah(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);

    GenerateReferenceOutput(input_arr1, input_arr2, ref_output,
                            static_cast<uint32_t>(ARR_LEN));

    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], ref_output[i]) << "Mismatch at index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Randomized reseed test to verify stability with different data            */
TEST_F(VectorAddAhTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // different seed
    InitInputInt16(input_arr1, ARR_LEN);
    InitInputInt16(input_arr2, ARR_LEN);
    std::memset(output, 0, sizeof(output));

    ASSERT_EQ(qhblas_vector_add_ah(input_arr1, input_arr2, output,
                                   static_cast<uint32_t>(ARR_LEN)), 0);

    GenerateReferenceOutput(input_arr1, input_arr2, ref_output,
                            static_cast<uint32_t>(ARR_LEN));

    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], ref_output[i]) << "Mismatch at index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Main entry point (optional – omit if linking with gtest_main)              */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}