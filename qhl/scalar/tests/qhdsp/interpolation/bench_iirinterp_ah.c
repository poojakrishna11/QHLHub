// Auto-generated from test_bench_iirinterp_ah.c: benchmark-only split
#include <stdio.h>
#include <string.h>
#include "qhmath.h"
#include "qhl_common.h"
#include "../common/wav_file_handle.h"
#include "qhdsp.h"
#include "test_data/coeffs/iir_coeffs_interp_h.h"

#define BLOCK_SIZE 64
#define NUM_BIQUADS 5
#define INTERPOLATION_FACTOR 2

static char input_file_path[512];
static char ref_file_path[512];

static int16_t input_buff_h[BLOCK_SIZE];
static int16_t output_buff_h[BLOCK_SIZE * INTERPOLATION_FACTOR];
static int16_t *filter_coeffs_ptr_h;
static int64_t biquad_filter_states_h[NUM_BIQUADS][2];

int main(void)
{
    FILE *fp_in = NULL, *fp_dut = NULL;
    wav_header in_hdr, dut_hdr;
    unsigned int num_input_samples = 0;
    unsigned short dut_fmt = 0;
    double cpc = 0.0;

    performance_high();

    filter_coeffs_ptr_h = *iir_coeffs_24kHz_LP_h;

#ifndef SIM_RUN    
    strcpy(input_file_path, "/vendor/qhl/qhdsp/interpolation/test_data/inputs/sine_multitone_1s_1ch_48000_16bPCM.wav");
    strcpy(ref_file_path,   "/vendor/qhl/qhdsp/interpolation/test_data/refs/sine_multitone_1s_1ch_96000_16bPCM_IIR_interp_REF.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/interpolation/test_data/inputs/sine_multitone_1s_1ch_48000_16bPCM.wav");
    strcpy(ref_file_path,   "../scalar/tests/qhdsp/interpolation/test_data/refs/sine_multitone_1s_1ch_96000_16bPCM_IIR_interp_REF.wav");
#endif

    fp_in = fopen(input_file_path, "rb");
    if (!fp_in) { printf("\nInput file doesn't exist!\n"); return -1; }

    fp_dut = fopen(ref_file_path, "wb");
    if (!fp_dut) { printf("\nCannot open output DUT file!\n"); return -1; }

    fread(&in_hdr, sizeof(in_hdr), 1, fp_in);

    num_input_samples = wav_header_get_num_samples(&in_hdr);
    dut_fmt = in_hdr.audio_format;

    wav_header_create(&dut_hdr,
                      in_hdr.num_channels,
                      in_hdr.sample_rate * INTERPOLATION_FACTOR,
                      in_hdr.bits_per_sample,
                      num_input_samples * INTERPOLATION_FACTOR,
                      dut_fmt);
    fwrite(&dut_hdr, sizeof(dut_hdr), 1, fp_dut);

    if (in_hdr.audio_format == AUDIO_FMT_Uncompressed_PCM) {
        if (in_hdr.bits_per_sample == 16) {
            memset(biquad_filter_states_h, 0, (NUM_BIQUADS*2)*sizeof(int64_t));
            for (unsigned int i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
                fread(&input_buff_h, in_hdr.bits_per_sample/8, BLOCK_SIZE, fp_in);
                measurement_start();
                qhdsp_iirinterp_ah(input_buff_h, filter_coeffs_ptr_h, *biquad_filter_states_h,
                                   NUM_BIQUADS, BLOCK_SIZE, INTERPOLATION_FACTOR, output_buff_h);
                measurement_finish();
                cpc += (double)measurement_get_cycles();
                fwrite(&output_buff_h, dut_hdr.bits_per_sample/8, BLOCK_SIZE*INTERPOLATION_FACTOR, fp_dut);
            }
            cpc /= (double)(num_input_samples / BLOCK_SIZE);
            printf("IIR INTERPOLATION fixed-point benchmark:\n");
            printf(" [num cycles]:\t%.2lf CPC\n", cpc);
        } else if (in_hdr.bits_per_sample == 24) {
            int32_t sample;
            for (unsigned int i = 0; i < num_input_samples; ++i) {
                fread(&sample, in_hdr.bits_per_sample/8, 1, fp_in);
                fwrite(&sample, dut_hdr.bits_per_sample/8, 1, fp_dut);
            }
        } else {
            return -1;
        }
    } else {
        return -1;
    }

    fclose(fp_in);
    fclose(fp_dut);
    performance_normal();
    return 0;
}
