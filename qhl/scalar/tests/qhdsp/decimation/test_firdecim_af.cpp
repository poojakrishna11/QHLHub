// Auto-generated from test_bench_firdecim_af.c: accuracy-only GTest wrapper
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
#include "test_data/coeffs/fir_coeffs_deci_f.h"

#define BLOCK_SIZE 64
#define NUM_FILT_TAPS 64

static char input_file_path[512];
static char ref_file_path[512];
static unsigned int chosen_decimation_factor = 2;

static float input_buff_f[BLOCK_SIZE+NUM_FILT_TAPS-1];
static float delay_buff_f[BLOCK_SIZE+NUM_FILT_TAPS-1];
static float output_buff_f[BLOCK_SIZE];
static float ref_buff_f[BLOCK_SIZE];
static float *filter_coeffs_ptr_f;

static double calculate_snr_f(float *REF, float *DUT, unsigned int nPoints)
{
    double err = 0.0, sig = 0.0;
    for (unsigned int i = 0; i < nPoints; ++i) {
        sig += REF[i] * REF[i];
        err += (REF[i] - DUT[i]) * (REF[i] - DUT[i]);
    }
    return 10 * qhmath_log10_f(sig / err);
}

TEST(FIRDecimAF, Accuracy_Original_And_Optimized)
{
    FILE *fp_in = NULL, *fp_ref = NULL;
    wav_header input_wav_hdr, ref_wav_hdr;
    unsigned int num_input_samples = 0;

    filter_coeffs_ptr_f = fir_coeffs_12kHz_LP_64taps_f; // default
#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(ref_file_path,   "/vendor/qhl/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_FIR_deci_REF.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(ref_file_path,   "../scalar/tests/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_FIR_deci_REF.wav");
#endif

    fp_in  = fopen(input_file_path, "rb");
    ASSERT_NE(fp_in, nullptr) << "Input file doesn't exist!";

    fp_ref = fopen(ref_file_path, "rb");
    ASSERT_NE(fp_ref, nullptr) << "Cannot open REF file!";

    fread(&input_wav_hdr, sizeof(input_wav_hdr), 1, fp_in);
    fread(&ref_wav_hdr,   sizeof(ref_wav_hdr),   1, fp_ref);

    num_input_samples = wav_header_get_num_samples(&input_wav_hdr);
    ASSERT_EQ(input_wav_hdr.audio_format, AUDIO_FMT_IEEE_Float_pt) << "Expected float WAV input";

    memset(delay_buff_f, 0, (NUM_FILT_TAPS+BLOCK_SIZE-1)*sizeof(float));
    memset(input_buff_f, 0, (BLOCK_SIZE+NUM_FILT_TAPS-1)*sizeof(float));

    double min_snr_org = 1000.0, min_snr_opt = 1000.0;

    for (unsigned int i = 0; i < num_input_samples / BLOCK_SIZE; ++i) {
        fread(&input_buff_f[NUM_FILT_TAPS-1], input_wav_hdr.bits_per_sample / 8, BLOCK_SIZE, fp_in);
        fread(&ref_buff_f, ref_wav_hdr.bits_per_sample / 8, BLOCK_SIZE/ chosen_decimation_factor, fp_ref);

        // Original
        qhdsp_firdecim_af(&input_buff_f[NUM_FILT_TAPS-1], delay_buff_f, filter_coeffs_ptr_f,
                          NUM_FILT_TAPS, BLOCK_SIZE, chosen_decimation_factor, output_buff_f);
        double snr_org = calculate_snr_f(ref_buff_f, output_buff_f, BLOCK_SIZE/ chosen_decimation_factor);
        if (snr_org < min_snr_org) min_snr_org = snr_org;

        // Optimized
        qhdsp_firdecim_af_opt(input_buff_f, filter_coeffs_ptr_f, NUM_FILT_TAPS, BLOCK_SIZE,
                              chosen_decimation_factor, output_buff_f);
        double snr_opt = calculate_snr_f(ref_buff_f, output_buff_f, BLOCK_SIZE/ chosen_decimation_factor);
        if (snr_opt < min_snr_opt) min_snr_opt = snr_opt;
    }

    fclose(fp_in);
    fclose(fp_ref);

    EXPECT_GT(min_snr_org, 80.0) << "Low SNR for original FIR decimator (adjust threshold as needed).";
    EXPECT_GT(min_snr_opt, 80.0) << "Low SNR for optimized FIR decimator (adjust threshold as needed).";
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
