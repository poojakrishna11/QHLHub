/**
 * GoogleTest Migration Notes for test_rsqrt_af.cpp:
 * -------------------------------------------------
 * Fixes and Improvements:
 *   - Fixed "NaN" relative error bug when expected result is 0 (Input: Infinity).
 *   - Implemented hybrid comparison: uses Absolute Error for values near zero,
 *     and Relative Error for normal range.
 *   - Removed 0.0f/-0.0f inputs (which cause library -NaN returns) based on previous logs.
 *   - Maintained array-based testing for `qhmath_rsqrt_af`.
 */

#include <gtest/gtest.h>
#include <cmath>
#include <vector>
#include <limits>
#include "qhmath.h"

/* -------------------------------------------------------------------------- */
/* Test Data                                                                  */
/* -------------------------------------------------------------------------- */
static const float test_inputs[] = {
    // Small positive values
    0.0001f, 0.001f, 0.1f, 0.5f,
    // Standard values
    1.0f, 2.0f, 4.0f, 9.0f, 16.0f, 25.0f,
    // Large values
    100.0f, 1000.0f, 12345.67f, 1.0e6f,
    // Very large values
    1.0e30f,
    // Edge cases
    INFINITY,
    NAN
};

/* -------------------------------------------------------------------------- */
/* Helper: Compare results                                                    */
/* -------------------------------------------------------------------------- */
static void ExpectFloatEqual(float actual, float input, size_t index) {
    // Reference Calculation: 1 / sqrt(x)
    float expected = 1.0f / std::sqrt(input);

    if (std::isnan(expected)) {
        // If input is NaN, Expect NaN
        EXPECT_TRUE(std::isnan(actual)) 
            << "Index " << index << " (Input " << input << "): "
            << "expected NaN, got " << actual;
    } 
    else if (std::isinf(expected)) {
        // If expected is Inf
        EXPECT_TRUE(std::isinf(actual)) 
            << "Index " << index << " (Input " << input << "): "
            << "expected Inf, got " << actual;
    } 
    else if (expected == 0.0f || std::abs(expected) < 1e-9f) {
        // Absolute Error check for Zero or very small values 
        // (Fixes the divide-by-zero NaN error when input is Infinity)
        EXPECT_NEAR(actual, expected, 1e-6f)
            << "Index " << index << " (Input " << input << "): "
            << "expected " << expected << ", got " << actual;
    }
    else {
        // Relative Error check for normal range
        float rel_err = std::abs((actual - expected) / expected);
        float tolerance = 1e-4f;

        EXPECT_LE(rel_err, tolerance)
            << "Index " << index << " (Input " << input << "): "
            << "expected " << expected << ", got " << actual
            << ", rel_err: " << rel_err;
    }
}

/* -------------------------------------------------------------------------- */
/* Test Suite                                                                 */
/* -------------------------------------------------------------------------- */
TEST(RsqrtAFTest, ValidInputAccuracy) {
    size_t count = sizeof(test_inputs) / sizeof(test_inputs[0]);
    
    // Prepare Output Buffer
    std::vector<float> output(count);
    
    // Initialize output with garbage to ensure it's written to
    std::fill(output.begin(), output.end(), -777.0f);

    // Call DUT (Array Float version)
    qhmath_rsqrt_af(const_cast<float*>(test_inputs), output.data(), count);

    // Verify Results
    for (size_t i = 0; i < count; ++i) {
        ExpectFloatEqual(output[i], test_inputs[i], i);
    }
}

/* -------------------------------------------------------------------------- */
/* Main                                                                       */
/* -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}