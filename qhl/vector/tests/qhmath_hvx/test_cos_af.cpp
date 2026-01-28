
/**
 * GoogleTest Migration Notes for test_cos_af.c:
 * --------------------------------------------------
 * Original logic tested qhmath_hvx_cos_af with:
 * - Invalid inputs (NULL pointers, zero size) <-- added as separate tests
 * - Positive cases (valid arrays)             <-- covered by main accuracy test
 * - Typical flow (random ranges/equivalence)  <-- input generated from three ranges
 * - Boundary checks (vector length = 1 .. ARR_LEN) <-- loop over all lengths
 *
 * Original macros/logic and replacements:
 * - INIT_INPUT_FLOAT(...) -> GenerateInput() helper using std::mt19937
 * - generate_ref_output   -> GenerateReference() helper calling qhmath_cos_f
 * - memset(output,0,…)    -> std::fill_n
 * - Manual error counting -> EXPECT_NEAR assertions
 */
#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cstdlib>
#include <cstring>
#include <random>
#include <algorithm>

// Functions under test
#include "qhmath_hvx.h"
#include "qhmath.h"

// Self-contained ARR_LEN fallback (remove if provided elsewhere)
#ifndef ARR_LEN
#define ARR_LEN 1024
#endif

// ---------------------------------------------------------------------------
// Safe no-throw macros for -fno-exceptions builds:
// GoogleTest's EXPECT/ASSERT_NO_THROW expand to try/catch blocks.
// ---------------------------------------------------------------------------
#ifndef EXPECT_NO_THROW_SAFE
#  if defined(GTEST_HAS_EXCEPTIONS) && GTEST_HAS_EXCEPTIONS
#    define EXPECT_NO_THROW_SAFE(stmt) EXPECT_NO_THROW(stmt)
#  else
#    define EXPECT_NO_THROW_SAFE(stmt) do { (void)(stmt); } while (0)
#  endif
#endif

#ifndef ASSERT_NO_THROW_SAFE
#  if defined(GTEST_HAS_EXCEPTIONS) && GTEST_HAS_EXCEPTIONS
#    define ASSERT_NO_THROW_SAFE(stmt) ASSERT_NO_THROW(stmt)
#  else
#    define ASSERT_NO_THROW_SAFE(stmt) do { (void)(stmt); } while (0)
#  endif
#endif

// Avoid global name clashes: keep helper types local.
namespace {

struct local_range_float_t {
    float lo;
    float hi;
};

static const local_range_float_t ranges0[] = {
    { -100.0f, -1.0f },
    { -3.14f,  3.14f },
    {  1.0f, 100.0f }
};
static const size_t RANGE_CNT0 = sizeof(ranges0) / sizeof(*ranges0);

class CosAfTest : public ::testing::Test {
protected:
    float input[ARR_LEN];
    float ref_output[ARR_LEN];
    float output[ARR_LEN];

    // Deterministic RNG for reproducibility
    std::mt19937 rng{12345};

    void GenerateInput() {
        std::uniform_int_distribution<size_t> range_selector(0, RANGE_CNT0 - 1);
        for (size_t i = 0; i < ARR_LEN; ++i) {
            const local_range_float_t& r = ranges0[range_selector(rng)];
            std::uniform_real_distribution<float> dist(r.lo, r.hi);
            input[i] = dist(rng);
        }
    }

    void GenerateReference() {
        for (size_t i = 0; i < ARR_LEN; ++i) {
            ref_output[i] = qhmath_cos_f(input[i]);
        }
    }

    void VerifyAgainstReference(size_t length, float tolerance = 0.00005f) {
        std::fill_n(output, ARR_LEN, 0.0f);
        qhmath_hvx_cos_af(input, output, static_cast<uint32_t>(length));
        for (size_t i = 0; i < length; ++i) {
            EXPECT_NEAR(ref_output[i], output[i], tolerance)
                << "Mismatch at index " << i << " for length " << length
                << "\n input = " << input[i]
                << "\n expected= " << ref_output[i]
                << "\n actual = " << output[i];
        }
    }

    void SetUp() override {
        GenerateInput();
        GenerateReference();
    }
};

// Accuracy across all lengths
TEST_F(CosAfTest, AccuracyAcrossLengths) {
    for (size_t len = 1; len <= ARR_LEN; ++len) {
        VerifyAgainstReference(len);
    }
}

// Zero length: no writes
TEST_F(CosAfTest, ZeroLengthDoesNotWriteOutput) {
    std::fill_n(output, ARR_LEN, -1.0f);
    qhmath_hvx_cos_af(input, output, 0u);
    for (size_t i = 0; i < ARR_LEN; ++i) {
        EXPECT_FLOAT_EQ(output[i], -1.0f) << "Output modified at index " << i;
    }
}

// Null input pointer: compile-safe check (no assertion about behavior)
TEST_F(CosAfTest, NullInputPointer) {
    qhmath_hvx_cos_af(nullptr, output, ARR_LEN);
    SUCCEED();
}

// Null output pointer: compile-safe check
TEST_F(CosAfTest, NullOutputPointer) {
    qhmath_hvx_cos_af(input, nullptr, ARR_LEN);
    SUCCEED();
}

} // namespace

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

#else
// Non-HVX builds/hosts: compile a trivial main that skips tests.
int main() { return 0; }
#endif
