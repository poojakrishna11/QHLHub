// Auto-generated from test_bench_iirdecim_af.c: accuracy-only GTest wrapper
// NOTE: Thresholds are placeholders; adjust as needed for your pipeline.

#include <gtest/gtest.h>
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
static char ref_file_path[512];
static unsigned int chosen_decimation_factor = 2;

static float input_buff_f[BLOCK_SIZE];
static float output_buff_f[BLOCK_SIZE];
static float ref_buff_f[BLOCK_SIZE];
static float *filter_coeffs_ptr_f;
static float_a8_t biquad_filter_states_f[NUM_BIQUADS][2];

static double calculate_snr_f(float *REF, float *DUT, unsigned int nPoints)
{
    double err = 0.0, sig = 0.0;
    for (unsigned int i = 0; i < nPoints; ++i) {
        sig += REF[i] * REF[i];
        err += (REF[i] - DUT[i]) * (REF[i] - DUT[i]);
    }
    return 10 * qhmath_log10_f(sig / err);
}

TEST(IIRDecimAF, Accuracy)
{
    FILE *fp_in = NULL, *fp_ref = NULL;
    wav_header input_wav_hdr, ref_wav_hdr;
    unsigned int num_input_samples = 0;

    filter_coeffs_ptr_f = *iir_coeffs_12kHz_LP_f;
    
#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(ref_file_path,   "/vendor/qhl/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_IIR_deci_REF.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/decimation/test_data/inputs/sine_multitone_1s_1ch_48000_float.wav");
    strcpy(ref_file_path,   "../scalar/tests/qhdsp/decimation/test_data/refs/sine_multitone_1s_1ch_24000_float_IIR_deci_REF.wav");
#endif
    fp_in  = fopen(input_file_path, "rb");
    ASSERT_NE(fp_in, nullptr) << "Input file doesn't exist!";

    fp_ref = fopen(ref_file_path, "rb");
    ASSERT_NE(fp_ref, nullptr) << "Cannot open REF file!";

    fread(&input_wav_hdr, sizeof(input_wav_hdr), 1, fp_in);
    fread(&ref_wav_hdr,   sizeof(ref_wav_hdr),   1, fp_ref);

    num_input_samples = wav_header_get_num_samples(&input_wav_hdr);

    ASSERT_EQ(input_wav_hdr.audio_format, AUDIO_FMT_IEEE_Float_pt) << "Expected float WAV input";

    memset(biquad_filter_states_f, 0, (NUM_BIQUADS*2)*sizeof(float));

    double min_snr = 1000.0; // large

    for (unsigned int i = 0; i < num_input_samples/BLOCK_SIZE; ++i) 
    {
        fread(&input_buff_f, input_wav_hdr.bits_per_sample / 8, BLOCK_SIZE, fp_in);
        fread(&ref_buff_f,   ref_wav_hdr.bits_per_sample   / 8, BLOCK_SIZE/ chosen_decimation_factor, fp_ref);


        qhdsp_iirdecim_af(input_buff_f, filter_coeffs_ptr_f, *biquad_filter_states_f,
                          NUM_BIQUADS, BLOCK_SIZE, chosen_decimation_factor, output_buff_f);

        const double snr = calculate_snr_f(ref_buff_f, output_buff_f, BLOCK_SIZE / chosen_decimation_factor);
        if (snr < min_snr) min_snr = snr;
    }

    fclose(fp_in);
    fclose(fp_ref);
    printf("SNR Calculated: %f\n", min_snr);
    // Simplest possible check: ensure SNR is positive. Adjust threshold per product needs.
    EXPECT_GT(min_snr, 80.0) << "Unexpectedly low SNR (adjust threshold as appropriate).";
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
