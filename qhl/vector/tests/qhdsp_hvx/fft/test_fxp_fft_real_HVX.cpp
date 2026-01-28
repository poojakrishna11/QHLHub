#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>

#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_fxp_real_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"

#define MIN_FFT_WINDOW_SIZE 128
#define MAX_FFT_WINDOW_SIZE 8192

static int64_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
static uint8_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];

static uint8_t *input_data_aligned;
static int32_t *twiddle1, *twiddle2;

static uint8_t* input_test_data_ptrs[] =
{
    fxp_fft_real_HVX_test_x128,
    fxp_fft_real_HVX_test_x256,
    fxp_fft_real_HVX_test_x512,
    fxp_fft_real_HVX_test_x1024,
    fxp_fft_real_HVX_test_x2048,
    fxp_fft_real_HVX_test_x4096,
    fxp_fft_real_HVX_test_x8192
};

static int complex* ref_test_data_ptrs[] =
{
    fxp_fft_real_HVX_test_y128,
    fxp_fft_real_HVX_test_y256,
    fxp_fft_real_HVX_test_y512,
    fxp_fft_real_HVX_test_y1024,
    fxp_fft_real_HVX_test_y2048,
    fxp_fft_real_HVX_test_y4096,
    fxp_fft_real_HVX_test_y8192
};

static void init(uint32_t n_points, uint32_t log2N, uint8_t *input)
{
    twiddle1 = (int32_t*) memalign(128, n_points*sizeof(int32_t)/2);
    twiddle2 = (int32_t*) memalign(128, n_points*sizeof(int32_t)/2);
    input_data_aligned = (uint8_t*) memalign(128, n_points*sizeof(uint8_t));

    ASSERT_TRUE(twiddle1 && twiddle2 && input_data_aligned);

    qhdsp_hvx_fft_gen_twiddles_real_ach(twiddle1, twiddle2, n_points, log2N);
    memcpy(input_data_aligned, input, n_points*sizeof(uint8_t));
}

static void cleanup()
{
    free(twiddle1);
    free(twiddle2);
    free(input_data_aligned);
}

static void run_accuracy(uint32_t n_points, uint8_t *input, int complex *ref)
{
    uint32_t log2N = (uint32_t) qhmath_log2_f(n_points);

    init(n_points, log2N, input);

    // FFT
    qhdsp_hvx_acw_r1dfft_aub(input_data_aligned,
                             n_points, twiddle1, twiddle2,
                             fft_output_buff);

    float snr_fft = calculate_SNR32(ref,
                                    (int complex*)fft_output_buff,
                                    n_points);
    EXPECT_GT(snr_fft, 0.0f);

    // IFFT
    qhdsp_hvx_aub_r1difft_acw(fft_output_buff,
                              n_points,
                              twiddle1, twiddle2,
                              ifft_output_buff);

    float snr_ifft = calculate_SNR8((char complex*)input_data_aligned,
                                    (char complex*)ifft_output_buff,
                                    n_points/2);
    EXPECT_GT(snr_ifft, 0.0f);

    cleanup();
}

TEST(FXPFFTRealHVX, Size128)  { run_accuracy(128,  input_test_data_ptrs[0], ref_test_data_ptrs[0]); }
TEST(FXPFFTRealHVX, Size256)  { run_accuracy(256,  input_test_data_ptrs[1], ref_test_data_ptrs[1]); }
TEST(FXPFFTRealHVX, Size512)  { run_accuracy(512,  input_test_data_ptrs[2], ref_test_data_ptrs[2]); }
TEST(FXPFFTRealHVX, Size1024) { run_accuracy(1024, input_test_data_ptrs[3], ref_test_data_ptrs[3]); }
TEST(FXPFFTRealHVX, Size2048) { run_accuracy(2048, input_test_data_ptrs[4], ref_test_data_ptrs[4]); }
TEST(FXPFFTRealHVX, Size4096) { run_accuracy(4096, input_test_data_ptrs[5], ref_test_data_ptrs[5]); }
TEST(FXPFFTRealHVX, Size8192) { run_accuracy(8192, input_test_data_ptrs[6], ref_test_data_ptrs[6]); }

#else
#include <gtest/gtest.h>
TEST(FXPFFTRealHVX, Unsupported) {
    GTEST_SKIP() << "HVX not supported.";
}
#endif

int main(int argc,char**argv){::testing::InitGoogleTest(&argc,argv);return RUN_ALL_TESTS();}