// Auto-generated from test_bench_iirdecim_af.c: benchmark-only split
#include <stdio.h>
#include <string.h>
#include "qhmath.h"
#include "qhl_common.h"
#include "../common/wav_file_handle.h"
#include "qhdsp.h"
#include "test_data/coeffs/iir_coeffs_deci_f.h"

#define BLOCK_SIZE 64
#define NUM_BIQUADS 5

static char input_file_path[512];
static char dut_file_path[512];
static unsigned int chosen_decimation_factor = 2;

static float input_buff_f[BLOCK_SIZE];
static float output_buff_f[BLOCK_SIZE];
static float *filter_coeffs_ptr_f;
static float_a8_t biquad_filter_states_f[NUM_BIQUADS][2];

int main(void)
{
    FILE *fp_in = NULL, *fp_dut = NULL;
    wav_header input_wav_hdr, dut_wav_hdr;
    unsigned int num_input_samples = 0;
    unsigned short dut_audio_fmt = 0;
    double cpc = 0.0;

    performance_high();

#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(dut_file_path,   "/vendor/qhl/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_IIR_deci_DUT.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(dut_file_path,   "../scalar/tests/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_IIR_deci_DUT.wav");
#endif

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
        memset(biquad_filter_states_f, 0, (NUM_BIQUADS*2)*sizeof(float));
        for (unsigned int i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
            fread(&input_buff_f, input_wav_hdr.bits_per_sample / 8, BLOCK_SIZE, fp_in);
            measurement_start();
            qhdsp_iirdecim_af(input_buff_f, filter_coeffs_ptr_f, *biquad_filter_states_f,
                              NUM_BIQUADS, BLOCK_SIZE, chosen_decimation_factor, output_buff_f);
            measurement_finish();
            cpc += (double)(measurement_get_cycles());
            fwrite(&output_buff_f, dut_wav_hdr.bits_per_sample / 8, BLOCK_SIZE/ chosen_decimation_factor, fp_dut);
        }
        cpc /= (double)(num_input_samples / BLOCK_SIZE);
        printf("IIR DECIMATION float benchmark:\n");
        printf(" [num cycles]:\t%.2lf CPC\n", cpc);
    } else {
        return -1;
    }

    fclose(fp_in);
    fclose(fp_dut);
    performance_normal();
    return 0;
}
