/**=============================================================================
@file
 test_bench_half_float_fft_real_HVX_benchmark.c
@brief
 Benchmark for half precision float point real 2^N FFT and IFFT routines - 1D.
 All logic preserved exactly from original file.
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
#include "qhl_common.h"   // measurements

#define MIN_FFT_WINDOW_SIZE 128
#define MAX_FFT_WINDOW_SIZE 8192

#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS 1000
#else
#define NUM_FFT_CALLS 10
#endif

qhl_cfloat16_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
__fp16_a128_t       ifft_output_buff[MAX_FFT_WINDOW_SIZE];
__fp16             *input_data_aligned;
qhl_cfloat16_t     *twiddle1, *twiddle2;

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

float complex *ref_test_data_ptrs[] =
{
    fft_HVX_test_y128,
    fft_HVX_test_y256,
    fft_HVX_test_y512,
    fft_HVX_test_y1024,
    fft_HVX_test_y2048,
    fft_HVX_test_y4096,
    fft_HVX_test_y8192
};

void init(uint32_t n_points, uint32_t log2N, float *input)
{
    twiddle1 = memalign(128, n_points * sizeof(qhl_cfloat16_t) / 2);
    twiddle2 = memalign(128, n_points * sizeof(qhl_cfloat16_t) / 2);
    input_data_aligned = memalign(128, n_points * sizeof(__fp16));

    qhdsp_hvx_fft_gen_twiddles_real_achf(twiddle1, twiddle2, n_points, log2N);

    float *input_ptr = (float *)input;
    __fp16 *input_fp16 = (__fp16 *)input_data_aligned;

    for (uint32_t i = 0; i < n_points; i++)
        *input_fp16++ = (__fp16)(*input_ptr++);
}

void cleanup(void)
{
    free(twiddle1);
    free(twiddle2);
    free(input_data_aligned);
}

void bench(const __fp16 *input_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    // -------------------------------
    // FFT
    // -------------------------------
    printf("FFT C:\n");
    qhl_cfloat16_t *out_buff_ptr = fft_output_buff;

    cpc = 0.0;
    for (uint32_t i = 0; i < NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)input_data,
                                n_points * sizeof(__fp16));
        measurement_start();
        qhdsp_hvx_r1dfft_ahf(input_data, n_points, twiddle1, twiddle2,
                             out_buff_ptr);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;

    printf(" [cycles]:\t%llu CPC\n", (uint64_t)cpc);

    // -------------------------------
    // IFFT
    // -------------------------------
    printf("IFFT C:\n");
    cpc = 0.0;
    for (uint32_t i = 0; i < NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)fft_output_buff,
                                n_points * sizeof(qhl_cfloat16_t));
        measurement_start();
        qhdsp_hvx_r1difft_ahf(fft_output_buff, n_points,
                              twiddle1, twiddle2, ifft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }
    cpc /= NUM_FFT_CALLS;

    printf(" [cycles]:\t%llu CPC\n", (uint64_t)cpc);
}

int main(int argc, char const *argv[])
{
    uint32_t i = 0;

    for (uint32_t fft_window_size = MIN_FFT_WINDOW_SIZE;
         fft_window_size <= MAX_FFT_WINDOW_SIZE;
         fft_window_size *= 2)
    {
        printf("\n-------------------------------------------\n");
        printf("Benchmark for Half-Float FFT (real), points: %u\n",
               fft_window_size);
        printf("-------------------------------------------\n");

        init(fft_window_size,
             (uint32_t)qhmath_log2_f(fft_window_size),
             input_test_data_ptrs[i]);

        bench(input_data_aligned,
              fft_window_size,
              (uint32_t)qhmath_log2_f(fft_window_size));

        cleanup();
        i++;
    }

    return 0;
}

#else  // __HEXAGON_ARCH__ >= 68

#include <stdio.h>
int main(void)
{
    printf("HVX float16 not supported on this architecture.\n");
    return 0;
}

#endif  // __HEXAGON_ARCH__ >= 68