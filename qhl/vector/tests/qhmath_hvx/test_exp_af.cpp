
/**
 * GoogleTest Migration Notes for test_exp_af.c:
 * ---------------------------------------------
 * Original logic tested qhmath_hvx_exp_af with:
 * - Invalid inputs (NULL pointers, zero size)
 * - Positive case (valid arrays, full length)
 * - Typical flow (vector lengths 1..ARR_LEN)
 * - Boundary checks (length = 0, length = ARR_LEN)
 *
 * Replacements:
 * - Deterministic SetUp() input generation
 * - Explicit invalid-case loop (ADSP-safe)
 * - Reference via std::expf, relative tolerance 0.01%
 */
#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <random>
#include <vector>
#include "qhmath_hvx.h"  // function under test
#include "qhblas_test.h" // ARR_LEN

namespace {

struct TestInvalidCase {
  const float* input_arr;
  float* output;
  uint32_t length;
  int32_t expect_res;
};

class ExpAfTest : public ::testing::Test {
protected:
  static constexpr uint32_t kArrLen = ARR_LEN;

  struct Range { float lo; float hi; };

  // Keep in-class constexpr initializers (required in C++11/14)
  static constexpr Range kRanges[] = {
    {-10.0f, -5.0f},
    {-5.0f,   0.0f},
    { 0.0f,   5.0f},
    { 5.0f,  10.0f}
  };

  static constexpr size_t kRangeCount =
      sizeof(kRanges) / sizeof(kRanges[0]);

  std::vector<float> input_arr_;
  std::vector<float> output_;
  std::vector<float> ref_output_;
  std::mt19937 rng_;
  static constexpr float kTolerancePercent = 0.01f;

  void SetUp() override {
    rng_.seed(0xDEADBEEF);
    input_arr_.resize(kArrLen);
    output_.resize(kArrLen);
    ref_output_.resize(kArrLen);
    FillInputWithRandomValues();
    GenerateReference();
  }

  void FillInputWithRandomValues() {
    std::uniform_int_distribution<size_t> pick(0, kRangeCount - 1);
    for (uint32_t i = 0; i < kArrLen; ++i) {
      const Range& r = kRanges[pick(rng_)];
      std::uniform_real_distribution<float> dist(r.lo, r.hi);
      input_arr_[i] = dist(rng_);
    }
  }

  void GenerateReference() {
    for (uint32_t i = 0; i < kArrLen; ++i) {
      ref_output_[i] = std::expf(input_arr_[i]);
    }
  }

  static float AbsoluteTolerance(float ref) {
    return std::fabs(ref) * (kTolerancePercent / 100.0f);
  }

  const std::vector<TestInvalidCase> invalid_cases_ = {
    {nullptr, nullptr, 0, -1},
    {input_arr_.data(), nullptr, kArrLen, -1},
    {input_arr_.data(), nullptr, 0, -1},
    {nullptr, output_.data(), kArrLen, -1},
    {nullptr, output_.data(), 0, -1},
    {nullptr, nullptr, kArrLen, -1},
    {nullptr, nullptr, 0, -1},
    {input_arr_.data(), output_.data(), kArrLen, 0} // valid case
  };
};

// -------------------------------------------------------------------------
// Out-of-class definitions for constexpr static members (NO initializers).
// These provide storage when ODR-used so Hexagon/CDSP loader can relocate.
// -------------------------------------------------------------------------
constexpr ExpAfTest::Range ExpAfTest::kRanges[];   // no initializer here
constexpr size_t          ExpAfTest::kRangeCount;  // no initializer here

} // namespace

TEST_F(ExpAfTest, InvalidInputs) {
  for (size_t idx = 0; idx + 1 < invalid_cases_.size(); ++idx) {
    const auto& c = invalid_cases_[idx];
#if defined(RUN_ON_ADSP)
    if ((c.input_arr == nullptr ||
         c.output == nullptr) && c.length != 0) {
      continue; // skip risky invalid-pointer cases on ADSP
    }
#endif
    int32_t ret = qhmath_hvx_exp_af(const_cast<float*>(c.input_arr),
                                    c.output, c.length);
    EXPECT_EQ(ret, c.expect_res) << "Failed at case index " << idx;
  }
}

TEST_F(ExpAfTest, Accuracy) {
  int32_t ret = qhmath_hvx_exp_af(input_arr_.data(), output_.data(), kArrLen);
  EXPECT_EQ(ret, 0);
  for (uint32_t len = 1; len <= kArrLen; ++len) {
    std::fill(output_.begin(), output_.end(), 0.0f);
    ret = qhmath_hvx_exp_af(input_arr_.data(), output_.data(), len);
    EXPECT_EQ(ret, 0) << "Return value mismatch for length " << len;
    for (uint32_t i = 0; i < len; ++i) {
      const float ref = ref_output_[i];
      const float got = output_[i];
      const float abs_tol = AbsoluteTolerance(ref);
      EXPECT_NEAR(got, ref, abs_tol)
        << "Mismatch at index " << i << " (len=" << len << ")\n"
        << " input = " << input_arr_[i] << "\n"
        << " expected = " << ref << "\n"
        << " actual = " << got;
    }
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
#else
int main() { return 0; }
#endif
