/**=============================================================================
@file
    test_bench_half_float_fft_complex.c

@brief
    Test and bench for half precision float point complex 2^N FFT and IFFT routines - 1D.

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HEXAGON_ARCH__ >= 68

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "qhcomplex.h"
#include "qhmath.h"
#include "fft_float_complex_test_data_HVX.h"
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"     // measurements

#define MIN_FFT_WINDOW_SIZE                 64
#define MAX_FFT_WINDOW_SIZE                 4096

#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS                       1000
#else
#define NUM_FFT_CALLS                       10
#endif

qhl_cfloat16_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
qhl_cfloat16_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];
qhl_cfloat16_t *input_data_aligned;
qhl_cfloat16_t *twiddles;

float complex* input_test_data_ptrs[] =
{
    fft_complex_HVX_test_x64,
    fft_complex_HVX_test_x128,
    fft_complex_HVX_test_x256,
    fft_complex_HVX_test_x512,
    fft_complex_HVX_test_x1024,
    fft_complex_HVX_test_x2048,
    fft_complex_HVX_test_x4096
};

float complex* ref_test_data_ptrs[] =
{
    fft_complex_HVX_test_y64,
    fft_complex_HVX_test_y128,
    fft_complex_HVX_test_y256,
    fft_complex_HVX_test_y512,
    fft_complex_HVX_test_y1024,
    fft_complex_HVX_test_y2048,
    fft_complex_HVX_test_y4096
};

void init(uint32_t n_points, uint32_t log2N, float complex *input)
{
    twiddles = memalign(128, n_points * sizeof(qhl_cfloat16_t));
    input_data_aligned = memalign(128, n_points * sizeof(qhl_cfloat16_t));
    qhdsp_hvx_fft_gen_twiddles_complex_achf(twiddles, n_points, log2N);

    float *input_ptr = (float *)input;
    __fp16 *input_data_aligned_ptr = (__fp16 *)input_data_aligned;

    // copy input data to aligned input buffer
    // typecast from single-precision float to half-precision float in
    // the process
    for(uint32_t i=0; i<n_points; i++)
    {
        *input_data_aligned_ptr++ = (__fp16)(*input_ptr++); // real
        *input_data_aligned_ptr++ = (__fp16)(*input_ptr++); // imag
    }
}

void cleanup()
{
    free(twiddles);
    free(input_data_aligned);
}

void test(const qhl_cfloat16_t *input_data, float complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    float SNR;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");
    qhdsp_hvx_c1dfft_ahf((qhl_cfloat16_t *)input_data, n_points, twiddles, fft_output_buff);

    // For verification purposes, to "typecast" of FFT outputs from resulting half-precision
    // float to single-precision float

    // allocate temporary buffer for this purposes
    float complex *tmp_compare_buff_base = malloc(n_points * sizeof(float complex));
    float *tmp_compare_buff = (float *)tmp_compare_buff_base;
    __fp16 *out_buff_ptr = (__fp16 *)fft_output_buff;

    for(uint32_t i=0; i<n_points; i++)
    {
        *tmp_compare_buff++ = (float)(*(__fp16 *)&out_buff_ptr[0]);     // real part
        *tmp_compare_buff++ = (float)(*(__fp16 *)&out_buff_ptr[1]);     // imag part
        out_buff_ptr+=2;
    }

    SNR = calculate_SNR_sf(ref_data, tmp_compare_buff_base, n_points);

    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);
    // -----------------------------------------------

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");
    qhdsp_hvx_c1difft_ahf(fft_output_buff, n_points, twiddles, ifft_output_buff);

    // For verification purposes, to "typecast" of IFFT outputs from resulting half-precision
    // float to single-precision float
    tmp_compare_buff = (float *)tmp_compare_buff_base;
    out_buff_ptr = (__fp16 *)ifft_output_buff;

    for(uint32_t i=0; i<n_points; i++)
    {
        *tmp_compare_buff++ = (float)(*(__fp16 *)&out_buff_ptr[0]);     // real part
        *tmp_compare_buff++ = (float)(*(__fp16 *)&out_buff_ptr[1]);     // imag part
        out_buff_ptr+=2;
    }

    // for comparison with inputs, use original data in single-precision IEEE float format
    // (input_test_data_ptrs) - since it is starting from block size 64, in order to get
    // proper input data, subtract 6 (log2(64)) from log2(fft_window_size).
    SNR = calculate_SNR_sf(input_test_data_ptrs[log2N-6], tmp_compare_buff_base, n_points);

    free(tmp_compare_buff_base);

    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);
    // -----------------------------------------------
}

void bench(const qhl_cfloat16_t *input_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    qhl_cfloat16_t *out_buff_ptr = fft_output_buff;

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)input_data, n_points*sizeof(qhl_cfloat16_t));

        measurement_start();
        qhdsp_hvx_c1dfft_ahf((qhl_cfloat16_t *)input_data, n_points, twiddles, out_buff_ptr);
        measurement_finish();

        cpc += measurement_get_cycles();
    }

    cpc /= NUM_FFT_CALLS;
    printf("    [num cycles]:\t%llu CPC | inf MPS << divide by nr of exec. \n", (uint64_t)cpc);
    // -----------------------------------------------

    cpc = 0.0;

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)fft_output_buff, n_points*sizeof(qhl_cfloat16_t));

        measurement_start();
        qhdsp_hvx_c1difft_ahf(fft_output_buff, n_points, twiddles, ifft_output_buff);
        measurement_finish();
        cpc += measurement_get_cycles();
    }

    cpc /= NUM_FFT_CALLS;
    printf("    [num cycles]:\t%llu CPC | inf MPS << divide by nr of exec. \n", (uint64_t)cpc);
    // -----------------------------------------------
}

int main(int argc, char const *argv[])
{
    uint32_t i = 0;

    //performance_high();
    for(uint32_t fft_window_size = MIN_FFT_WINDOW_SIZE; fft_window_size <= MAX_FFT_WINDOW_SIZE; fft_window_size*=2)
    {
        printf("\n----------------------------------------\n");
        printf("Benchmark for FFT (complex), num points: %lu\n", fft_window_size);
        printf("----------------------------------------\n");

        init(fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size), input_test_data_ptrs[i]);     // generate twiddles

        test(input_data_aligned, ref_test_data_ptrs[i], fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));
        bench(input_data_aligned, fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));

        cleanup();  // free twiddle buffer

        printf("----------------------------------------\n");
        i++;
    }
    //performance_normal();

    return 0;
}

#else /* __HEXAGON_ARCH__ >= 68 */
#include <stdio.h>
int main()
{
    printf("Not supported!\n");
    return 0;
}
#endif /* __HEXAGON_ARCH__ >= 68 */
