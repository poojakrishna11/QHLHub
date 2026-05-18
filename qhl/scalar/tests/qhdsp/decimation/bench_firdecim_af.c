// Auto-generated from test_bench_firdecim_af.c: benchmark-only split
#include <stdio.h>
#include <string.h>
#if __hexagon__
#include <qhmath.h>
#include <qhcomplex.h>
#endif
#include "qhl_common.h"
#include "../common/wav_file_handle.h"
#include "qhdsp.h"
#include "test_data/coeffs/fir_coeffs_deci_f.h"

#define BLOCK_SIZE 64
#define NUM_FILT_TAPS 64

static char input_file_path[512];
static char dut_file_path[512];
static unsigned int chosen_decimation_factor = 2;

static float input_buff_f[BLOCK_SIZE+NUM_FILT_TAPS-1];
static float delay_buff_f[BLOCK_SIZE+NUM_FILT_TAPS-1];
static float output_buff_f[BLOCK_SIZE];
static float *filter_coeffs_ptr_f;

int main(void)
{
    FILE *fp_in = NULL, *fp_dut = NULL;
    wav_header input_wav_hdr, dut_wav_hdr;
    unsigned int num_input_samples = 0;
    unsigned short dut_audio_fmt = 0;
    double cpc_org = 0.0, cpc_opt = 0.0;

    performance_high();

#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(dut_file_path,   "/vendor/qhl/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_FIR_deci_DUT.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(dut_file_path,   "../scalar/tests/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_FIR_deci_DUT.wav");
#endif

    filter_coeffs_ptr_f = fir_coeffs_12kHz_LP_64taps_f;

    fp_in = fopen(input_file_path, "rb");
    if (!fp_in) { printf("\nInput file doesn't exist!\n"); return -1; }

    fp_dut = fopen(dut_file_path, "wb");
    if (!fp_dut) { printf("\nCannot open output DUT file!\n"); return -1; }

    fread(&input_wav_hdr, sizeof(input_wav_hdr), 1, fp_in);

    num_input_samples = wav_header_get_num_samples(&input_wav_hdr);
    dut_audio_fmt     = input_wav_hdr.audio_format;

    wav_header_create(&dut_wav_hdr,
                      input_wav_hdr.num_channels,
                      input_wav_hdr.sample_rate/ chosen_decimation_factor,
                      input_wav_hdr.bits_per_sample,
                      num_input_samples/ chosen_decimation_factor,
                      dut_audio_fmt);
    fwrite(&dut_wav_hdr, sizeof(dut_wav_hdr), 1, fp_dut);

    if (input_wav_hdr.audio_format == AUDIO_FMT_IEEE_Float_pt) {
        memset(delay_buff_f, 0, (NUM_FILT_TAPS+BLOCK_SIZE-1)*sizeof(float));
        memset(input_buff_f, 0, (BLOCK_SIZE+NUM_FILT_TAPS-1)*sizeof(float));

        for (unsigned int i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
            fread(&input_buff_f[NUM_FILT_TAPS-1], input_wav_hdr.bits_per_sample / 8, BLOCK_SIZE, fp_in);

            // Original FIR
            measurement_start();
            qhdsp_firdecim_af(&input_buff_f[NUM_FILT_TAPS-1], delay_buff_f, filter_coeffs_ptr_f,
                              NUM_FILT_TAPS, BLOCK_SIZE, chosen_decimation_factor, output_buff_f);
            measurement_finish();
            cpc_org += (double)(measurement_get_cycles());

            // Optimized FIR
            measurement_start();
            qhdsp_firdecim_af_opt(input_buff_f, filter_coeffs_ptr_f, NUM_FILT_TAPS, BLOCK_SIZE,
                                  chosen_decimation_factor, output_buff_f);
            measurement_finish();
            cpc_opt += (double)(measurement_get_cycles());

            fwrite(&output_buff_f, dut_wav_hdr.bits_per_sample / 8, BLOCK_SIZE/ chosen_decimation_factor, fp_dut);
        }
        cpc_org /= (double)(num_input_samples / BLOCK_SIZE);
        cpc_opt /= (double)(num_input_samples / BLOCK_SIZE);

        printf("FIR DECIMATION float benchmark:\n");
        printf(" [num cycles (Original) ]:\t%.2lf CPC\n", cpc_org);
        printf(" [num cycles (Optimized)]:\t%.2lf CPC\n", cpc_opt);
    } else {
        return -1;
    }

    fclose(fp_in);
    fclose(fp_dut);
    performance_normal();
    return 0;
}
