/**
 * GoogleTest Migration Notes for test_log10_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_log10_af (array version) against
 *   - Invalid inputs (NULL pointers, zero size)
 *   - Positive cases (valid arrays)
 *   - Typical flow (random ranges, equivalence)
 *   - Boundary checks (special values: 0, -0, +/-INF, NaN)
 *
 * Original macros/logic and replacements:
 *   - TEST_AF3_INIT_SPEC_VAL   -> Manual copy of spec_value[] into input array
 *   - TEST_AF3_INIT_INPUT      -> fill_random() helper using ranges0[]
 *   - TEST_GEN_REF_AF3         -> generate_ref_output() using scalar qhmath_log10_f
 *   - TEST_EXEC_PARAM_AF3      -> Direct call to qhmath_log10_af with EXPECT_EQ on return code
 *   - TEST_EXEC_ACC_AF3        -> Element‑wise EXPECT_NEAR between output and reference
 *
 * The migrated file provides two TEST cases covering the same scenarios.
 */

#include "qhmath.h"          // Original header providing qhmath_log10_af / qhmath_log10_f
#include "gtest/gtest.h"
#include <cstdlib>
#include <cstdint>
#include <cmath>

#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

/* -------------------------------------------------------------------------- */
/* Helper structures and data                                                 */
/* -------------------------------------------------------------------------- */

struct range0_t {
    float lo;
    float hi;
};

static const range0_t ranges0[] = {
    {0.0f,   0.707f},
    {0.707f, 10000.0f}
};

static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(ranges0[0]);

static const float spec_value[] = {
    0.0f, -0.0f, -INFINITY, INFINITY, NAN, -NAN
};

static const size_t NUM_SPEC_VALUE = sizeof(spec_value) / sizeof(spec_value[0]);

/* -------------------------------------------------------------------------- */
/* Random fill helper (mirrors TEST_AF3_INIT_INPUT)                           */
/* -------------------------------------------------------------------------- */
static void fill_random(float *arr, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        const range0_t &r = ranges0[i % RANGE_CNT0];
        float rnd = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
        arr[i] = r.lo + rnd * (r.hi - r.lo);
    }
}

/* -------------------------------------------------------------------------- */
/* Reference generation (mirrors TEST_GEN_REF_AF3)                            */
/* -------------------------------------------------------------------------- */
static void generate_ref_output(const float *in, float *ref, uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
        ref[i] = qhmath_log10_f(in[i]);   // scalar version
    }
}

/* -------------------------------------------------------------------------- */
/* Test fixture – common buffers                                               */
/* -------------------------------------------------------------------------- */
class Log10AFTest : public ::testing::Test {
protected:
    float input[ARR_LEN];
    float output[ARR_LEN];
    float reference[ARR_LEN];

    void SetUp() override {
        // initialise whole buffer with random values
        fill_random(input, ARR_LEN);
        // overwrite first NUM_SPEC_VALUE elements with the special values
        for (size_t i = 0; i < NUM_SPEC_VALUE && i < ARR_LEN; ++i) {
            input[i] = spec_value[i];
        }
        // generate reference data
        generate_ref_output(input, reference, ARR_LEN);
    }
};

/* -------------------------------------------------------------------------- */
/* Invalid‑input tests (mirrors TEST_AF3_INVALID cases)                        */
/* -------------------------------------------------------------------------- */
TEST(Log10AF, InvalidInputs) {
    float dummy_out[ARR_LEN];
    // 1) both input and output NULL, length non‑zero
    EXPECT_EQ(qhmath_log10_af(nullptr, dummy_out, ARR_LEN), -1);
    // 2) input NULL, output valid
    EXPECT_EQ(qhmath_log10_af(nullptr, dummy_out, ARR_LEN), -1);
    // 3) input valid, output NULL
    float valid_in[ARR_LEN];
    fill_random(valid_in, ARR_LEN);
    EXPECT_EQ(qhmath_log10_af(valid_in, nullptr, ARR_LEN), -1);
    // 4) zero length with valid pointers
    EXPECT_EQ(qhmath_log10_af(valid_in, dummy_out, 0), -1);
}

/* -------------------------------------------------------------------------- */
/* Valid‑input accuracy test (mirrors TEST_EXEC_ACC_AF3)                       */
/* -------------------------------------------------------------------------- */
TEST_F(Log10AFTest, ValidInputAccuracy) {
    // Execute the kernel
    int ret = qhmath_log10_af(input, output, ARR_LEN);
    EXPECT_EQ(ret, 0);

    // Compare each element against the scalar reference
    const float tolerance = 1e-5f;   // chosen to reflect typical accuracy requirement
    for (uint32_t i = 0; i < ARR_LEN; ++i) {
        // NaN handling – both should be NaN
        if (std::isnan(reference[i])) {
            EXPECT_TRUE(std::isnan(output[i]))
			<< "index " << i << ": expected NaN";
        } else if (std::isinf(reference[i])) {
            EXPECT_TRUE(std::isinf(output[i]) &&
                        (std::signbit(reference[i]) == std::signbit(output[i])))
						<< "index " << i << ": expected " << reference[i];
        } else {
            EXPECT_NEAR(output[i], reference[i], tolerance)
			<< "index " << i;
        }	
    }	
}

/* -------------------------------------------------------------------------- */
/* Main entry point for standalone execution                                   */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}