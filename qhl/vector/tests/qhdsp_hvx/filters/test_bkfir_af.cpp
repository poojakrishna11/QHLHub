// GTest wrapper for qhdsp_hvx_bkfir_af accuracy (float).
// Minimal changes from original C test: same code path & helpers; added C++ casts for memalign.
// Source basis: test_bkfir_af.c  (QTI internal)  [init_data(), bkfir(), argv->sizes, HVX arch guard]

#include <gtest/gtest.h>

#if __HEXAGON_ARCH__ >= 68

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <hexagon_cache.h>
#include "qhl_common.h"
#include "qhdsp_hvx.h"
#include <cmath>

#define VLEN 128

#define BLOCK_SIZE 4096
#define NUM_TAPS   256

// Same helpers as original
static void init_data(float *input, uint32_t length, float lo, float hi)
{
    for (uint32_t i = 0; i < length; ++i)
        input[i] = lo + (hi - lo) * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX));
}
static void bkfir(float *xin, float *coefs, uint32_t taps, uint32_t length, float *yout)
{
    for (uint32_t i = 0; i < length; ++i) {
        float sum = 0.0f;
        for (uint32_t j = 0; j < taps; ++j) sum += coefs[j] * xin[i + j];
        yout[i] = sum;
    }
}

TEST(BKFIR_AF, Accuracy_Float_Parametrized)
{

	const int32_t blockSize = BLOCK_SIZE;
	const int32_t numTaps   = NUM_TAPS;

	// Allocate aligned buffers (C++ requires casting the void* from memalign)
	float *input      = static_cast<float*>(memalign(VLEN, (blockSize + numTaps) * sizeof(float)));
	float *coefs      = static_cast<float*>(memalign(VLEN,  numTaps                * sizeof(float)));
	float *output     = static_cast<float*>(memalign(VLEN,  blockSize              * sizeof(float)));
	float *ref_output = static_cast<float*>(memalign(VLEN,  blockSize              * sizeof(float)));
	ASSERT_TRUE(input && coefs && output && ref_output) << "Memory allocation failed";

	// Randomize coeffs/input (same ranges as original)
	init_data(coefs, numTaps, -1.0f, 1.0f);
	init_data(input, blockSize + numTaps, -1.0f, 1.0f);

	// Clear output and compute
	memset(output, 0, blockSize * sizeof(float));
	bkfir(input, coefs, numTaps, blockSize, ref_output);
	qhdsp_hvx_bkfir_af(input, coefs, numTaps, blockSize, output);

	// Compare with small epsilon like original (1e-5)
	int failed = 0;
	for (uint32_t j = 0; j < static_cast<uint32_t>(blockSize); ++j) {
		float diff = std::fabs(ref_output[j] - output[j]);
		if (diff > 1e-5f) {
			// Keep the same useful fields in the message
			ADD_FAILURE() << "Mismatch at j=" << j
						  << " taps=" << numTaps
						  << " blockSize=" << blockSize
						  << " got=" << output[j]
						  << " ref=" << ref_output[j]
						  << " diff=" << diff;
			failed = 1;
			break; // stop early to avoid flooding
		}
	}
	EXPECT_EQ(failed, 0) << "bkfir_af mismatch for blockSize=" << blockSize
						 << " numTaps=" << numTaps;

	free(input); free(coefs); free(output); free(ref_output);
}

#else  // __HEXAGON_ARCH__ < 68

TEST(BKFIR_AF, NotSupportedOnThisArch) {
    GTEST_SKIP() << "HVX float is not supported for this architecture.";
}

#endif // __HEXAGON_ARCH__ >= 68

// Minimal GTest runner
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}