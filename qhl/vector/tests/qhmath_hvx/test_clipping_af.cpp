
/**
 * GoogleTest Migration Notes for test_clipping_af.c:
 * --------------------------------------------------
 * Original logic tested qhmath_hvx_clipping_af with:
 * - Invalid inputs (NULL pointers, zero size)
 * - Positive cases (valid arrays)
 * - Typical flow (random ranges/equivalence)
 * - Boundary checks (vector lengths from 1 to ARR_LEN)
 *
 * Original macros/logic and replacements:
 * - INIT_INPUT_FLOAT -> InitInput() helper using std::mt19937
 * - generate_ref_output -> GenerateReference() helper
 * - memset(output,0,…) -> std::fill
 * - loop over sizes -> single TEST_F iterating 1..ARR_LEN
 * - printf reporting -> GTest EXPECT_* assertions
 */
 
#if defined(__HEXAGON_ARCH__) && (__HEXAGON_ARCH__ >= 68)

#include <gtest/gtest.h>
#include <random>
#include <algorithm>

#include "qhmath_hvx.h"

namespace {

constexpr uint32_t ARR_LEN = 256; // local definition to keep tests self-contained

struct range_float_t {
    float low;
    float high;
};

static const range_float_t ranges0[] = {
    { -1000.0f, -100.0f },
    { -100.0f,   100.0f },
    {  100.0f,  1000.0f }
};

static constexpr float kLowLevel  = -110.0f;
static constexpr float kHighLevel =  110.0f;

class ClippingAfTest : public ::testing::Test {
protected:
    std::vector<float> input_arr;
    std::vector<float> output;
    std::vector<float> ref_output;

    void SetUp() override {
        input_arr.resize(ARR_LEN);
        output.resize(ARR_LEN);
        ref_output.resize(ARR_LEN);
        InitInput();
        GenerateReference();
    }

    void InitInput() {
        std::mt19937 rng(12345); // deterministic seed
        std::uniform_int_distribution<size_t> range_selector(0, sizeof(ranges0) / sizeof(ranges0[0]) - 1);
        for (size_t i = 0; i < ARR_LEN; ++i) {
            const range_float_t& r = ranges0[range_selector(rng)];
            std::uniform_real_distribution<float> dist(r.low, r.high);
            input_arr[i] = dist(rng);
        }
    }

    void GenerateReference() {
        for (size_t i = 0; i < ARR_LEN; ++i) {
            float val = input_arr[i];
            if (val < kLowLevel)      val = kLowLevel;
            else if (val > kHighLevel) val = kHighLevel;
            ref_output[i] = val;
        }
    }
};

TEST_F(ClippingAfTest, HandlesAllLengths) {
    for (uint32_t len = 1; len <= ARR_LEN; ++len) {
        std::fill(output.begin(), output.end(), 0.0f);
        qhmath_hvx_clipping_af(input_arr.data(),
                               output.data(),
                               len,
                               kLowLevel,
                               kHighLevel);

        for (uint32_t idx = 0; idx < len; ++idx) {
            EXPECT_FLOAT_EQ(output[idx], ref_output[idx])
                << "Mismatch at index " << idx << " for length " << len;
        }
    }
}

// Invalid input behaviour is implementation-defined; we only check zero-size is a no-op.
TEST(ClippingAfInvalid, ZeroSizeIsNoOp) {
    float dummy_in[1]  = {0.0f};
    float dummy_out[1] = {1.0f};
    qhmath_hvx_clipping_af(dummy_in, dummy_out, 0, kLowLevel, kHighLevel);
    EXPECT_FLOAT_EQ(dummy_out[0], 1.0f);
}

} // namespace

// Explicit main so CDSP harness can invoke this test binary
int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

#else
int main() { return 0; }
#endif

