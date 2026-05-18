// Split from test_bench_fir_ah.c — benchmark-only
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
#include "test_data/coeffs/fir_coeffs_h.h"

char input_file_path[512];
char dut_file_path_C[512];
char dut_file_path_ASM[512];
char ref_file_path[512];

#define BLOCK_SIZE 64
#define NUM_FILT_TAPS 64

int16_t input_buff_h_C[BLOCK_SIZE + NUM_FILT_TAPS - 1];
int16_a8_t input_buff_h_ASM[BLOCK_SIZE + NUM_FILT_TAPS - 1];
int16_t output_buff_h_C[BLOCK_SIZE];
int16_a8_t output_buff_h_ASM[BLOCK_SIZE];
int16_t *filter_coeffs_ptr_h;
int16_a8_t filter_coeffs_h[NUM_FILT_TAPS];

int main(int argc, char *argv[])
{
    FILE *fp_in, *fp_dut_C, *fp_dut_ASM, *fp_ref;
    wav_header input_file_wav_header, dut_file_wav_header, ref_file_wav_header;
    uint32_t num_input_samples;
    uint16_t dut_file_audio_format;
    double cpc_C = 0, cpc_ASM = 0;

    performance_high();

    filter_coeffs_ptr_h = fir_coeffs_2kHz_LP_64taps_h;
    memcpy((void*)filter_coeffs_h, (const void*)filter_coeffs_ptr_h, NUM_FILT_TAPS*sizeof(int16_t));

#ifndef SIM_RUN
    strcpy(input_file_path, "/vendor/qhl/qhdsp/filters/test_data/inputs/White_noise_m6dBFs_2s_1ch_48000_16bPCM.wav");
    strcpy(dut_file_path_C, "/vendor/qhl/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_16bPCM_FIR_LPF_2kHz_DUT_C.wav");
    strcpy(dut_file_path_ASM, "/vendor/qhl/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_16bPCM_FIR_LPF_2kHz_DUT_ASM.wav");
    strcpy(ref_file_path, "/vendor/qhl/qhdsp/filters/test_data/refs/White_noise_m6dBFs_2s_1ch_48000_16bPCM_FIR_LPF_2kHz_REF.wav");
#else
    strcpy(input_file_path, "../scalar/tests/qhdsp/filters/test_data/inputs/White_noise_m6dBFs_2s_1ch_48000_16bPCM.wav");
    strcpy(dut_file_path_C, "../scalar/tests/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_16bPCM_FIR_LPF_2kHz_DUT_C.wav");
    strcpy(dut_file_path_ASM, "../scalar/tests/qhdsp/filters/test_data/outputs/White_noise_m6dBFs_2s_1ch_48000_16bPCM_FIR_LPF_2kHz_DUT_ASM.wav");
    strcpy(ref_file_path, "../scalar/tests/qhdsp/filters/test_data/refs/White_noise_m6dBFs_2s_1ch_48000_16bPCM_FIR_LPF_2kHz_REF.wav");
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

    if (input_file_wav_header.audio_format == AUDIO_FMT_Uncompressed_PCM) {
        if (input_file_wav_header.bits_per_sample == 16) {
            memset(input_buff_h_C, 0, (BLOCK_SIZE + NUM_FILT_TAPS)*sizeof(int16_t));
            memset(input_buff_h_ASM, 0, (BLOCK_SIZE + NUM_FILT_TAPS)*sizeof(int16_t));

            for(uint32_t i = 0; i < num_input_samples/BLOCK_SIZE; i++) {
                fread(&input_buff_h_C[NUM_FILT_TAPS-1], input_file_wav_header.bits_per_sample/8, BLOCK_SIZE, fp_in);
                memcpy((void*)&input_buff_h_ASM[NUM_FILT_TAPS-1], (const void*)&input_buff_h_C[NUM_FILT_TAPS-1], BLOCK_SIZE*sizeof(int16_t));

                // C timing
                hexagon_buffer_cleaninv((uint8_t*)input_buff_h_C, BLOCK_SIZE*sizeof(int16_t));
                hexagon_buffer_cleaninv((uint8_t*)filter_coeffs_h, NUM_FILT_TAPS*sizeof(int16_t));
                measurement_start();
                fir_h(input_buff_h_C, filter_coeffs_h, NUM_FILT_TAPS, BLOCK_SIZE, output_buff_h_C);
                measurement_finish();
                cpc_C += (double)(measurement_get_cycles());

                // ASM timing
                hexagon_buffer_cleaninv((uint8_t*)input_buff_h_ASM, BLOCK_SIZE*sizeof(int16_t));
                hexagon_buffer_cleaninv((uint8_t*)filter_coeffs_h, NUM_FILT_TAPS*sizeof(int16_t));
                measurement_start();
                qhdsp_fir_ah(input_buff_h_ASM, filter_coeffs_h, NUM_FILT_TAPS, BLOCK_SIZE, output_buff_h_ASM);
                measurement_finish();
                cpc_ASM += (double)(measurement_get_cycles());

                fwrite(&output_buff_h_C, dut_file_wav_header.bits_per_sample/8, BLOCK_SIZE, fp_dut_C);
                fwrite(&output_buff_h_ASM, dut_file_wav_header.bits_per_sample/8, BLOCK_SIZE, fp_dut_ASM);
            }
            cpc_C /= (double)(num_input_samples/BLOCK_SIZE);
            cpc_ASM /= (double)(num_input_samples/BLOCK_SIZE);

            printf("FIR fixed-point benchmark:\n");
            printf("C implementation:\n");
            printf(" [num cycles]:\t%.2lf CPC\n", cpc_C);
            printf("ASM implementation:\n");
            printf(" [num cycles]:\t%.2lf CPC\n", cpc_ASM);
        } else if (input_file_wav_header.bits_per_sample == 24) {
            int32_t sample;
            for(uint32_t i = 0; i < num_input_samples; i++) {
                fread(&sample, input_file_wav_header.bits_per_sample/8, 1, fp_in);
                fwrite(&sample, dut_file_wav_header.bits_per_sample/8, 1, fp_dut_C);
            }
        } else {
            performance_normal();
            fclose(fp_in); fclose(fp_dut_C); fclose(fp_dut_ASM); fclose(fp_ref);
            return -1;
        }
    } else {
        performance_normal();
        fclose(fp_in); fclose(fp_dut_C); fclose(fp_dut_ASM); fclose(fp_ref);
        return -1;
    }

    fclose(fp_in); fclose(fp_dut_C); fclose(fp_dut_ASM); fclose(fp_ref);
    performance_normal();
    return 0;
}
