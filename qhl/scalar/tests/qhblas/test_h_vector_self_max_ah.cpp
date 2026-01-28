/**
 * GoogleTest Migration Notes for test_vector_max_ah.c:
 * ---------------------------------------------------
 * Original logic tested qhblas_h_vector_self_max_ah with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive case (valid array, compare against reference max)
 *   - Typical flow (randomized input ranges)
 *   - Boundary checks (INT16_MIN / INT16_MAX ranges)
 *
 * Original macros/logic and replacements:
 *   - INIT_INPUT_INT16   -> InitInputInt16() helper in SetUp()
 *   - TEST_INVALID_INPUT_A1 -> Explicit EXPECT_EQ checks in InvalidInputs test
 *   - TEST_INPUT_SCALAR_INT16 -> Explicit call + reference comparison in Accuracy tests
 *   - generate_ref_output -> GenerateReferenceMax() static helper
 *   - Loops over sizes   -> Direct use of constant ARR_LEN (can be parameterized later)
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <climits>
#include "qhmath.h"
#include "qhblas.h"

static const size_t ARR_LEN = 128;   // typical length used by the original test suite

/* -------------------------------------------------------------------------- *
 * Helper structures and data
 * -------------------------------------------------------------------------- */
struct RangeI16 { int16_t lo; int16_t hi; };
static const RangeI16 ranges0[] = {
    { INT16_MIN, static_cast<int16_t>(-1000) },
    { static_cast<int16_t>(-1000), static_cast<int16_t>(-100) },
    { static_cast<int16_t>(-100),  static_cast<int16_t>(100) },
    { static_cast<int16_t>(100),   static_cast<int16_t>(1000) },
    { static_cast<int16_t>(1000),  INT16_MAX }
};

/* -------------------------------------------------------------------------- *
 * Test fixture
 * -------------------------------------------------------------------------- */
class HVectorSelfMaxAhTest : public ::testing::Test {
protected:
    int16_a8_t input_arr[ARR_LEN];
    int16_t    output;

    void SetUp() override {
        std::srand(12345);               // deterministic seed for reproducibility
        InitInputInt16(input_arr, ARR_LEN);
    }

    // Fill the array with values spread across the defined ranges.
    void InitInputInt16(int16_a8_t* arr, size_t len) {
        const size_t seg_cnt = sizeof(ranges0) / sizeof(ranges0[0]);
        const size_t seg_len = (len / seg_cnt) ? (len / seg_cnt) : 1;
        for (size_t i = 0; i < len; ++i) {
            size_t seg = std::min(i / seg_len, seg_cnt - 1);
            int16_t lo = ranges0[seg].lo;
            int16_t hi = ranges0[seg].hi;
            // random value in [lo, hi]
            int32_t range = static_cast<int32_t>(hi) - static_cast<int32_t>(lo);
            int16_t val = static_cast<int16_t>(lo + (std::rand() % (range + 1)));
            arr[i] = val;
        }
    }

    // Reference implementation: maximum element of the first `size` entries.
    static int16_t GenerateReferenceMax(const int16_a8_t* arr, uint32_t size) {
        int16_t max = arr[0];
        for (uint32_t i = 0; i < size; ++i) {
            if (arr[i] > max) max = arr[i];
        }
        return max;
    }
};

/* -------------------------------------------------------------------------- *
 * Invalid‑input tests (mirroring TEST_INVALID_INPUT_A1)
 * -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMaxAhTest, InvalidInputsExplicit) {
    // Helper lambda to call the function and capture the return code.
    auto call = [&](int16_a8_t* in, int16_t* out, uint32_t sz) {
        return qhblas_h_vector_self_max_ah(in, out, sz);
    };

    // 1) size == 0 (valid pointers)
    EXPECT_EQ(call(input_arr, &output, 0), -1);

    // 2) nullptr output pointer, valid size
    EXPECT_EQ(call(input_arr, nullptr, static_cast<uint32_t>(ARR_LEN)), -1);

    // 3) nullptr output pointer, size == 0
    EXPECT_EQ(call(input_arr, nullptr, 0), -1);

    // 4) nullptr input pointer, valid output pointer
    EXPECT_EQ(call(nullptr, &output, static_cast<uint32_t>(ARR_LEN)), -1);

    // 5) nullptr input pointer, size == 0
    EXPECT_EQ(call(nullptr, &output, 0), -1);

    // 6) both pointers nullptr, valid size
    EXPECT_EQ(call(nullptr, nullptr, static_cast<uint32_t>(ARR_LEN)), -1);

    // 7) both pointers nullptr, size == 0
    EXPECT_EQ(call(nullptr, nullptr, 0), -1);

    // 8) Valid case – should succeed (return 0)
    EXPECT_EQ(call(input_arr, &output, static_cast<uint32_t>(ARR_LEN)), 0);
}

/* -------------------------------------------------------------------------- *
 * Accuracy test with the default seed
 * -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMaxAhTest, AccuracyFullLength) {
    ASSERT_EQ(qhblas_h_vector_self_max_ah(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    int16_t ref = GenerateReferenceMax(input_arr,
                                        static_cast<uint32_t>(ARR_LEN));
    EXPECT_EQ(output, ref);
}

/* -------------------------------------------------------------------------- *
 * Randomized reseed test to exercise different data distribution
 * -------------------------------------------------------------------------- */
TEST_F(HVectorSelfMaxAhTest, RandomizedReseededAccuracy) {
    std::srand(54321);                     // new seed
    InitInputInt16(input_arr, ARR_LEN);    // re‑populate with new random values

    ASSERT_EQ(qhblas_h_vector_self_max_ah(input_arr, &output,
                                          static_cast<uint32_t>(ARR_LEN)), 0);
    int16_t ref = GenerateReferenceMax(input_arr,
                                        static_cast<uint32_t>(ARR_LEN));
    EXPECT_EQ(output, ref);
}

/* -------------------------------------------------------------------------- *
 * Main entry point (optional – omit if linking with gtest_main)
 * -------------------------------------------------------------------------- */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}