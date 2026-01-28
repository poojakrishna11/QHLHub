#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>

#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_float_real_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"

#define MIN_FFT_WINDOW_SIZE 128
#define MAX_FFT_WINDOW_SIZE 8192

static cfloat_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
static float_a128_t  ifft_output_buff[MAX_FFT_WINDOW_SIZE];
static float         *input_data_aligned;
static float complex *twiddle1, *twiddle2;

static float* input_test_data_ptrs[] = {
    fft_HVX_test_x128,
    fft_HVX_test_x256,
    fft_HVX_test_x512,
    fft_HVX_test_x1024,
    fft_HVX_test_x2048,
    fft_HVX_test_x4096,
    fft_HVX_test_x8192
};
static float complex* ref_test_data_ptrs[] = {
    fft_HVX_test_y128,
    fft_HVX_test_y256,
    fft_HVX_test_y512,
    fft_HVX_test_y1024,
    fft_HVX_test_y2048,
    fft_HVX_test_y4096,
    fft_HVX_test_y8192
};

static void init(uint32_t n_points, uint32_t log2N, float *input)
{
    twiddle1 = (float complex*) memalign(128, n_points*sizeof(float complex)/2);
    twiddle2 = (float complex*) memalign(128, n_points*sizeof(float complex)/2);
    input_data_aligned = (float*) memalign(128, n_points*sizeof(float));

    ASSERT_TRUE(twiddle1 && twiddle2 && input_data_aligned);

    qhdsp_hvx_fft_gen_twiddles_real_acf(twiddle1, twiddle2, n_points, log2N);
    memcpy(input_data_aligned, input, n_points*sizeof(float));
}

static void cleanup()
{
    free(twiddle1);
    free(twiddle2);
    free(input_data_aligned);
}

static void run_accuracy(uint32_t n_points, float *input, float complex *ref)
{
    uint32_t log2N = (uint32_t) qhmath_log2_f(n_points);

    init(n_points, log2N, input);

    float complex *out = fft_output_buff;

    qhdsp_hvx_r1dfft_af(input_data_aligned, n_points, twiddle1, twiddle2, out);
    float snr_fft = calculate_SNR_sf(ref, fft_output_buff, n_points);
    EXPECT_GT(snr_fft, 0.0f);

    qhdsp_hvx_r1difft_af(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff);
    float snr_ifft = calculate_SNR_sf((float complex*)input_data_aligned,
                                     (float complex*)ifft_output_buff,
                                     n_points/2);
    EXPECT_GT(snr_ifft, 0.0f);

    cleanup();
}

TEST(FloatFFTRealHVX, Size128)  { run_accuracy(128,  input_test_data_ptrs[0], ref_test_data_ptrs[0]); }
TEST(FloatFFTRealHVX, Size256)  { run_accuracy(256,  input_test_data_ptrs[1], ref_test_data_ptrs[1]); }
TEST(FloatFFTRealHVX, Size512)  { run_accuracy(512,  input_test_data_ptrs[2], ref_test_data_ptrs[2]); }
TEST(FloatFFTRealHVX, Size1024) { run_accuracy(1024, input_test_data_ptrs[3], ref_test_data_ptrs[3]); }
TEST(FloatFFTRealHVX, Size2048) { run_accuracy(2048, input_test_data_ptrs[4], ref_test_data_ptrs[4]); }
TEST(FloatFFTRealHVX, Size4096) { run_accuracy(4096, input_test_data_ptrs[5], ref_test_data_ptrs[5]); }
TEST(FloatFFTRealHVX, Size8192) { run_accuracy(8192, input_test_data_ptrs[6], ref_test_data_ptrs[6]); }

#else
#include <gtest/gtest.h>
TEST(FloatFFTRealHVX, Unsupported) {
    GTEST_SKIP() << "HVX float not supported.";
}
#endif

int main(int argc,char**argv){ ::testing::InitGoogleTest(&argc,argv); return RUN_ALL_TESTS(); }