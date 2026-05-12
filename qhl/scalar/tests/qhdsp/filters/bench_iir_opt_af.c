// Auto-generated from test_bench_iir_opt_af.c: benchmark-only split
// Focus: measure cycles for C and ASM IIR chains; no REF/SNR handling.

#include <stdio.h>
#include <string.h>
#if __hexagon__
#include <qhmath.h>
#include <qhcomplex.h>
#include <hexagon_cache.h>
#endif
#include "qhl_common.h"
#include "../common/wav_file_handle.h"
#include "qhdsp_iir.h"
#include "qhdsp.h"
#include "test_data/coeffs/iir_coeffs_f.h"

#define BLOCK_SIZE 64
#define NUM_BIQUADS 5

static char input_file_path[512];
static char dut_file_path_C[512];
static char dut_file_path_ASM[512];

static float input_buff_f_C[BLOCK_SIZE];
static float input_buff_f_ASM[BLOCK_SIZE];
static float output_buff_f_C[BLOCK_SIZE];
static float output_buff_f_ASM[BLOCK_SIZE];
static float *filter_coeffs_ptr_f;
static float biquad_filter_states_f_C[NUM_BIQUADS][4];
static float_a8_t biquad_filter_states_f_ASM[NUM_BIQUADS][4];

int main(void)
{
    FILE *fp_in = NULL, *fp_dut_C = NULL, *fp_dut_ASM = NULL;
    wav_header in_hdr, dut_hdr;
    uint32_t num_input_samples = 0;
    uint16_t dut_fmt = 0;
    double cpc_C = 0.0, cpc_ASM = 0.0;

    filter_coeffs_ptr_f = *iir_coeffs_2kHz_LP_f;

#ifndef SIM_RUN
    strcpy(input_file_path,   "/vendor/qhl/qhdsp/filters/test_data/inputs/White_noise_m6dBFs_2s_1ch_48000_float.wav");
    strcpy(dut_file_path_C,   "/vendor/qhl/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_IIR_LPF_2kHz_DUT_C.wav");
    strcpy(dut_file_path_ASM, "/vendor/qhl/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_IIR_LPF_2kHz_DUT_ASM.wav");
#else
    strcpy(input_file_path,   "../scalar/tests/qhdsp/filters/test_data/inputs/White_noise_m6dBFs_2s_1ch_48000_float.wav");
    strcpy(dut_file_path_C,   "../scalar/tests/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_IIR_LPF_2kHz_DUT_C.wav");
    strcpy(dut_file_path_ASM, "../scalar/tests/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_IIR_LPF_2kHz_DUT_ASM.wav");
#endif

    fp_in = fopen(input_file_path, "rb");
    if (!fp_in) { printf("\nInput file doesn't exist!\n"); return -1; }

    fp_dut_C = fopen(dut_file_path_C, "wb");
    if (!fp_dut_C) { printf("\nCannot open output DUT C file!\n"); return -1; }

    fp_dut_ASM = fopen(dut_file_path_ASM, "wb");
    if (!fp_dut_ASM) { printf("\nCannot open output DUT ASM file!\n"); return -1; }

    fread(&in_hdr, sizeof(in_hdr), 1, fp_in);

    num_input_samples = wav_header_get_num_samples(&in_hdr);
    dut_fmt = in_hdr.audio_format;

    wav_header_create(&dut_hdr, in_hdr.num_channels, in_hdr.sample_rate,
                      in_hdr.bits_per_sample, num_input_samples, dut_fmt);
    fwrite(&dut_hdr, sizeof(dut_hdr), 1, fp_dut_C);
    fwrite(&dut_hdr, sizeof(dut_hdr), 1, fp_dut_ASM);

    if (in_hdr.audio_format == AUDIO_FMT_IEEE_Float_pt) 
	{
        memset(biquad_filter_states_f_C,   0, (NUM_BIQUADS*4)*sizeof(float));
        memset(biquad_filter_states_f_ASM, 0, (NUM_BIQUADS*4)*sizeof(float));

        for (uint32_t i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
            fread(&input_buff_f_C, in_hdr.bits_per_sample/8, BLOCK_SIZE, fp_in);
            memcpy((void*)&input_buff_f_ASM, (const void*)&input_buff_f_C, BLOCK_SIZE*sizeof(float));

            // C chain timing
#if __hexagon__
            hexagon_buffer_cleaninv((uint8_t*)input_buff_f_C, BLOCK_SIZE*sizeof(float));
#endif
            measurement_start();
            iir2_typeI_cn(input_buff_f_C, output_buff_f_C, filter_coeffs_ptr_f,
                           *biquad_filter_states_f_C, BLOCK_SIZE);
            for (int j = 1; j < NUM_BIQUADS; ++j) {
                iir2_typeI_cn(output_buff_f_C, output_buff_f_C, filter_coeffs_ptr_f + 5*j,
                               *biquad_filter_states_f_C + 4*j, BLOCK_SIZE);
            }
            measurement_finish();
            cpc_C += (double)measurement_get_cycles();

            // ASM chain timing
#if __hexagon__
            hexagon_buffer_cleaninv((uint8_t*)input_buff_f_ASM, BLOCK_SIZE*sizeof(float));
#endif
            measurement_start();
            qhdsp_iir_af_opt(input_buff_f_ASM, output_buff_f_ASM, filter_coeffs_ptr_f,
                              *biquad_filter_states_f_ASM, BLOCK_SIZE);
            for (int j = 1; j < NUM_BIQUADS; ++j) {
                qhdsp_iir_af_opt(output_buff_f_ASM, output_buff_f_ASM, filter_coeffs_ptr_f + 5*j,
                                  *biquad_filter_states_f_ASM + 4*j, BLOCK_SIZE);
            }
            measurement_finish();
            cpc_ASM += (double)measurement_get_cycles();

            fwrite(&output_buff_f_C,   dut_hdr.bits_per_sample/8, BLOCK_SIZE, fp_dut_C);
            fwrite(&output_buff_f_ASM, dut_hdr.bits_per_sample/8, BLOCK_SIZE, fp_dut_ASM);
        }
        cpc_C   /= (double)(num_input_samples / BLOCK_SIZE);
        cpc_ASM /= (double)(num_input_samples / BLOCK_SIZE);

        printf("IIR float benchmark (C vs ASM):\n");
        printf(" C   [num cycles]:\t%.2lf CPC\n", cpc_C);
        printf(" ASM [num cycles]:\t%.2lf CPC\n", cpc_ASM);
    } else {
        return -1;
    }

    fclose(fp_in);
    fclose(fp_dut_C);
    fclose(fp_dut_ASM);
    return 0;
}
