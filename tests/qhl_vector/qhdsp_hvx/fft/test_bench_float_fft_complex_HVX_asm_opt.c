/**=============================================================================
@file
    test_bench_float_fft_complex.c

@brief
    Test and bench for float point complex 2^N FFT and IFFT routines - 1D.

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

cfloat_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE];
cfloat_a128_t fft_temp_output_buff[MAX_FFT_WINDOW_SIZE];

cfloat_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE];
float complex *input_data_aligned;

unsigned int *twiddles_opt; //Used in optimised FFT calculation


float complex *twiddles; //Used in IFFT calculation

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
    twiddles_opt = memalign(128, ((3*n_points+(2*n_points)/32) * sizeof(unsigned int)));
    twiddles = memalign(128, n_points * sizeof(float complex));
    input_data_aligned = memalign(128, n_points * sizeof(float complex));

    qhdsp_hvx_fft_gen_twiddles_complex_acqf32(twiddles_opt, n_points);  //generate the twiddle factor tables for FFT calculation
    qhdsp_hvx_fft_gen_twiddles_complex_acf(twiddles, n_points, log2N);        //generate the twiddle factor tables for IFFT calculation

    // copy input data to aligned input buffer
    memcpy(input_data_aligned, input, n_points * sizeof(float complex));
}

void cleanup()
{
    free(twiddles_opt);
    free(twiddles);
    free(input_data_aligned);
}

void test(const float complex *input_data, float complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    float SNR;

    // -----------------------------------------------
    // FFT C
    printf("FFT ASM, qhdsp_hvx_c1dfft_af_asm_opt():\n");

    float complex *out_buff_ptr = fft_output_buff;
    float complex *temp_out_buff_ptr = fft_temp_output_buff;

    qhdsp_hvx_c1dfft_af_asm_opt((float complex *)input_data, n_points, (const float *)twiddles_opt, out_buff_ptr, temp_out_buff_ptr);
    SNR = calculate_SNR_sf(ref_data, (float complex*)fft_output_buff, n_points);
    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);

    // -----------------------------------------------
    // IFFT C
    printf("IFFT ASM, qhdsp_hvx_c1difft_af():\n");
    qhdsp_hvx_c1difft_af(fft_output_buff, n_points, twiddles, ifft_output_buff);

    SNR = calculate_SNR_sf((float complex*)input_data, ifft_output_buff, n_points);
    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);
    // -----------------------------------------------
}

void bench(const float complex *input_data, float complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    // -----------------------------------------------
    // FFT C
    printf("FFT ASM, qhdsp_hvx_c1dfft_af_asm_opt():\n");

    float complex *out_buff_ptr = fft_output_buff;
    float complex *temp_out_buff_ptr = fft_temp_output_buff;

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)input_data, n_points*sizeof(float complex));

        measurement_start();
        qhdsp_hvx_c1dfft_af_asm_opt((float complex *)input_data, n_points, (const float *)twiddles_opt, out_buff_ptr, temp_out_buff_ptr);
        measurement_finish();

        cpc += measurement_get_cycles();
    }

    cpc /= NUM_FFT_CALLS;
    printf("    [num cycles]:\t%llu CPC | inf MPS << divide by nr of exec. \n", (uint64_t)cpc);
    // -----------------------------------------------

    cpc = 0.0;

    // -----------------------------------------------
    // IFFT C
    printf("IFFT ASM, qhdsp_hvx_c1difft_af():\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        hexagon_buffer_cleaninv((uint8_t *)fft_output_buff, n_points*sizeof(float complex));

        measurement_start();
        qhdsp_hvx_c1difft_af(fft_output_buff, n_points, twiddles, ifft_output_buff);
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

#else /* __HEXAGON_ARCH__ >= 68 */
#include <stdio.h>
int main()
{
    printf("HVX float is not supported for this architecture.\n");
    return 0;
}
#endif /* __HEXAGON_ARCH__ >= 68 */
