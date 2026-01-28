#if __HEXAGON_ARCH__ >= 68
#include <gtest/gtest.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>

#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_fxp_complex_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"

#define MIN_FFT_WINDOW_SIZE 64
#define MAX_FFT_WINDOW_SIZE 4096

static int64_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
static int16_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];

static char complex *input_data_aligned;
static int32_t *twiddles;

static char complex* input_test_data_ptrs[] =
{
    fxp_fft_complex_HVX_test_x64,
    fxp_fft_complex_HVX_test_x128,
    fxp_fft_complex_HVX_test_x256,
    fxp_fft_complex_HVX_test_x512,
    fxp_fft_complex_HVX_test_x1024,
    fxp_fft_complex_HVX_test_x2048,
    fxp_fft_complex_HVX_test_x4096
};

static int complex* ref_test_data_ptrs[] =
{
    fxp_fft_complex_HVX_test_y64,
    fxp_fft_complex_HVX_test_y128,
    fxp_fft_complex_HVX_test_y256,
    fxp_fft_complex_HVX_test_y512,
    fxp_fft_complex_HVX_test_y1024,
    fxp_fft_complex_HVX_test_y2048,
    fxp_fft_complex_HVX_test_y4096
};

static void init(uint32_t n_points, uint32_t log2N, char complex *input)
{
    twiddles = (int32_t*) memalign(128, n_points * sizeof(int32_t));
    input_data_aligned = (char complex*) memalign(128, n_points * sizeof(char complex));

    ASSERT_TRUE(twiddles && input_data_aligned);

    qhdsp_hvx_fft_gen_twiddles_complex_ach(twiddles, n_points, log2N);
    memcpy(input_data_aligned, input, n_points * sizeof(char complex));
}

static void cleanup()
{
    free(twiddles);
    free(input_data_aligned);
}

static void run_accuracy(uint32_t n_points, char complex *input, int complex *ref)
{
    uint32_t log2N = (uint32_t) qhmath_log2_f(n_points);

    init(n_points, log2N, input);

    int64_t *out_buff_ptr = fft_output_buff;

    // FFT
    qhdsp_hvx_acw_c1dfft_acub((uint16_t*)input_data_aligned,
                              n_points,
                              twiddles,
                              out_buff_ptr);

    float snr_fft = calculate_SNR32(ref,
                        (int complex*)fft_output_buff,
                        n_points);
    EXPECT_GT(snr_fft, 0.0f);

    // IFFT
    qhdsp_hvx_acub_c1difft_acw(fft_output_buff,
                               n_points,
                               twiddles,
                               ifft_output_buff);

    float snr_ifft = calculate_SNR8(input_data_aligned,
                        (char complex*)ifft_output_buff,
                        n_points);
    EXPECT_GT(snr_ifft, 0.0f);

    cleanup();
}

// One GTest per FFT size
TEST(FXPFFTComplexHVX, Size64)   { run_accuracy(64,   input_test_data_ptrs[0], ref_test_data_ptrs[0]); }
TEST(FXPFFTComplexHVX, Size128)  { run_accuracy(128,  input_test_data_ptrs[1], ref_test_data_ptrs[1]); }
TEST(FXPFFTComplexHVX, Size256)  { run_accuracy(256,  input_test_data_ptrs[2], ref_test_data_ptrs[2]); }
TEST(FXPFFTComplexHVX, Size512)  { run_accuracy(512,  input_test_data_ptrs[3], ref_test_data_ptrs[3]); }
TEST(FXPFFTComplexHVX, Size1024) { run_accuracy(1024, input_test_data_ptrs[4], ref_test_data_ptrs[4]); }
TEST(FXPFFTComplexHVX, Size2048) { run_accuracy(2048, input_test_data_ptrs[5], ref_test_data_ptrs[5]); }
TEST(FXPFFTComplexHVX, Size4096) { run_accuracy(4096, input_test_data_ptrs[6], ref_test_data_ptrs[6]); }

#else
#include <gtest/gtest.h>
TEST(FXPFFTComplexHVX, Unsupported) {
    GTEST_SKIP() << "HVX not supported on this architecture.";
}
#endif

int main(int argc,char**argv){::testing::InitGoogleTest(&argc,argv);return RUN_ALL_TESTS();}