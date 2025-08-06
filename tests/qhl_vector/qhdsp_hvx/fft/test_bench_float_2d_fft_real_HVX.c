/**=============================================================================
@file
    test_bench_float_2d_fft_real_HVX.c

@brief
    Test and bench for real 2^N FFT and IFFT routines - 2D.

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

float complex *fft_output_buff = NULL;
float *input_data_aligned = NULL;
float *ifft_output_buff = NULL;
float complex *ref_data = NULL;

float complex *twiddle1, *twiddle2;

char input_file_path[512];
char dut_file_path[512];
char ref_file_path[512];
char c_fft_window_size[20];
uint32_t fft_window_size = 1024;        // default
static uint32_t dut_file_provided = 0;         // optional

FILE *fp_in, *fp_dut, *fp_ref;

void print_usage()
{
    printf("-----------------------------------------------------------------------------\n");
    printf("2D FFT test bench\n");
    printf("-----------------------------------------------------------------------------\n");
    printf("Author: QHML team.\n");
    printf("January 17th 2020.\n");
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

    fft_output_buff = memalign(128, MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE*sizeof(float complex));
    input_data_aligned = memalign(128, MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE*sizeof(float));
    ifft_output_buff = memalign(128, MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE*sizeof(float));
    ref_data = memalign(128, MAX_FFT_WINDOW_SIZE*MAX_FFT_WINDOW_SIZE*sizeof(float complex));
	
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
    float *p_in_data = input_data_aligned;
    float complex *p_ref_data = ref_data;

    for(uint32_t i=0; i<n_points; i++)
    {
        fread(p_in_data, sizeof(float), n_points, fp_in);
        fread(p_ref_data, sizeof(float complex), n_points, fp_ref);

        p_in_data+=n_points;
        p_ref_data+=n_points;
    }

    fclose(fp_in);
    fclose(fp_ref);


    twiddle1 = memalign(128, n_points * sizeof(float complex));
    twiddle2 = memalign(128, n_points * sizeof(float complex) / 2);

    qhdsp_hvx_2D_fft_gen_twiddles_real_acf(twiddle1, twiddle2, n_points, log2N);
}

void cleanup()
{
    free(fft_output_buff);
    free(input_data_aligned);
    free(ifft_output_buff);
    free(ref_data);
	
    free(twiddle1);
    free(twiddle2);
}

void test(const float *input_data, float complex *ref_data, uint32_t n_points, uint32_t log2N)
{
    float SNR;

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    qhdsp_hvx_r2dfft_af(input_data, n_points, twiddle1, twiddle2, fft_output_buff);
    SNR = calculate_SNR_sf(ref_data, (float complex*)fft_output_buff, n_points*n_points);
    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);

    if(dut_file_provided == 1)
    {
        float complex *fft_out_data = fft_output_buff;

        fp_dut = fopen(dut_file_path, "wb");
        if(fp_dut==NULL)
        {
            printf("\nCannot open output DUT file!\n");
            exit(-1);
        }

        for(uint32_t i=0; i<n_points; i++)
        {
            fwrite(fft_out_data, sizeof(float complex), n_points, fp_dut);
            fft_out_data+=n_points;
        }

        fclose(fp_dut);
    }

    // -----------------------------------------------

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");

    qhdsp_hvx_r2difft_af(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff);
    SNR = calculate_SNR_sf((float complex*)input_data, (float complex*)ifft_output_buff, n_points*n_points/2);
    printf("SNR [accuracy]:\t\t%.1f dB\n", SNR);

    // -----------------------------------------------
}

void bench(const float *input_data, uint32_t n_points, uint32_t log2N)
{
    double cpc = 0.0;

    hexagon_buffer_cleaninv((uint8_t *)input_data, n_points*n_points*sizeof(float));

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        measurement_start();
        qhdsp_hvx_r2dfft_af(input_data, n_points, twiddle1, twiddle2, fft_output_buff);
        measurement_finish();

        cpc += measurement_get_cycles();
    }

    cpc /= NUM_FFT_CALLS;
    printf("    [num cycles]:\t%llu CPC | inf MPS << divide by nr of exec. \n", (uint64_t)cpc);
    // -----------------------------------------------

    cpc = 0.0;

    hexagon_buffer_cleaninv((uint8_t *)fft_output_buff, n_points*n_points*sizeof(float complex));

    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");

    for(uint32_t i=0; i<NUM_FFT_CALLS; i++)
    {
        measurement_start();
        qhdsp_hvx_r2difft_af(fft_output_buff, n_points, twiddle1, twiddle2, ifft_output_buff);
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

    test((const float *)input_data_aligned, (float complex *)ref_data, fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));
    bench((const float *)input_data_aligned, fft_window_size, (uint32_t)qhmath_log2_f(fft_window_size));

    cleanup();  // free twiddle buffer

    printf("----------------------------------------\n");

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
