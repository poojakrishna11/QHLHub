// Auto-generated from test_bench_firdecim_ah.c: benchmark-only split
#include <stdio.h>
#include <string.h>
#if __hexagon__
#include <qhmath.h>
#include <qhcomplex.h>
#endif
#include "qhl_common.h"
#include "../common/wav_file_handle.h"
#include "qhdsp.h"
#include "test_data/coeffs/fir_coeffs_deci_h.h"

#define BLOCK_SIZE 64
#define NUM_FILT_TAPS 64

static char input_file_path[512];
static char dut_file_path[512];
static unsigned int chosen_decimation_factor = 2;

static int16_a8_t input_buff_h[BLOCK_SIZE + NUM_FILT_TAPS - 1];
static int16_a8_t output_buff_h[BLOCK_SIZE];
static int16_t   *filter_coeffs_ptr_h;
static int16_a8_t filter_coeffs_h[NUM_FILT_TAPS];

int main(void)
{
    FILE *fp_in = NULL, *fp_dut = NULL;
    wav_header input_wav_hdr, dut_wav_hdr;
    unsigned int num_input_samples = 0;
    unsigned short dut_audio_fmt = 0;
    double cpc = 0.0;

    filter_coeffs_ptr_h = fir_coeffs_12kHz_LP_64taps_h;
    memcpy((void*)filter_coeffs_h, (const void*)filter_coeffs_ptr_h, NUM_FILT_TAPS*sizeof(int16_t));

    performance_high();

#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_16bPCM.wav");
    strcpy(dut_file_path,   "/vendor/qhl/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_16bPCM_FIR_deci_DUT.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_16bPCM.wav");
    strcpy(dut_file_path,   "../scalar/tests/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_16bPCM_FIR_deci_DUT.wav");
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

    if (input_wav_hdr.audio_format == AUDIO_FMT_Uncompressed_PCM) {
        if (input_wav_hdr.bits_per_sample == 16) {
            memset(input_buff_h, 0, (BLOCK_SIZE + NUM_FILT_TAPS)*sizeof(int16_t));
            for (unsigned int i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
                fread(&input_buff_h[NUM_FILT_TAPS-1], input_wav_hdr.bits_per_sample/8, BLOCK_SIZE, fp_in);
                measurement_start();
                qhdsp_firdecim_ah(input_buff_h, filter_coeffs_h, NUM_FILT_TAPS,
                                  BLOCK_SIZE, chosen_decimation_factor, output_buff_h);
                measurement_finish();
                cpc += (double)(measurement_get_cycles());
                fwrite(&output_buff_h, dut_wav_hdr.bits_per_sample / 8, BLOCK_SIZE/ chosen_decimation_factor, fp_dut);
            }
            cpc /= (double)(num_input_samples / BLOCK_SIZE);
            printf("FIR DECIMATION fixed-point benchmark:\n");
            printf(" [num cycles]:\t%.2lf CPC\n", cpc);
        } else if (input_wav_hdr.bits_per_sample == 24) {
            int32_t sample;
            for (unsigned int i = 0; i < num_input_samples; ++i) {
                fread(&sample, input_wav_hdr.bits_per_sample / 8, 1, fp_in);
                // Pass-through for 24-bit path in benchmark stub
                fwrite(&sample, dut_wav_hdr.bits_per_sample / 8, 1, fp_dut);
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
