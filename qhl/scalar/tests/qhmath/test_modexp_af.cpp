
/**
 * GoogleTest wrapper for qhmath_modexp_af
 * Maintains exact API synchronization with qhmath.h:
 *   int32_t qhmath_modexp_af(float_a8_t* input, float_a8_t* output, uint32_t size, int32_t k);
 */
#include "gtest/gtest.h"
#include "qhmath.h"

#include <cstdint>
#include <cstdlib>
#include <algorithm>

#ifndef TEST_DATA_CNT
#define TEST_DATA_CNT 1024
#endif

static const int32_t kExponents[] = { -25, -5, -1, 0, 1, 5, 25 };
static constexpr size_t kExpCount = sizeof(kExponents)/sizeof(kExponents[0]);

static float_a8_t in_data[TEST_DATA_CNT] = {
  -0.0f, 0.0f, 1.0f, 10.0f, 100.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f,
  256.0f, 0.5f, 0.25f, 256.5664f, 987987.122f, 1155.1232456f
};
static float_a8_t ref_data[TEST_DATA_CNT];
static float_a8_t out_data[TEST_DATA_CNT];

typedef union {
  float value;
  struct { unsigned mantissa:23; unsigned exponent:8; unsigned sign:1; };
  unsigned bitval;
} fp_ieee754_t;

static int32_t ok_modexp_af(const float_a8_t* input,
                            float_a8_t* output,
                            int32_t length,
                            int32_t new_exponent) {
  if (length <= 0) return -1;
  int32_t e = new_exponent + 0x7F; // bias
  if (e > 254) return -1;
  if (e < 0)   return -1;
  for (int32_t i = 0; i < length; ++i) {
    fp_ieee754_t x; x.value = static_cast<float>(input[i]);
    (reinterpret_cast<fp_ieee754_t*>(&x))->exponent = static_cast<unsigned>(e);
    output[i] = static_cast<float_a8_t>(x.value);
  }
  return 0;
}

static void prepare_input() {
  const float lo = -9.99e20f, hi = +9.99e20f;
  for (int i = 16; i < TEST_DATA_CNT; ++i) {
    float r = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    in_data[i] = lo + r * (hi - lo);
  }
}

class ModexpAfTest : public ::testing::Test {
protected:
  void SetUp() override {
    srand(0);
    prepare_input();
    std::fill(std::begin(ref_data), std::end(ref_data), static_cast<float_a8_t>(0.0f));
    std::fill(std::begin(out_data), std::end(out_data), static_cast<float_a8_t>(0.0f));
  }
};

TEST_F(ModexpAfTest, InvalidInputs) {
  EXPECT_EQ(qhmath_modexp_af(nullptr, out_data, TEST_DATA_CNT, 0), -1);
  EXPECT_EQ(qhmath_modexp_af(in_data, nullptr, TEST_DATA_CNT, 0), -1);
  EXPECT_EQ(qhmath_modexp_af(nullptr, nullptr, TEST_DATA_CNT, 0), -1);
  EXPECT_EQ(qhmath_modexp_af(in_data, out_data, 0u, 0), -1);
}

TEST_F(ModexpAfTest, SizesAndExponents) {
  const int sizes[] = {1, 16, 64, 256, TEST_DATA_CNT};
  for (size_t ei = 0; ei < kExpCount; ++ei) {
    const int32_t k = kExponents[ei];
    for (int sz : sizes) {
      ASSERT_EQ(ok_modexp_af(in_data, ref_data, sz, k), 0);
      ASSERT_EQ(qhmath_modexp_af(in_data, out_data, static_cast<uint32_t>(sz), k), 0);
      for (int i = 0; i < sz; ++i) {
        EXPECT_EQ(out_data[i], ref_data[i]) << "i=" << i << ", size=" << sz << ", k=" << k;
      }
    }
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
