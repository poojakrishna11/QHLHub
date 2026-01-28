
/**
 * GoogleTest version of legacy test_atan_af.c
 * Exact behavior mirrored:
 *  - Input generated via INIT_INPUT_FLOAT(...) using ranges [-1000, 1000]
 *  - Reference: atan(input[i])
 *  - error_percent = (ref - out) / ref * 100.0f  (no fabs)
 *  - Fail if error_percent > 5
 *  - Print PASS/FAIL counts like the original
 */
#if defined(__HEXAGON_ARCH__) && (__HEXAGON_ARCH__ >= 68)

#include <gtest/gtest.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <stdlib.h>  // for ::aligned_alloc

extern "C" {
#include "qhmath_hvx.h"
#include "qhblas_test.h"
}

// Same ranges as legacy
static range_float_t ranges0[] = { { -1000.0f, 1000.0f } };
#define RANGE_CNT0 (sizeof(ranges0) / sizeof(*ranges0))

// Pad helper for aligned_alloc
static inline size_t PadToAlignment(size_t n, size_t alignment) {
    return (n + alignment - 1) / alignment * alignment;
}

class AtanAfTest : public ::testing::Test {
protected:
    float* input_     = nullptr;
    float* ref_output_= nullptr;
    float* output_    = nullptr;

    void SetUp() override {
        const size_t alignment = 128;
        const size_t bytes = PadToAlignment(sizeof(float) * ARR_LEN, alignment);

        input_      = static_cast<float*>(::aligned_alloc(alignment, bytes));
        ref_output_ = static_cast<float*>(::aligned_alloc(alignment, bytes));
        output_     = static_cast<float*>(::aligned_alloc(alignment, bytes));

        ASSERT_NE(input_, nullptr);
        ASSERT_NE(ref_output_, nullptr);
        ASSERT_NE(output_, nullptr);

        // Legacy macro to populate input
        INIT_INPUT_FLOAT(input_, ARR_LEN, ranges0, RANGE_CNT0, RAND_MAX);
        // Reference output
        for (uint32_t i = 0; i < ARR_LEN; ++i) {
            ref_output_[i] = std::atan(input_[i]);
        }
    }

    void TearDown() override {
        free(input_);
        free(ref_output_);
        free(output_);
    }
};

TEST_F(AtanAfTest, LegacyErrorPercentBehavior) {
    uint32_t pass = 0, fail = 0;

    // Legacy loop runs once with i = ARR_LEN
    for (uint32_t i = ARR_LEN; i <= ARR_LEN; ++i) {
        std::memset(output_, 0, sizeof(*output_) * ARR_LEN);
        qhmath_hvx_atan_af(input_, output_, i);

        for (uint32_t j = 0; j < i; ++j) {
            float error_percent = (ref_output_[j] - output_[j]) / (ref_output_[j]) * 100.0f;
            if (error_percent > 5.0f) {
                std::printf(
                    "Error:\tx = { %.7f }\n "
                    "qhmath_hvx_atan_af(x) = %.7f\n OK = %.7f \n"
                    "error_percent = %2.5f \n"
                    "vector length = %u \n i = %u\n",
                    input_[j], output_[j], ref_output_[j], error_percent, i, j);
                ++fail;
            } else {
                ++pass;
            }
        }
    }

    std::printf("%s ", (fail == 0) ? "PASSED" : "FAILED");
    std::printf("(%u tests passed, %u failed)\n", pass, fail);
    if (fail > 0) {
        FAIL() << "Legacy threshold exceeded: " << fail << " failures";
    } else {
        SUCCEED();
    }
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

#else
int main() { return 0; }
#endif
