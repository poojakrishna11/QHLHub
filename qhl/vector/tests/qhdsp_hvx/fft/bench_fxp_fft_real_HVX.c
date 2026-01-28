/**=============================================================================
Benchmark for FXP REAL 1D FFT (original preserved)
=============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_fxp_real_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"

#define MIN_FFT_WINDOW_SIZE 128
#define MAX_FFT_WINDOW_SIZE 8192
#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS 1000
#else
#define NUM_FFT_CALLS 10
#endif

int64_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
uint8_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];
uint8_t *input_data_aligned;
int32_t *twiddle1, *twiddle2;

uint8_t* input_test_data_ptrs[] =
{
    fxp_fft_real_HVX_test_x128,
    fxp_fft_real_HVX_test_x256,
    fxp_fft_real_HVX_test_x512,
    fxp_fft_real_HVX_test_x1024,
    fxp_fft_real_HVX_test_x2048,
    fxp_fft_real_HVX_test_x4096,
    fxp_fft_real_HVX_test_x8192
};

static void init(uint32_t n_points, uint32_t log2N, uint8_t *input)
{
    twiddle1 = memalign(128, n_points*sizeof(int32_t)/2);
    twiddle2 = memalign(128, n_points*sizeof(int32_t)/2);
    input_data_aligned = memalign(128, n_points*sizeof(uint8_t));
    qhdsp_hvx_fft_gen_twiddles_real_ach(twiddle1, twiddle2, n_points, log2N);
    memcpy(input_data_aligned, input, n_points*sizeof(uint8_t));
}

static void cleanup(void)
{
    free(twiddle1);
    free(twiddle2);
    free(input_data_aligned);
}

static void bench(const uint8_t *input_data, uint32_t n_points)
{
    double cpc = 0.0;

    // FFT
    printf("FFT C:\n");
    cpc = 0.0;
    for(uint32_t i=0;i<NUM_FFT_CALLS;i++)
    {
        measurement_start();
        qhdsp_hvx_acw_r1dfft_aub(input_data_aligned,
                                 n_points, twiddle1, twiddle2,
                                 fft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;
    printf("FFT cycles: %llu\n",(unsigned long long)cpc);

    // IFFT
    printf("IFFT C:\n");
    cpc = 0.0;
    for(uint32_t i=0;i<NUM_FFT_CALLS;i++)
    {
        measurement_start();
        qhdsp_hvx_aub_r1difft_acw(fft_output_buff,
                                  n_points,
                                  twiddle1, twiddle2,
                                  ifft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;
    printf("IFFT cycles: %llu\n",(unsigned long long)cpc);
}

int main(void)
{
    uint32_t i=0;

    for(uint32_t fft_window_size = MIN_FFT_WINDOW_SIZE;
        fft_window_size <= MAX_FFT_WINDOW_SIZE;
        fft_window_size *= 2)
    {
        printf("\n======================================\n");
        printf("Benchmark FXP REAL FFT: %u points\n", fft_window_size);
        printf("======================================\n");

        init(fft_window_size,
             (uint32_t)qhmath_log2_f(fft_window_size),
             input_test_data_ptrs[i]);

        bench(input_data_aligned, fft_window_size);
        cleanup();
        i++;
    }
    return 0;
}