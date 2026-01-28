/**
 * GoogleTest Migration Notes for test_floor_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_floor_af (array floor) with:
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges)
 *   - Boundary checks (special values: 0, -0, +/-INF, NaN)
 *
 * Original macros/logic and replacements:
 *   - TEST_AF3_INIT_SPEC_VAL   -> initSpecialValues()
 *   - TEST_AF3_INIT_INPUT      -> fillRandom()
 *   - TEST_GEN_REF_AF3         -> generateReference()
 *   - TEST_EXEC_PARAM_AF3      -> direct call to qhmath_floor_af and EXPECT_EQ on return code
 *   - TEST_EXEC_ACC_AF3        -> element‑wise EXPECT_FLOAT_EQ / EXPECT_NEAR checks
 */

#include <gtest/gtest.h>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include "qhmath.h"

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper data structures and constants                                        */
/* -------------------------------------------------------------------------- */

struct Range {
    float lo;
    float hi;
};

static const Range kRanges[] = {
    { -std::numeric_limits<float>::max(), -4194304.0f },
    { -4194304.0f, -1024.0f },
    { -1024.0f, -1.0f },
    { -1.0f, -0.25f },
    { 0.25f, 1.0f },
    { 1.0f, 1024.0f },
    { 1024.0f, 4194304.0f },
    { 4194304.0f, std::numeric_limits<float>::max() }
};

static const size_t kRangeCount = sizeof(kRanges) / sizeof(kRanges[0]);

static const float kSpecValues[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};

static const size_t kSpecCount = sizeof(kSpecValues) / sizeof(kSpecValues[0]);

/* -------------------------------------------------------------------------- */
/* Helper functions                                                            */
/* -------------------------------------------------------------------------- */

// Fill an array with pseudo‑random values taken from the defined ranges.
static void fillRandom(float *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const Range &r = kRanges[i % kRangeCount];
        float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

// Overwrite the first kSpecCount elements with the special values.
static void initSpecialValues(float *arr) {
    for (size_t i = 0; i < kSpecCount; ++i) {
        arr[i] = kSpecValues[i];
    }
}

// Generate reference output using the scalar floor function.
static void generateReference(const float *in, float *ref, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        // qhmath_floor_f is the scalar version; if unavailable, fall back to std::floor.
        #if defined(qhmath_floor_f)
            ref[i] = qhmath_floor_f(in[i]);
        #else
            ref[i] = std::floor(in[i]);
        #endif
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixtures                                                               */
/* -------------------------------------------------------------------------- */

class FloorAFTest : public ::testing::Test {
protected:
    float input[ARR_LEN];
    float output[ARR_LEN];
    float reference[ARR_LEN];

    void SetUp() override {
        // Populate with random data and then inject special values.
        fillRandom(input, ARR_LEN);
        initSpecialValues(input);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests                                                         */
/* -------------------------------------------------------------------------- */

TEST(FloorAF, InvalidInputs) {
    float dummyIn[ARR_LEN];
    float dummyOut[ARR_LEN];
    fillRandom(dummyIn, ARR_LEN);

    // 1. input NULL, output valid
    EXPECT_EQ(qhmath_floor_af(nullptr, dummyOut, ARR_LEN), -1);

    // 2. input valid, output NULL
    EXPECT_EQ(qhmath_floor_af(dummyIn, nullptr, ARR_LEN), -1);

    // 3. both NULL
    EXPECT_EQ(qhmath_floor_af(nullptr, nullptr, ARR_LEN), -1);

    // 4. zero length (both pointers valid)
    EXPECT_EQ(qhmath_floor_af(dummyIn, dummyOut, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input test (typical flow)                                            */
/* -------------------------------------------------------------------------- */

TEST_F(FloorAFTest, ValidInput) {
    // Generate reference results.
    generateReference(input, reference, ARR_LEN);

    // Execute the function under test.
    EXPECT_EQ(qhmath_floor_af(input, output, ARR_LEN), 0);

    // Verify each element is within an acceptable tolerance.
    // Floor should be exact; we use a small epsilon to guard against
    // representation differences.
    const float kEpsilon = 1e-6f;
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        if (std::isnan(reference[i])) {
            EXPECT_TRUE(std::isnan(output[i]))
			<< "index " << i << ": expected NaN";
        } else if (std::isinf(reference[i])) {
            EXPECT_TRUE(std::isinf(output[i]) &&
                        (std::signbit(reference[i]) == std::signbit(output[i])))
						<< "index " << i << ": expected " << reference[i];
        } else {
            EXPECT_NEAR(output[i], reference[i], kEpsilon)
			<< "index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Boundary‑value test (special values)                                       */
/* -------------------------------------------------------------------------- */

TEST(FloorAF, SpecialValues) {
    float in[kSpecCount];
    float out[kSpecCount];
    float ref[kSpecCount];

    // Initialise with the special values.
    for (size_t i = 0; i < kSpecCount; ++i) {
        in[i] = kSpecValues[i];
    }

    generateReference(in, ref, kSpecCount);
    EXPECT_EQ(qhmath_floor_af(in, out, kSpecCount), 0);

    for (size_t i = 0; i < kSpecCount; ++i) {
        if (std::isnan(ref[i])) {
            EXPECT_TRUE(std::isnan(out[i])) << "special index " << i;
        } else {
            EXPECT_FLOAT_EQ(out[i], ref[i]) << "special index " << i;
        }
    }
}

/* -------------------------------------------------------------------------- */
/* Main entry point                                                            */
/* -------------------------------------------------------------------------- */

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}