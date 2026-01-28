/**
 * GoogleTest Migration Notes for test_vector_sub_ah.c:
 * ---------------------------------------------------
 * Original logic tested qhblas_vector_sub_ah with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges/equivalence)
 *   - Boundary checks (saturation)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_INT16   -> InitInputInt16() helper in SetUp()
 *   - TEST_INVALID_INPUT_A2 -> Explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_AH2     -> Explicit call + element‑wise EXPECT_EQ in Accuracy test
 *   - generate_ref_output -> GenerateReference() static method
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <climits>
#include <algorithm>
#include "qhmath.h"
#include "qhblas.h"

/* -------------------------------------------------------------------------- */
/* Constants (ARR_LEN is defined in the original test harness; we choose a   */
/* reasonable default for the migrated test).                                 */
static const size_t ARR_LEN = 128;

/* -------------------------------------------------------------------------- */
/* Helper structures mirroring the original test data definitions.            */
struct RangeI16 {
    int16_t lo;
    int16_t hi;
};

static const RangeI16 ranges0[] = {
    { INT16_MIN, static_cast<int16_t>(-100) },
    { -100,      100                     },
    { 100,       INT16_MAX               }
};

/* -------------------------------------------------------------------------- */
/* Test fixture.                                                             */
class VectorSubAhTest : public ::testing::Test {
protected:
    int16_a8_t input_arr1[ARR_LEN];
    int16_a8_t input_arr2[ARR_LEN];
    int16_a8_t output[ARR_LEN];
    int16_a8_t ref_output[ARR_LEN];

    /* Fill an array with random values drawn from the defined ranges. */
    void InitInputInt16(int16_a8_t* arr, size_t len) {
        const size_t seg_cnt = sizeof(ranges0) / sizeof(ranges0[0]);
        const size_t seg_len = (len / seg_cnt) ? (len / seg_cnt) : 1;
        for (size_t i = 0; i < len; ++i) {
            size_t seg = std::min(i / seg_len, seg_cnt - 1);
            int16_t lo = ranges0[seg].lo;
            int16_t hi = ranges0[seg].hi;
            int32_t range = static_cast<int32_t>(hi) - static_cast<int32_t>(lo);
            int16_t val = static_cast<int16_t>(lo + (range * std::rand()) / RAND_MAX);
            arr[i] = val;
        }
    }

    /* Reference implementation with saturation to int16 limits. */
    void GenerateReference(uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            int32_t diff = static_cast<int32_t>(input_arr1[i]) -
                           static_cast<int32_t>(input_arr2[i]);
            if (diff > 32767) diff = 32767;
            if (diff < -32768) diff = -32768;
            ref_output[i] = static_cast<int16_t>(diff);
        }
    }

    void SetUp() override {
        std::srand(12345);               // deterministic seed
        InitInputInt16(input_arr1, ARR_LEN);
        InitInputInt16(input_arr2, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input test – mirrors TEST_INVALID_INPUT_A2 macro.                  */
TEST_F(VectorSubAhTest, InvalidInputs) {
    // Helper lambda to avoid repetition
    auto call = [&](int16_a8_t* a, int16_a8_t* b,
                    int16_a8_t* out, uint32_t sz) -> int {
        return qhblas_vector_sub_ah(a, b, out, sz);
    };

    // size == 0
    EXPECT_EQ(call(input_arr1, input_arr2, output, 0), -1);

    // output == nullptr
    EXPECT_EQ(call(input_arr1, input_arr2, nullptr, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(input_arr1, input_arr2, nullptr, 0), -1);

    // b == nullptr
    EXPECT_EQ(call(input_arr1, nullptr, output, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(input_arr1, nullptr, output, 0), -1);
    EXPECT_EQ(call(input_arr1, nullptr, nullptr, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(input_arr1, nullptr, nullptr, 0), -1);

    // a == nullptr
    EXPECT_EQ(call(nullptr, input_arr2, output, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(nullptr, input_arr2, output, 0), -1);
    EXPECT_EQ(call(nullptr, input_arr2, nullptr, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(nullptr, input_arr2, nullptr, 0), -1);

    // both a and b nullptr
    EXPECT_EQ(call(nullptr, nullptr, output, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(nullptr, nullptr, output, 0), -1);
    EXPECT_EQ(call(nullptr, nullptr, nullptr, static_cast<uint32_t>(ARR_LEN)), -1);
    EXPECT_EQ(call(nullptr, nullptr, nullptr, 0), -1);

    // Valid case – should succeed
    EXPECT_EQ(call(input_arr1, input_arr2, output, static_cast<uint32_t>(ARR_LEN)), 0);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test – mirrors TEST_INPUT_AH2 macro.                              */
TEST_F(VectorSubAhTest, AccuracyFullLength) {
    // Compute reference result
    GenerateReference(static_cast<uint32_t>(ARR_LEN));

    // Run the function under test
    ASSERT_EQ(qhblas_vector_sub_ah(input_arr1, input_arr2, output,
                                  static_cast<uint32_t>(ARR_LEN)), 0);

    // Compare each element
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], ref_output[i]) << "Mismatch at index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Randomized reseed test – ensures robustness across different seeds.       */
TEST_F(VectorSubAhTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // different deterministic seed
    InitInputInt16(input_arr1, ARR_LEN);
    InitInputInt16(input_arr2, ARR_LEN);

    GenerateReference(static_cast<uint32_t>(ARR_LEN));

    ASSERT_EQ(qhblas_vector_sub_ah(input_arr1, input_arr2, output,
                                  static_cast<uint32_t>(ARR_LEN)), 0);

    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], ref_output[i]) << "Mismatch at index " << i;
    }
}

/* -------------------------------------------------------------------------- */
/* Main entry point – omit if linking with gtest_main.                         */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}