/**=============================================================================
@file
    test_bench_fxp_fft_complex.c

@brief
    Test and bench for complex 2^N FFT and IFFT routines - 1D.

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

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
#include "qhl_common.h"     // measurements

#define MIN_FFT_WINDOW_SIZE                 64
#define MAX_FFT_WINDOW_SIZE                 4096

#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS                       1000
#else
#define NUM_FFT_CALLS                       10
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

void init(uint32_t n_points, uint32_t log2N, char complex *input)
{
    twiddles = memalign(128, n_points * sizeof(int32_t));
    input_data_aligned = memalign(128, n_points * sizeof(char complex));
    qhdsp_hvx_fft_gen_twiddles_complex_ach(twiddles, n_points, log2N);

    // copy input data to aligned input buffer
    memcpy(input_data_aligned, input, n_points * sizeof(char complex));
}

void cleanup()
{
    free(twiddles);
    free(input_data_aligned);
}

void test(const char complex *input_data, int complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    float SNR;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    int64_t *out_buff_ptr = fft_output_buff;

    qhdsp_hvx_acw_c1dfft_acub((uint16_t *)input_data, n_points, twiddles, out_buff_ptr);
    SNR = calculate_SNR32(ref_data, (int complex*)fft_output_buff, n_points);
    printf("SNR [accuracy]:\t\t%.1f dB (out of 192.0dB max)\n", SNR);
    // -----------------------------------------------

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");
    qhdsp_hvx_acub_c1difft_acw(fft_output_buff, n_points, twiddles, ifft_output_buff);

    SNR = calculate_SNR8(input_data, (char complex*)ifft_output_buff, n_points);
    printf("SNR [accuracy]:\t\t%.1f dB (out of 48.0dB max)\n", SNR);
    // -----------------------------------------------
}

void bench(const char complex *input_data, int complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    int64_t *out_buff_ptr = fft_output_buff;

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        measurement_start();
        qhdsp_hvx_acw_c1dfft_acub((uint16_t *)input_data, n_points, twiddles, out_buff_ptr);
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
        measurement_start();
        qhdsp_hvx_acub_c1difft_acw(fft_output_buff, n_points, twiddles, ifft_output_buff);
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
        bench(input_data_aligned, ref_test_data_ptrs[i], fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));

        cleanup();  // free twiddle buffer

        printf("----------------------------------------\n");
        i++;
    }
    //performance_normal();

    return 0;
}

