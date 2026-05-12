// Split from test_bench_fir_opt_af.c — benchmark-only
#include <stdio.h>
#include <string.h>
#if __hexagon__
#include <qhmath.h>
#include <qhcomplex.h>
#include <hexagon_cache.h>
#endif
#include "qhl_common.h"
#include "../common/wav_file_handle.h"
#include "qhdsp_fir.h"
#include "qhdsp.h"
#include "test_data/coeffs/fir_coeffs_f.h"

char input_file_path[512];
char dut_file_path_C[512];
char dut_file_path_ASM[512];
char ref_file_path[512];

#define BLOCK_SIZE 64
#define NUM_FILT_TAPS 64

float input_buff_f_C[BLOCK_SIZE];
float delay_line_C[NUM_FILT_TAPS];
float output_buff_f_C[BLOCK_SIZE];
float input_buff_f_ASM[BLOCK_SIZE+NUM_FILT_TAPS-1];
float_a8_t output_buff_f_ASM[BLOCK_SIZE];
float *filter_coeffs_ptr_f;

int main(int argc, char *argv[])
{
    FILE *fp_in, *fp_dut_C, *fp_dut_ASM, *fp_ref;
    wav_header input_file_wav_header, dut_file_wav_header, ref_file_wav_header;
    uint32_t num_input_samples;
    uint16_t dut_file_audio_format;
    double cpc_C = 0, cpc_ASM = 0;

    performance_high();

    filter_coeffs_ptr_f = fir_coeffs_2kHz_LP_64taps_f;
    if(NUM_FILT_TAPS > 64) {
        float *filter_coeffs_buff_f = (float*)memalign(8, NUM_FILT_TAPS*sizeof(float));
        int tap_iters = NUM_FILT_TAPS/64;
        int tap_leftovers = NUM_FILT_TAPS%64;
        for(int i=0;i<tap_iters;i++) {
            memcpy(filter_coeffs_buff_f + i*64, filter_coeffs_ptr_f, 64*sizeof(float));
        }
        memcpy(filter_coeffs_buff_f + tap_iters*64, filter_coeffs_ptr_f, tap_leftovers*sizeof(float));
        filter_coeffs_ptr_f = filter_coeffs_buff_f;
    }

#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/filters/test_data/inputs/White_noise_m6dBFs_2s_1ch_48000_float.wav");
    strcpy(dut_file_path_C, "/vendor/qhl/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_FIR_LPF_2kHz_DUT_C.wav");
    strcpy(dut_file_path_ASM, "/vendor/qhl/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_FIR_LPF_2kHz_DUT_ASM.wav");
    strcpy(ref_file_path, "/vendor/qhl/qhdsp/filters/test_data/refs/White_noise_m6dBFs_2s_1ch_48000_float_FIR_LPF_2kHz_REF.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/filters/test_data/inputs/White_noise_m6dBFs_2s_1ch_48000_float.wav");
    strcpy(dut_file_path_C, "../scalar/tests/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_FIR_LPF_2kHz_DUT_C.wav");
    strcpy(dut_file_path_ASM, "../scalar/tests/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_float_FIR_LPF_2kHz_DUT_ASM.wav");
    strcpy(ref_file_path, "../scalar/tests/qhdsp/filters/test_data/refs/White_noise_m6dBFs_2s_1ch_48000_float_FIR_LPF_2kHz_REF.wav");	
#endif	
    fp_in = fopen(input_file_path, "rb"); if(!fp_in){ printf("\nInput file doesn't exist!\n"); return -1; }
    fp_dut_C = fopen(dut_file_path_C, "wb"); if(!fp_dut_C){ printf("\nCannot open output DUT C file!\n"); return -1; }
    fp_dut_ASM = fopen(dut_file_path_ASM, "wb"); if(!fp_dut_ASM){ printf("\nCannot open output DUT ASM file!\n"); return -1; }
    fp_ref = fopen(ref_file_path, "rb"); if(!fp_ref){ printf("\nCannot open output REF file!\n"); return -1; }

    fread(&input_file_wav_header, sizeof(input_file_wav_header), 1, fp_in);
    fread(&ref_file_wav_header, sizeof(ref_file_wav_header), 1, fp_ref);

    num_input_samples = wav_header_get_num_samples(&input_file_wav_header);
    dut_file_audio_format = input_file_wav_header.audio_format;
    wav_header_create(&dut_file_wav_header, input_file_wav_header.num_channels, input_file_wav_header.sample_rate, input_file_wav_header.bits_per_sample, num_input_samples, dut_file_audio_format);
    fwrite(&dut_file_wav_header, sizeof(dut_file_wav_header), 1, fp_dut_C);
    fwrite(&dut_file_wav_header, sizeof(dut_file_wav_header), 1, fp_dut_ASM);

    if (input_file_wav_header.audio_format == AUDIO_FMT_IEEE_Float_pt) {
        memset(delay_line_C, 0, NUM_FILT_TAPS*sizeof(float));
        memset(input_buff_f_ASM, 0, (BLOCK_SIZE+NUM_FILT_TAPS-1)*sizeof(float));

        for(uint32_t i = 0; i < num_input_samples/BLOCK_SIZE; i++) {
            fread(&input_buff_f_C, input_file_wav_header.bits_per_sample/8, BLOCK_SIZE, fp_in);
            memcpy((void*)&input_buff_f_ASM[NUM_FILT_TAPS-1], (const void*)&input_buff_f_C, BLOCK_SIZE*sizeof(float));

            // C timing
            hexagon_buffer_cleaninv((uint8_t*)input_buff_f_C, BLOCK_SIZE*sizeof(float));
            hexagon_buffer_cleaninv((uint8_t*)filter_coeffs_ptr_f, NUM_FILT_TAPS*sizeof(float));
            measurement_start();
            fir_f(input_buff_f_C, delay_line_C, filter_coeffs_ptr_f, NUM_FILT_TAPS, BLOCK_SIZE, output_buff_f_C);
            measurement_finish();
            cpc_C += (double)(measurement_get_cycles());

            // ASM OPT timing
            hexagon_buffer_cleaninv((uint8_t*)input_buff_f_ASM, (BLOCK_SIZE+NUM_FILT_TAPS-1)*sizeof(float));
            hexagon_buffer_cleaninv((uint8_t*)filter_coeffs_ptr_f, NUM_FILT_TAPS*sizeof(float));
            measurement_start();
            qhdsp_fir_af_asm_opt(input_buff_f_ASM, filter_coeffs_ptr_f, output_buff_f_ASM, NUM_FILT_TAPS, BLOCK_SIZE);
            measurement_finish();
            cpc_ASM += (double)(measurement_get_cycles());

            fwrite(&output_buff_f_C, dut_file_wav_header.bits_per_sample/8, BLOCK_SIZE, fp_dut_C);
            fwrite(&output_buff_f_ASM, dut_file_wav_header.bits_per_sample/8, BLOCK_SIZE, fp_dut_ASM);
        }
        cpc_C /= (double)(num_input_samples/BLOCK_SIZE);
        cpc_ASM /= (double)(num_input_samples/BLOCK_SIZE);

        printf("FIR float (opt ASM) benchmark:\n");
        printf("C implementation:\n");
        printf(" [num cycles]:\t%.2lf CPC\n", cpc_C);
        printf("ASM implementation:\n");
        printf(" [num cycles]:\t%.2lf CPC\n", cpc_ASM);
    } else {
        performance_normal();
        fclose(fp_in); fclose(fp_dut_C); fclose(fp_dut_ASM); fclose(fp_ref);
        return -1;
    }

    fclose(fp_in); fclose(fp_dut_C); fclose(fp_dut_ASM); fclose(fp_ref);
    performance_normal();
    return 0;
}
