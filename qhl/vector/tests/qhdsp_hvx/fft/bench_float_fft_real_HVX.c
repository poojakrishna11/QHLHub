/**=============================================================================
@file
 test_bench_float_fft_real_HVX_benchmark.c
@brief
 Benchmark for float point real 2^N FFT and IFFT routines - 1D.
=============================================================================*/
#if __HEXAGON_ARCH__ >= 68
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_float_real_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h" // measurements

#define MIN_FFT_WINDOW_SIZE 128
#define MAX_FFT_WINDOW_SIZE 8192
#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS 1000
#else
#define NUM_FFT_CALLS 10
#endif

cfloat_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
float_a128_t  ifft_output_buff[MAX_FFT_WINDOW_SIZE];
float *input_data_aligned;
float complex *twiddle1, *twiddle2;

float *input_test_data_ptrs[] =
{
    fft_HVX_test_x128,
    fft_HVX_test_x256,
    fft_HVX_test_x512,
    fft_HVX_test_x1024,
    fft_HVX_test_x2048,
    fft_HVX_test_x4096,
    fft_HVX_test_x8192
};

static void init(uint32_t n_points, uint32_t log2N, float *input)
{
    twiddle1 = memalign(128, n_points * sizeof(float complex) / 2);
    twiddle2 = memalign(128, n_points * sizeof(float complex) / 2);
    input_data_aligned = memalign(128, n_points * sizeof(float));
    qhdsp_hvx_fft_gen_twiddles_real_acf(twiddle1, twiddle2, n_points, log2N);
    memcpy(input_data_aligned, input, n_points * sizeof(float));
}

static void cleanup(void)
{
    free(twiddle1);
    free(twiddle2);
    free(input_data_aligned);
}

static void bench(const float *input_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;
    float complex *out_buff_ptr = fft_output_buff;

    // FFT
    printf("FFT C:\n");
    cpc = 0.0;
    for (uint32_t i = 0; i < NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)input_data, n_points * sizeof(float));
        measurement_start();
        qhdsp_hvx_r1dfft_af((float *)input_data, n_points, twiddle1, twiddle2, out_buff_ptr);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;
    printf(" [num cycles]:\t%llu CPC\n", (unsigned long long)cpc);

    // IFFT
    printf("IFFT C:\n");
    cpc = 0.0;
    for (uint32_t i = 0; i < NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)fft_output_buff, n_points * sizeof(float complex));
        measurement_start();
        qhdsp_hvx_r1difft_af(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;
    printf(" [num cycles]:\t%llu CPC\n", (unsigned long long)cpc);
}

int main(int argc, char const *argv[])
{
    uint32_t i = 0;
    for (uint32_t fft_window_size = MIN_FFT_WINDOW_SIZE;
         fft_window_size <= MAX_FFT_WINDOW_SIZE;
         fft_window_size *= 2)
    {
        printf("\n----------------------------------------\n");
        printf("Benchmark for FFT (real), num points: %lu\n", (unsigned long)fft_window_size);
        printf("----------------------------------------\n");

        init(fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size), input_test_data_ptrs[i]);
        bench(input_data_aligned, fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));
        cleanup();

        printf("----------------------------------------\n");
        i++;
    }
    return 0;
}
#else /* __HEXAGON_ARCH__ >= 68 */
#include <stdio.h>
int main(void)
{
    printf("HVX float is not supported for this architecture.\n");
    return 0;
}
#endif /* __HEXAGON_ARCH__ >= 68 */