/**
 * GoogleTest Migration (patched) for test_vector_min_ah.c:
 * ------------------------------------------------------------
 * This version migrates the legacy C accuracy test for
 * qhblas_h_vector_self_min_ah into GoogleTest.
 *
 * Coverage retained:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, full length)
 *   - Typical flow (randomized data, reseeded)
 *   - Boundary checks (min across full range)
 *
 * Macro replacements:
 *   - INIT_INPUT_INT16   -> InitInputInt16() helper in SetUp()
 *   - TEST_INVALID_INPUT_A1 -> explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_SCALAR_INT16 -> explicit call + reference comparison in Accuracy tests
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "qhmath.h"
#include "qhblas.h"

/* -------------------------------------------------------------------------- */
/* Constants and helper types (mirroring the original test)                  */
static const size_t ARR_LEN = 128;   // typical length used in qhblas_test.h

struct RangeU16 {
    int16_t lo;
    int16_t hi;
};

static const RangeU16 ranges0[] = {
    {  INT16_MIN, -1000      },
    { -1000,      -100       },
    { -100,        100       },
    {  100,        1000      },
    {  1000,       INT16_MAX }
};

/* -------------------------------------------------------------------------- */
/* Test fixture */
class VectorMinAhTest : public ::testing::Test {
protected:
    int16_a8_t input_arr[ARR_LEN];
    int16_t   output;   // scalar result from the kernel

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        InitInputInt16(input_arr, ARR_LEN);
    }

    /* Fill an int16_a8_t array with random values spread across the defined ranges */
    void InitInputInt16(int16_a8_t* arr, size_t len) {
        const size_t seg_cnt = sizeof(ranges0) / sizeof(ranges0[0]);
        const size_t seg_len = (len / seg_cnt) ? (len / seg_cnt) : 1;
        for (size_t i = 0; i < len; ++i) {
            size_t seg = std::min(i / seg_len, seg_cnt - 1);
            int16_t lo = ranges0[seg].lo;
            int16_t hi = ranges0[seg].hi;
            int32_t range = static_cast<int32_t>(hi) - static_cast<int32_t>(lo);
            int16_t val = static_cast<int16_t>(lo + (range * std::rand() / RAND_MAX));
            arr[i] = val;
        }
    }

    /* Reference implementation: compute the minimum element of the first `size` entries */
    static int16_t GenerateReferenceMin(const int16_a8_t* arr, uint32_t size) {
        int16_t min_val = arr[0];
        for (uint32_t i = 0; i < size; ++i) {
            if (arr[i] < min_val) min_val = arr[i];
        }
        return min_val;
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid input tests – mirrors TEST_INVALID_INPUT_A1 */
TEST_F(VectorMinAhTest, InvalidInputs) {
    // Helper lambda to call the kernel and capture return value
    auto call = [&](int16_a8_t* in, int16_t* out, uint32_t sz) {
        return qhblas_h_vector_self_min_ah(in, out, sz);
    };

    // Expected error return is -1 for all invalid combos
    EXPECT_EQ(call(input_arr, &output, 0), -1);
    EXPECT_EQ(call(input_arr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(input_arr, nullptr, 0), -1);
    EXPECT_EQ(call(nullptr, &output, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr, &output, 0), -1);
    EXPECT_EQ(call(nullptr, nullptr, ARR_LEN), -1);
    EXPECT_EQ(call(nullptr, nullptr, 0), -1);

    // Valid case – should succeed (return 0)
    EXPECT_EQ(call(input_arr, &output, static_cast<uint32_t>(ARR_LEN)), 0);
}

/* -------------------------------------------------------------------------- */
/* Accuracy test with the default seeded data */
TEST_F(VectorMinAhTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_h_vector_self_min_ah(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    int16_t ref = GenerateReferenceMin(input_arr, static_cast<uint32_t>(ARR_LEN));
    EXPECT_EQ(output, ref);
}

/* -------------------------------------------------------------------------- */
/* Randomized reseed test to exercise different data distributions */
TEST_F(VectorMinAhTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // new seed
    InitInputInt16(input_arr, ARR_LEN);    // re‑populate array

    ASSERT_EQ(qhblas_h_vector_self_min_ah(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    int16_t ref = GenerateReferenceMin(input_arr, static_cast<uint32_t>(ARR_LEN));
    EXPECT_EQ(output, ref);
}

/* -------------------------------------------------------------------------- */
/* Main entry point – omit if linking against gtest_main */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}