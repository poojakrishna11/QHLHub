/**
 * GoogleTest Wrapper (corrected) for test_atan_af.c
 * --------------------------------------------------
 * This file corrects the function signature usage for qhmath_atan_af.
 * Per the original C test, qhmath_atan_af takes THREE parameters:
 *   (const float* input, float* output, uint32_t length) -> int32_t
 * and returns 0 on success, -1 on invalid parameters. (see test_atan_af.c) 
 *
 * The previous wrapper you shared used FOUR parameters mistakenly. This
 * wrapper restores the correct 3-parameter calls and preserves original
 * coverage: invalid parameter matrix, special values, range-based accuracy,
 * and random/boundary tests, using scalar qhmath_atan_f as the reference.
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include "qhmath.h"

#ifndef ARR_LEN
#define ARR_LEN 128  // use 128 by default; override if your harness defines ARR_LEN
#endif

struct Range { float lo; float hi; };
static const Range ranges[] = {
    {-9.0f, -1.178f},
    {-0.392699f, 0.392699f},
    {-1.178f, -0.392699f},
    { 0.392699f, 1.178f},
    { 1.178f, 9.0f}
};
static const size_t RANGE_CNT = sizeof(ranges) / sizeof(ranges[0]);
static const float spec_values[] = {0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN};
static const size_t NUM_SPEC = sizeof(spec_values) / sizeof(spec_values[0]);

class AtanAfTest : public ::testing::Test {
protected:
    float input[ARR_LEN];
    float output[ARR_LEN];
    float reference[ARR_LEN];

    void SetUp() override {
        std::srand(12345);
        // Default sweep around near-zero range
        fillRanges(input, ARR_LEN);
    }

public:
    static void fillRanges(float* arr, uint32_t len) {
        for (uint32_t i = 0; i < len; ++i) {
            const Range& r = ranges[i % RANGE_CNT];
            float t = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
            arr[i] = r.lo + t * (r.hi - r.lo);
        }
    }

    static void genRef(const float* in, float* ref, uint32_t len) {
        for (uint32_t i = 0; i < len; ++i) {
            // Prefer library scalar reference if available
            #ifdef qhmath_atan_f
            ref[i] = qhmath_atan_f(in[i]);
            #else
            ref[i] = std::atan(in[i]);
            #endif
        }
    }
};

// ---------------- Invalid parameter matrix (explicit, 7 invalid + 1 valid) ----------------
TEST(AtanAfTestSuite, InvalidInputsExplicit) {
    float in_buf[ARR_LEN];
    float out_buf[ARR_LEN];
    AtanAfTest::fillRanges(in_buf, ARR_LEN);

    // 1) length = 0
    EXPECT_EQ(qhmath_atan_af(in_buf, out_buf, 0), -1);

    // 2) output = nullptr, len valid
    EXPECT_EQ(qhmath_atan_af(in_buf, nullptr, ARR_LEN), -1);

    // 3) output = nullptr, len = 0
    EXPECT_EQ(qhmath_atan_af(in_buf, nullptr, 0), -1);

    // 4) input = nullptr, len valid
    EXPECT_EQ(qhmath_atan_af(nullptr, out_buf, ARR_LEN), -1);

    // 5) input = nullptr, len = 0
    EXPECT_EQ(qhmath_atan_af(nullptr, out_buf, 0), -1);

    // 6) input = nullptr, output = nullptr, len valid
    EXPECT_EQ(qhmath_atan_af(nullptr, nullptr, ARR_LEN), -1);

    // 7) input = nullptr, output = nullptr, len = 0
    EXPECT_EQ(qhmath_atan_af(nullptr, nullptr, 0), -1);

    // 8) Valid case
    float out_ok[ARR_LEN];
    EXPECT_EQ(qhmath_atan_af(in_buf, out_ok, ARR_LEN), 0);
}

// ---------------- Special values at head of buffer ----------------
TEST_F(AtanAfTest, SpecialValues) {
    for (size_t i = 0; i < NUM_SPEC && i < ARR_LEN; ++i) {
        input[i] = spec_values[i];
    }
    if (NUM_SPEC < ARR_LEN) {
        fillRanges(input + NUM_SPEC, ARR_LEN - NUM_SPEC);
    }
    genRef(input, reference, ARR_LEN);
    ASSERT_EQ(qhmath_atan_af(input, output, ARR_LEN), 0);

    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        float expv = reference[i];
        if (std::isnan(expv)) {
            EXPECT_TRUE(std::isnan(output[i])) << "index " << i;
        } else {
            EXPECT_FLOAT_EQ(output[i], expv) << "index " << i;
            if (expv == 0.0f) {
                EXPECT_EQ(std::signbit(output[i]), std::signbit(expv)) << "index " << i << " zero sign mismatch";
            }
        }
    }
}

// ---------------- Range-based accuracy (iterate each defined interval) ----------------
TEST_F(AtanAfTest, RangeAccuracy) {
    for (const auto& r : ranges) {
        for (uint32_t i = 0; i < ARR_LEN; ++i) {
            float t = static_cast<float>(i) / static_cast<float>(ARR_LEN - 1);
            input[i] = r.lo + t * (r.hi - r.lo);
        }
        genRef(input, reference, ARR_LEN);
        ASSERT_EQ(qhmath_atan_af(input, output, ARR_LEN), 0);
        for (uint32_t i = 0; i < ARR_LEN; ++i) {
            float expv = reference[i];
            if (std::isnan(expv)) {
                EXPECT_TRUE(std::isnan(output[i])) << "index " << i;
            } else {
                EXPECT_FLOAT_EQ(output[i], expv) << "index " << i;
            }
        }
    }
}

// ---------------- Random wide range ----------------
TEST_F(AtanAfTest, RandomWideRange) {
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        float r = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
        input[i] = -10.0f + 20.0f * r; // [-10, 10]
    }
    genRef(input, reference, ARR_LEN);
    ASSERT_EQ(qhmath_atan_af(input, output, ARR_LEN), 0);
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_FLOAT_EQ(output[i], reference[i]) << "index " << i;
    }
}

// ---------------- Boundary cases around 0 and large magnitudes ----------------
TEST_F(AtanAfTest, BoundaryCases) {
    float in2[] = { -1e10f, -1000.0f, -1.0f, -1e-6f, 0.0f, 1e-6f, 1.0f, 1000.0f, 1e10f };
    float out2[sizeof(in2)/sizeof(in2[0])];
    float ref2[sizeof(in2)/sizeof(in2[0])];
    genRef(in2, ref2, static_cast<uint32_t>(sizeof(in2)/sizeof(in2[0])));
    ASSERT_EQ(qhmath_atan_af(in2, out2, static_cast<uint32_t>(sizeof(in2)/sizeof(in2[0]))), 0);
    for (size_t i = 0; i < sizeof(in2)/sizeof(in2[0]); ++i) {
        EXPECT_FLOAT_EQ(out2[i], ref2[i]) << "index " << i;
    }
}

// Note: Remove this main() if you link against gtest_main to avoid duplicate symbol errors.
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
