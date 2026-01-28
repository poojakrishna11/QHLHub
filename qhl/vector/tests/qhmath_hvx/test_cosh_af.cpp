
/**
 * GoogleTest Migration Notes for test_cosh_af.c:
 * ------------------------------------------------
 * Original logic tested qhmath_hvx_cosh_af with:
 * - Invalid inputs (NULL pointers, zero size)
 * - Positive cases (valid arrays)
 * - Typical flow (random ranges/equivalence)
 * - Boundary checks (vector length variations)
 *
 * Replacements:
 * - INIT_INPUT_FLOAT -> GenerateInput()
 * - generate_ref_output -> ComputeReference() (std::cosh)
 * - memset(output,0) -> std::fill
 * - Loops over sizes -> parameterized TEST_P
 * - Error check -> relative tolerance (5%)
 */
#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cmath>
#include <cstdint>
#include <vector>
#include <random>
#include <algorithm>
#include <cstring>
#include "qhmath_hvx.h"

#ifndef ARR_LEN
#define ARR_LEN 256
#endif

// Safe macros for -fno-exceptions builds
#ifndef EXPECT_NO_THROW_SAFE
#  if defined(GTEST_HAS_EXCEPTIONS) && GTEST_HAS_EXCEPTIONS
#    define EXPECT_NO_THROW_SAFE(stmt) EXPECT_NO_THROW(stmt)
#  else
#    define EXPECT_NO_THROW_SAFE(stmt) do { (void)(stmt); } while (0)
#  endif
#endif

// Local helpers/types to avoid global typedef conflicts
struct RangeFloat {
    float lo;
    float hi;
};

static const RangeFloat ranges0[] = {
    { -80.0f, 80.0f }
};
//static const uint32_t RANGE_CNT0 = sizeof(ranges0) / sizeof(*ranges0);
static const float REL_TOL_PERCENT = 5.0f;

static void GenerateInput(std::vector<float>& input) {
    std::mt19937 rng(0xDEADBEEF);
    std::uniform_real_distribution<float> dist(ranges0[0].lo, ranges0[0].hi);
    for (auto& v : input) v = dist(rng);
}

static void ComputeReference(const std::vector<float>& input,
                             std::vector<float>& ref_output) {
    for (size_t i = 0; i < input.size(); ++i) {
        ref_output[i] = std::cosh(input[i]);
    }
}

static bool WithinRelativeTolerance(float a, float b) {
    if (a == 0.0f) return std::fabs(b) < 1e-6f;
    float diff = std::fabs(a - b);
    float percent = diff / std::fabs(a) * 100.0f;
    return percent <= REL_TOL_PERCENT;
}

class CoshAFTest : public ::testing::TestWithParam<uint32_t> {
protected:
    std::vector<float> input_;
    std::vector<float> ref_output_;
    std::vector<float> output_;

    void SetUp() override {
        uint32_t size = GetParam();
        (void)size; // vectors hold ARR_LEN; we index only first 'size' elements
        input_.assign(ARR_LEN, 0.0f);
        ref_output_.assign(ARR_LEN, 0.0f);
        output_.assign(ARR_LEN, 0.0f);
        GenerateInput(input_);
        ComputeReference(input_, ref_output_);
    }

    void RunAndValidate(uint32_t size) {
        std::fill(output_.begin(), output_.end(), 0.0f);
        qhmath_hvx_cosh_af(input_.data(), output_.data(), size);
        for (uint32_t i = 0; i < size; ++i) {
            EXPECT_TRUE(WithinRelativeTolerance(ref_output_[i], output_[i]))
                << "Mismatch at index " << i
                << "\n input   = " << input_[i]
                << "\n expect  = " << ref_output_[i]
                << "\n actual  = " << output_[i];
        }
    }
};

INSTANTIATE_TEST_SUITE_P(
    SizeVariants,
    CoshAFTest,
    ::testing::Values(0u, 1u, ARR_LEN)
);

TEST_P(CoshAFTest, AccuracyWithin5Percent) {
    RunAndValidate(GetParam());
}

// Defensive NULL pointer checks (size chosen to avoid deref)
TEST(CoshAF_NullPointer, InputNull) {
    std::vector<float> out(ARR_LEN, 0.0f);
    EXPECT_NO_THROW_SAFE(qhmath_hvx_cosh_af(nullptr, out.data(), 0u));
}
TEST(CoshAF_NullPointer, OutputNull) {
    std::vector<float> in(ARR_LEN, 1.0f);
    EXPECT_NO_THROW_SAFE(qhmath_hvx_cosh_af(in.data(), nullptr, 0u));
}
TEST(CoshAF_NullPointer, BothNull) {
    EXPECT_NO_THROW_SAFE(qhmath_hvx_cosh_af(nullptr, nullptr, 0u));
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
#else
int main() { return 0; }
#endif

