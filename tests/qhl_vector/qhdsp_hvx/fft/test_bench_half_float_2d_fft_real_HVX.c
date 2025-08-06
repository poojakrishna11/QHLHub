/**=============================================================================
@file
    test_bench_half_float_2d_fft_real_HVX.c

@brief
    Test and bench for half precision float point real 2^N FFT and IFFT routines - 2D.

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
#include "qhdsp_test_common.h"
#include "qhdsp_hvx.h"
#include "qhdsp_hvx_common.h"
#include "qhl_common.h"     // measurements

#define MAX_FFT_WINDOW_SIZE                 4096

#ifdef RUN_ON_ADSP
#define NUM_FFT_CALLS                       100
#else
#define NUM_FFT_CALLS                       10
#endif

qhl_cfloat16_a128_t fft_output_buff[MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE];

// *2 in order to be able to read original float data here (for comparison)
__fp16_a128_t input_data_aligned[MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE*2];

__fp16_a128_t ifft_output_buff[MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE];
float complex ref_data[MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE];
qhl_cfloat16_t *twiddle1, *twiddle2;

char input_file_path[512];
char dut_file_path[512];
char ref_file_path[512];
char c_fft_window_size[20];
uint32_t fft_window_size = 1024;        // default
static uint32_t dut_file_provided = 0;         // optional


//  // theoretical FFT max output range when input is -1.0 to 1.0
//  // given numbers for FFT window sizes 128->2k
//  float max_output_ranges[] =
//  {
//      (float)(1 << (uint32_t)(2* 7)),     // pow(2,2*log2( 128))
//      (float)(1 << (uint32_t)(2* 8)),
//      (float)(1 << (uint32_t)(2* 9)),
//      (float)(1 << (uint32_t)(2*10)),
//      (float)(1 << (uint32_t)(2*11))
//  };
//
//  // half-precision float point format ranges:
//  // fractional numbers: -2048.0 -> 2048.0
//  // integers: up to 65519
//  // leave range of outputs up to 32k
//
//  float max_power_of_2_in_hf = 32768.0;
//
//  float scale_factors[] =
//  {
//      max_power_of_2_in_hf/max_output_ranges[0],
//      max_power_of_2_in_hf/max_output_ranges[1],
//      max_power_of_2_in_hf/max_output_ranges[2],
//      max_power_of_2_in_hf/max_output_ranges[3],
//      max_power_of_2_in_hf/max_output_ranges[4]
//  };

__fp16 scale_factors[] =
{
    (__fp16)(32768.0/(float)(1 << (uint32_t)(2* 7))),
    (__fp16)(32768.0/(float)(1 << (uint32_t)(2* 8))),
    (__fp16)(32768.0/(float)(1 << (uint32_t)(2* 9))),
    (__fp16)(32768.0/(float)(1 << (uint32_t)(2*10))),
    (__fp16)(32768.0/(float)(1 << (uint32_t)(2*11)))
};

__fp16 recip_scale_factors[] =
{
    (__fp16)((float)(1 << (uint32_t)(2* 7))/32768.0),
    (__fp16)((float)(1 << (uint32_t)(2* 8))/32768.0),
    (__fp16)((float)(1 << (uint32_t)(2* 9))/32768.0),
    (__fp16)((float)(1 << (uint32_t)(2*10))/32768.0),
    (__fp16)((float)(1 << (uint32_t)(2*11))/32768.0)
};

FILE *fp_in, *fp_dut, *fp_ref;

void print_usage()
{
    printf("-----------------------------------------------------------------------------\n");
    printf("2D FFT test bench\n");
    printf("-----------------------------------------------------------------------------\n");
    printf("Author: QHML team.\n");
    printf("February 3rd 2020.\n");
    printf("-----------------------------------------------------------------------------\n");
    printf("Usage: -i<INPUT_FILE_PATH -r<REF_FILE_PATH> <optional flags>\n");
    printf("Optional flags:");
    printf("\n\t\t: -w<FFT_WINDOW_SIZE>; valid options: 128->4k (power of 2).");
    printf("\n\t\t: -d<DUT_FILE_PATH");
    printf("\n-----------------------------------------------------------------------------\n");
}

void parse_command_line(int argc, char **argv)
{
    uint32_t i;
    uint32_t j;

    for(i = 0; i < argc; i++)
    {
        if( strncmp( argv[i], "-i", 2 ) == 0 )
        {
            j = 2;

            while(argv[i][j]!='\0')
            {
                input_file_path[j-2] = argv[i][j];
                j++;
            }
        }
        if( strncmp( argv[i], "-d", 2 ) == 0 )
        {
            dut_file_provided = 1;
            j = 2;

            while(argv[i][j]!='\0')
            {
                dut_file_path[j-2] = argv[i][j];
                j++;
            }
        }
        if( strncmp( argv[i], "-r", 2 ) == 0 )
        {
            j = 2;

            while(argv[i][j]!='\0')
            {
                ref_file_path[j-2] = argv[i][j];
                j++;
            }
        }
        if( strncmp( argv[i], "-w", 2 ) == 0 )
        {
            j = 2;

            while(argv[i][j]!='\0')
            {
                c_fft_window_size[j-2] = argv[i][j];
                j++;
            }

            fft_window_size = atoi(c_fft_window_size);
        }
    }
}

void init(uint32_t n_points, uint32_t log2N)
{
    fp_in = fopen(input_file_path, "rb");
    if(fp_in==NULL)
    {
        printf("\nInput file doesn't exist!\n");
        exit(-1);
    }
    fp_ref = fopen(ref_file_path, "rb");
    if(fp_ref==NULL)
    {
        printf("\nCannot open output REF file!\n");
        exit(-1);
    }

    // read input & ref data
    __fp16 *p_in_data = input_data_aligned;
    float complex *p_ref_data = ref_data;
    float in_data_val;

    for(uint32_t i=0; i<n_points; i++)
    {
        for(uint32_t j=0; j<n_points; j++)
        {
            fread(&in_data_val, sizeof(float), 1, fp_in);
            *p_in_data++ = (__fp16)in_data_val;
        }
        fread(p_ref_data, sizeof(float complex), n_points, fp_ref);

        p_ref_data+=n_points;
    }

    fclose(fp_in);
    fclose(fp_ref);


    twiddle1 = memalign(128, n_points * sizeof(qhl_cfloat16_t));
    twiddle2 = memalign(128, n_points * sizeof(qhl_cfloat16_t) / 2);

    qhdsp_hvx_2D_fft_gen_twiddles_real_achf(twiddle1, twiddle2, n_points, log2N);
}

void cleanup()
{
    free(twiddle1);
    free(twiddle2);
}

void test(const __fp16 *input_data, float complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    float SNR;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");
    qhdsp_hvx_r2dfft_ahf(input_data, n_points, twiddle1, twiddle2, fft_output_buff, (const __fp16 *)&scale_factors[log2N-7]);

    // For verification purposes, to "typecast" of FFT outputs from resulting half-precision
    // float to single-precision float

    // allocate temporary buffer for this purposes
    float complex *tmp_compare_buff_base = malloc(n_points * n_points * sizeof(float complex));
    float *tmp_compare_buff = (float *)tmp_compare_buff_base;
    __fp16 *out_buff_ptr = (__fp16 *)fft_output_buff;

    for(uint32_t i=0; i<n_points*n_points; i++)
    {
        *tmp_compare_buff++ = (float)(*(__fp16 *)&out_buff_ptr[0]);     // real part
        *tmp_compare_buff++ = (float)(*(__fp16 *)&out_buff_ptr[1]);     // imag part
        out_buff_ptr+=2;
    }

    // since input data was scaled down, scale reference FFT output data for comparison
    for(uint32_t i=0; i<n_points*n_points; i++)
    {
        ref_data[i] *= scale_factors[log2N-7];
    }

    SNR = calculate_SNR_sf(ref_data, tmp_compare_buff_base, n_points*n_points);
    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);

    if(dut_file_provided == 1)
    {
        qhl_cfloat16_t *fft_out_data = fft_output_buff;

        fp_dut = fopen(dut_file_path, "wb");
        if(fp_dut==NULL)
        {
            printf("\nCannot open output DUT file!\n");
            exit(-1);
        }

        for(uint32_t i=0; i<n_points; i++)
        {
            fwrite(fft_out_data, sizeof(qhl_cfloat16_t), n_points, fp_dut);
            fft_out_data+=n_points;
        }

        fclose(fp_dut);
    }

    // -----------------------------------------------

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");

    qhdsp_hvx_r2difft_ahf(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff, (const __fp16 *)&recip_scale_factors[log2N-7]);

    // For verification purposes, to "typecast" of IFFT outputs from resulting half-precision
    // float to single-precision float
    tmp_compare_buff = (float *)tmp_compare_buff_base;
    out_buff_ptr = (__fp16 *)ifft_output_buff;

    for(uint32_t i=0; i<n_points*n_points; i++)
    {
        *tmp_compare_buff++ = (float)(*(__fp16 *)out_buff_ptr++);
    }

    // for comparison with inputs, use original data in single-precision IEEE float format
    fp_in = fopen(input_file_path, "rb");

    // read input data
    float *p_in_data = (float *)input_data_aligned;

    for(uint32_t i=0; i<n_points; i++)
    {
        fread(p_in_data, sizeof(float), n_points, fp_in);

        p_in_data+=n_points;
    }

    fclose(fp_in);

    SNR = calculate_SNR_sf((float complex*)input_data_aligned, (float complex*)tmp_compare_buff_base, n_points*n_points/2);
    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);

    // -----------------------------------------------

    free(tmp_compare_buff_base);
}

void bench(const __fp16 *input_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    hexagon_buffer_cleaninv((uint8_t *)input_data, n_points*n_points*sizeof(__fp16));

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        measurement_start();
        qhdsp_hvx_r2dfft_ahf(input_data, n_points, twiddle1, twiddle2, fft_output_buff, (const __fp16 *)&scale_factors[log2N-7]);
        measurement_finish();

        cpc += measurement_get_cycles();
    }

    cpc /= NUM_FFT_CALLS;
    printf("    [num cycles]:\t%llu CPC | inf MPS << divide by nr of exec. \n", (uint64_t)cpc);
    // -----------------------------------------------

    cpc = 0.0;

    hexagon_buffer_cleaninv((uint8_t *)fft_output_buff, n_points*n_points*sizeof(qhl_cfloat16_t));

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        measurement_start();
        qhdsp_hvx_r2difft_ahf(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff, (const __fp16 *)&recip_scale_factors[log2N-7]);
        measurement_finish();

        cpc += measurement_get_cycles();
    }

    cpc /= NUM_FFT_CALLS;
    printf("    [num cycles]:\t%llu CPC | inf MPS << divide by nr of exec. \n", (uint64_t)cpc);
    // -----------------------------------------------
}

int main(int argc, char *argv[])
{
    //performance_high();

    if(argc<3)
    {
        print_usage();
        return -1;
    }

    parse_command_line(argc, argv);

    printf("\n----------------------------------------\n");
    printf("Benchmark for 2D FFT (real), num points: %lu\n", fft_window_size);
    printf("----------------------------------------\n");

    init(fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));     // generate twiddles

    test((const __fp16 *)input_data_aligned, (float complex *)ref_data, fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));
    bench((const __fp16 *)input_data_aligned, fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));

    cleanup();  // free twiddle buffer

    printf("----------------------------------------\n");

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
