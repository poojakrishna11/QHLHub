/**=============================================================================
Benchmark for FXP COMPLEX 1D FFT (original code preserved)
=============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_fxp_complex_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"

#define MIN_FFT_WINDOW_SIZE 64
#define MAX_FFT_WINDOW_SIZE 4096
#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS 1000
#else
#define NUM_FFT_CALLS 10
#endif

int64_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
int16_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];
char complex *input_data_aligned;
int32_t *twiddles;

char complex* input_test_data_ptrs[] =
{
    fxp_fft_complex_HVX_test_x64,
    fxp_fft_complex_HVX_test_x128,
    fxp_fft_complex_HVX_test_x256,
    fxp_fft_complex_HVX_test_x512,
    fxp_fft_complex_HVX_test_x1024,
    fxp_fft_complex_HVX_test_x2048,
    fxp_fft_complex_HVX_test_x4096
};
int complex* ref_test_data_ptrs[] =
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
    twiddles = memalign(128, n_points * sizeof(int32_t));
    input_data_aligned = memalign(128, n_points * sizeof(char complex));
    qhdsp_hvx_fft_gen_twiddles_complex_ach(twiddles, n_points, log2N);
    memcpy(input_data_aligned, input, n_points * sizeof(char complex));
}

static void cleanup(void)
{
    free(twiddles);
    free(input_data_aligned);
}

static void bench(const char complex *input_data, uint32_t n_points)
{
    double cpc = 0.0;

    // FFT
    printf("FFT C:\n");
    for (uint32_t i=0;i<NUM_FFT_CALLS;i++)
    {
        hexagon_buffer_cleaninv((uint8_t*)input_data, n_points*sizeof(char complex));
        measurement_start();
        qhdsp_hvx_acw_c1dfft_acub((uint16_t*)input_data_aligned,
                                  n_points,
                                  twiddles,
                                  fft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;
    printf("FFT cycles: %llu\n", (unsigned long long)cpc);

    // IFFT
    cpc = 0.0;
    printf("IFFT C:\n");
    for (uint32_t i=0;i<NUM_FFT_CALLS;i++)
    {
        hexagon_buffer_cleaninv((uint8_t*)fft_output_buff, n_points*sizeof(int64_t));
        measurement_start();
        qhdsp_hvx_acub_c1difft_acw(fft_output_buff,
                                   n_points,
                                   twiddles,
                                   ifft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;
    printf("IFFT cycles: %llu\n", (unsigned long long)cpc);
}

int main(void)
{
    uint32_t i=0;

    for (uint32_t fft_window_size = MIN_FFT_WINDOW_SIZE;
         fft_window_size <= MAX_FFT_WINDOW_SIZE;
         fft_window_size *= 2)
    {
        printf("\n======================================\n");
        printf("Benchmark FXP Complex FFT: %u points\n", fft_window_size);
        printf("======================================\n");

        init(fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size),
             input_test_data_ptrs[i]);

        bench(input_data_aligned, fft_window_size);
        cleanup();
        i++;
    }
    return 0;
}