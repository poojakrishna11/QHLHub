// Auto-generated from test_bench_firdecim_ah.c: accuracy-only GTest wrapper
#include <gtest/gtest.h>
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
static char ref_file_path[512];
static unsigned int chosen_decimation_factor = 2;

static int16_a8_t input_buff_h[BLOCK_SIZE + NUM_FILT_TAPS - 1];
static int16_a8_t output_buff_h[BLOCK_SIZE];
static int16_t    ref_buff_h[BLOCK_SIZE];
static int16_t   *filter_coeffs_ptr_h;
static int16_a8_t filter_coeffs_h[NUM_FILT_TAPS];

static double calculate_snr_h(int16_t *REF, int16_t *DUT, unsigned int nPoints)
{
    int16_t max_err = 0;
    for (unsigned int i = 0; i < nPoints; ++i) {
        if (qhmath_abs_h(REF[i] - DUT[i]) > max_err) {
            max_err = qhmath_abs_h(REF[i] - DUT[i]);
        }
    }
    if (max_err != 0) {
        return (double)((float)96.0 - (float)6.0 * ( (qhmath_log2_f((float)max_err)) + (float)1.0));
    } else {
        return (double)96.0; // 6 dB/bit, 16-bit max
    }
}

TEST(FIRDecimAH, Accuracy)
{
    FILE *fp_in = NULL, *fp_ref = NULL;
    wav_header input_wav_hdr, ref_wav_hdr;
    unsigned int num_input_samples = 0;

    filter_coeffs_ptr_h = fir_coeffs_12kHz_LP_64taps_h;
    memcpy((void*)filter_coeffs_h, (const void*)filter_coeffs_ptr_h, NUM_FILT_TAPS*sizeof(int16_t));

#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_16bPCM.wav");
    strcpy(ref_file_path,   "/vendor/qhl/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_16bPCM_FIR_deci_REF.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_16bPCM.wav");
    strcpy(ref_file_path,   "../scalar/tests/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_16bPCM_FIR_deci_REF.wav");
#endif
    fp_in = fopen(input_file_path, "rb");
    ASSERT_NE(fp_in, nullptr) << "Input file doesn't exist!";

    fp_ref = fopen(ref_file_path, "rb");
    ASSERT_NE(fp_ref, nullptr) << "Cannot open REF file!";

    fread(&input_wav_hdr, sizeof(input_wav_hdr), 1, fp_in);
    fread(&ref_wav_hdr,   sizeof(ref_wav_hdr),   1, fp_ref);

    num_input_samples = wav_header_get_num_samples(&input_wav_hdr);
    ASSERT_EQ(input_wav_hdr.audio_format, AUDIO_FMT_Uncompressed_PCM) << "Expected PCM WAV input";
    ASSERT_EQ(input_wav_hdr.bits_per_sample, 16) << "Expected 16-bit PCM";

    memset(input_buff_h, 0, (BLOCK_SIZE + NUM_FILT_TAPS)*sizeof(int16_t));

    double min_snr = 1000.0;

    for (unsigned int i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
        fread(&input_buff_h[NUM_FILT_TAPS-1], input_wav_hdr.bits_per_sample / 8, BLOCK_SIZE, fp_in);
        fread(&ref_buff_h, ref_wav_hdr.bits_per_sample / 8, BLOCK_SIZE/ chosen_decimation_factor, fp_ref);

        qhdsp_firdecim_ah(input_buff_h, filter_coeffs_h, NUM_FILT_TAPS,
                          BLOCK_SIZE, chosen_decimation_factor, output_buff_h);

        double snr = calculate_snr_h(ref_buff_h, output_buff_h, BLOCK_SIZE/ chosen_decimation_factor);
        if (snr < min_snr) min_snr = snr;
    }

    fclose(fp_in);
    fclose(fp_ref);

    EXPECT_GT(min_snr, 80.0) << "Low SNR for fixed-point FIR decimator (adjust threshold as needed).";
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
