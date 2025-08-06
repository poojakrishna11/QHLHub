/**=============================================================================
@file
    test_bench_fxp_fft_real.c

@brief
    Test and bench for real 2^N FFT and IFFT routines - 1D.

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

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
#include "qhl_common.h"     // measurements

#define MIN_FFT_WINDOW_SIZE                 128
#define MAX_FFT_WINDOW_SIZE                 8192

#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS                       1000
#else
#define NUM_FFT_CALLS                       10
#endif

int64_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
uint8_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];
uint8_t *input_data_aligned;
int32_t *twiddle1, *twiddle2;

uint8_t *input_test_data_ptrs[] =
{
    fxp_fft_real_HVX_test_x128,
    fxp_fft_real_HVX_test_x256,
    fxp_fft_real_HVX_test_x512,
    fxp_fft_real_HVX_test_x1024,
    fxp_fft_real_HVX_test_x2048,
    fxp_fft_real_HVX_test_x4096,
    fxp_fft_real_HVX_test_x8192
};

int complex* ref_test_data_ptrs[] =
{
    fxp_fft_real_HVX_test_y128,
    fxp_fft_real_HVX_test_y256,
    fxp_fft_real_HVX_test_y512,
    fxp_fft_real_HVX_test_y1024,
    fxp_fft_real_HVX_test_y2048,
    fxp_fft_real_HVX_test_y4096,
    fxp_fft_real_HVX_test_y8192
};

void init(uint32_t n_points, uint32_t log2N, uint8_t *input)
{
    twiddle1 = memalign(128, n_points * sizeof(int32_t) / 2);
    twiddle2 = memalign(128, n_points * sizeof(int32_t) / 2);
    input_data_aligned = memalign(128, n_points * sizeof(uint8_t));

    qhdsp_hvx_fft_gen_twiddles_real_ach(twiddle1, twiddle2, n_points, log2N);

    // copy input data to aligned input buffer
    memcpy(input_data_aligned, input, n_points * sizeof(uint8_t));
}

void cleanup()
{
    free(twiddle1);
    free(twiddle2);
    free(input_data_aligned);
}

void test(const uint8_t *input_data, int complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    float SNR;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");
    qhdsp_hvx_acw_r1dfft_aub(input_data_aligned, n_points, twiddle1, twiddle2, fft_output_buff);
    SNR = calculate_SNR32(ref_data, (int complex*)fft_output_buff, n_points);

    printf("SNR [accuracy]:\t\t%.1f dB (out of 192.0dB max)\n", SNR);

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");
    qhdsp_hvx_aub_r1difft_acw(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff);
    SNR = calculate_SNR8((const char complex*)input_data, (char complex*)ifft_output_buff, n_points/2);

    printf("SNR [accuracy]:\t\t%.1f dB (out of 48.0dB max)\n", SNR);
    // -----------------------------------------------
}

void bench(const uint8_t *input_data, int complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        measurement_start();
        qhdsp_hvx_acw_r1dfft_aub(input_data_aligned, n_points, twiddle1, twiddle2, fft_output_buff);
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
        qhdsp_hvx_aub_r1difft_acw(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff);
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
        printf("Benchmark for FFT (real), num points: %lu\n", fft_window_size);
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

