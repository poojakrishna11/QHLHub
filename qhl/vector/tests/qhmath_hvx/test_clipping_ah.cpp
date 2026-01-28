
/**
 * GoogleTest Migration Notes for test_clipping_ah.c:
 * --------------------------------------------------
 * Original logic tested qhmath_hvx_clipping_ah with:
 * - Positive cases (valid arrays)
 * - Typical flow (random ranges/equivalence)
 * - Boundary checks (low_level/high_level clipping)
 *
 * Original macros/logic and replacements:
 * - INIT_INPUT_INT16(...) -> FillInputArray() helper
 * - generate_ref_output -> GenerateReference() helper
 * - Loop over vector lengths (1 … ARR_LEN) -> TEST_F that iterates the same range
 * - Manual pass/fail counters -> GTest EXPECT_* assertions
 */
#include <gtest/gtest.h>
#include <cstdint>
#include <cstring>
#include <random>

#include "qhmath_hvx.h"

namespace {

constexpr size_t ARR_LEN = 256; // local, self-contained definition

struct range_int16_t {
    int16_t low;
    int16_t high;
};

static const range_int16_t ranges0[] = {
    { INT16_MIN, -100 },
    { -100,       100 },
    {  100,   INT16_MAX }
};

static const int16_t low_level  = -1010;
static const int16_t high_level =  1010;

class ClippingAHTest : public ::testing::Test {
protected:
    int16_t input_arr[ARR_LEN];
    int16_t output[ARR_LEN];
    int16_t ref_output[ARR_LEN];

    // Deterministic RNG for reproducibility (fixed seed).
    std::mt19937 rng{12345};

    void FillInputArray() {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(sizeof(ranges0) / sizeof(ranges0[0]) - 1));
        for (size_t i = 0; i < ARR_LEN; ++i) {
            const range_int16_t& r = ranges0[dist(rng)];
            std::uniform_int_distribution<int> val_dist(r.low, r.high);
            input_arr[i] = static_cast<int16_t>(val_dist(rng));
        }
    }

    void GenerateReference(size_t size) {
        for (size_t i = 0; i < size; ++i) {
            int16_t val = input_arr[i];
            if (val < low_level)      val = low_level;
            else if (val > high_level) val = high_level;
            ref_output[i] = val;
        }
    }

    void SetUp() override {
        FillInputArray();
    }
};

TEST_F(ClippingAHTest, MatchesReferenceForAllLengths) {
    GenerateReference(ARR_LEN);
    for (size_t len = 1; len <= ARR_LEN; ++len) {
        std::memset(output, 0, sizeof(output));
        qhmath_hvx_clipping_ah(input_arr, output, static_cast<uint32_t>(len), low_level, high_level);
        for (size_t i = 0; i < len; ++i) {
            EXPECT_EQ(output[i], ref_output[i])
                << "Mismatch at index " << i << " for length " << len
                << " (input=" << input_arr[i] << ")";
        }
    }
}

TEST_F(ClippingAHTest, ClipsBelowLowLevel) {
    for (size_t i = 0; i < ARR_LEN; ++i) {
        input_arr[i]    = static_cast<int16_t>(low_level - static_cast<int16_t>(i + 1));
        ref_output[i]   = low_level;
    }
    qhmath_hvx_clipping_ah(input_arr, output, ARR_LEN, low_level, high_level);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], low_level) << "Element " << i << " not clipped to low_level";
    }
}

TEST_F(ClippingAHTest, ClipsAboveHighLevel) {
    for (size_t i = 0; i < ARR_LEN; ++i) {
        input_arr[i]    = static_cast<int16_t>(high_level + static_cast<int16_t>(i + 1));
        ref_output[i]   = high_level;
    }
    qhmath_hvx_clipping_ah(input_arr, output, ARR_LEN, low_level, high_level);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], high_level) << "Element " << i << " not clipped to high_level";
    }
}

// Zero-length should not modify output.
TEST_F(ClippingAHTest, ZeroLengthDoesNotModifyOutput) {
    std::memset(output, 0xAA, sizeof(output)); // sentinel pattern
    qhmath_hvx_clipping_ah(input_arr, output, 0, low_level, high_level);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_EQ(output[i], static_cast<int16_t>(0xAAAA)) << "Output modified at index " << i;
    }
}

} // namespace


int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    // Optional: custom initialization here
    return RUN_ALL_TESTS();
}
