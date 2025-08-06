/**=============================================================================
@file
    test_bench_fft_real.c

@brief
    Test and bench for real 2^N FFT and IFFT routines.

Copyright (c) 2019 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/


#include <stdio.h>
#if __hexagon__
#include <stdlib.h>

#include "HAP_farf.h"
#include "qhmath.h"
#include "qhcomplex.h"
#else
#include <math.h>
#include <complex.h>
#include <malloc.h>
#endif
#include "qhdsp.h"
#include "qhdsp_fft_internal.h"
#include "test_data/fft_real_test_data.h"
#include "qhdsp_fft_real.h"
#include "qhdsp_ifft_real.h"
#include "qhdsp_common.h"
#include "qhl_common.h"

float *Input;						//Buffer to store i/p
float complex *Output_C;			//Buffer to store o/p for CRef execution
float complex *Output_ASM_Complex; 	//Buffer to store output of N/2 complex FFT for N-point real FFT
float complex *Output_ASM;			//Buffer to store final output of N-point real FFT
float *Wtwiddle1_new;				//Buffer to store special twiddle factor table for fft2x2 
float *Wtwiddle2_new;				//Buffer to store cosine curve for real to complex and complex to real spectrum conversion

float complex *Wtwiddle1;			//Twiddles for IFFT calculation (have not been optimised)
float complex *Wtwiddle2;

float *IFFT_output;
float *IFFT_output_ASM;

float* inputTestDataPtrs[] =
{
    (float *)fft_test_x2,
    (float *)fft_test_x4,
    (float *)fft_test_x8,
    (float *)fft_test_x16,
    (float *)fft_test_x32,
    (float *)fft_test_x64,
    (float *)fft_test_x128,
    (float *)fft_test_x256,
    (float *)fft_test_x512,
    (float *)fft_test_x1024,
    (float *)fft_test_x2048,
    (float *)fft_test_x4096
};

float complex* resTestDataPtrs[] =
{
    (float complex *)fft_test_y2,
    (float complex *)fft_test_y4,
    (float complex *)fft_test_y8,
    (float complex *)fft_test_y16,
    (float complex *)fft_test_y32,
    (float complex *)fft_test_y64,
    (float complex *)fft_test_y128,
    (float complex *)fft_test_y256,
    (float complex *)fft_test_y512,
    (float complex *)fft_test_y1024,
    (float complex *)fft_test_y2048,
    (float complex *)fft_test_y4096
};

void init(float *inputVector, float *inputData, int nPoints, int log2N)
{
    tw_gen(Wtwiddle1_new, nPoints/2);		//Generate special twiddle factor for fft2x2
	rw_gen(Wtwiddle2_new, nPoints/2);		//Create simple cosine curve for real to complex and complex to real spectrum conversion.

	qhdsp_fft_gen_twiddles_real_acf(Wtwiddle1, Wtwiddle2, nPoints, log2N);

	for(int i=0; i<nPoints;i++)
    {
        inputData[i] = inputVector[i];
    }
}

void do_CPC_measurement_of_FFT_func_C(void *funcPtr, float *inputData, int nPoints, float complex *outputData)
{
    void (*benchFunction)(float *, int, float complex*, float complex*, float complex *);

    benchFunction = funcPtr;

    measurement_start();
    benchFunction(inputData, nPoints, Wtwiddle1, Wtwiddle2, outputData);
    measurement_finish();
    measurement_print();
}
void do_CPC_measurement_of_FFT_func_ASM(void *funcPtr, float *inputData, int nPoints, float complex *outputData)
{
    void (*benchFunction)(float *, int, float *, float *, float complex *, float complex *);

    benchFunction = funcPtr;

    measurement_start();
    benchFunction(inputData, nPoints, Wtwiddle1_new, Wtwiddle2_new, Output_ASM_Complex, outputData);
    measurement_finish();
    measurement_print();
}
void do_CPC_measurement_of_IFFT_func(void *funcPtr, float complex *inputData, int nPoints, float *outputData)
{
    void (*benchFunction)(float complex *, int, float complex *, float complex *, float *);

    benchFunction = funcPtr;

    measurement_start();
    benchFunction(inputData, nPoints, Wtwiddle1, Wtwiddle2, outputData);
    measurement_finish();
    measurement_print();
}

void calculate_SNR(float complex* REF, float complex* DUT, int nPoints)
{
    double xr, xi;
    double er, ei, err, sig;

    sig = 0.0;
    err = 0.0;

    for(int i=0; i<nPoints; i++)
    {
        xr = creal_f(DUT[i]);   xi = cimag_f(DUT[i]);
        er = creal_f(REF[i]);   ei = cimag_f(REF[i]);

        sig += er * er + ei * ei;

        er -= xr;  ei -= xi;
        err += er * er + ei * ei;
    }

    printf("SNR [accuracy]:\t\t%.2f dB\n", 10 * LOG10(sig / err));
}

void allocate_aligned_buffers(int nPoints)
{
    // void *memalign(size_t alignment, size_t size);
    Input = memalign(nPoints*sizeof(float), nPoints*sizeof(float));
    Output_C = memalign(sizeof(float complex), nPoints*sizeof(float complex));
	Output_ASM_Complex = memalign(sizeof(float complex), (nPoints/2)*sizeof(float complex));
	Output_ASM = memalign(sizeof(float complex), (nPoints+8)*sizeof(float complex));
	Wtwiddle1_new = memalign(8, 3*nPoints*sizeof(float));
	Wtwiddle2_new = memalign(8, nPoints/2*sizeof(float));

	Wtwiddle1 = memalign(sizeof(float complex), 3*nPoints*sizeof(float complex)/8);
    Wtwiddle2 = memalign(sizeof(float complex), nPoints/2*sizeof(float complex));

    IFFT_output = memalign(sizeof(float), nPoints*sizeof(float));
    IFFT_output_ASM = memalign(sizeof(float), nPoints*sizeof(float));
}

void free_aligned_buffers()
{
	free(Input);
	free(Output_C);
    free(Output_ASM);
	free(Output_ASM_Complex);
    free(Wtwiddle1);
	free(Wtwiddle2);

    free(Wtwiddle1_new);
	free(Wtwiddle2_new);
    free(IFFT_output);
    free(IFFT_output_ASM);
}

void bench(int nPoints, int log2N)
{
    allocate_aligned_buffers(nPoints);

    init(inputTestDataPtrs[log2N-1], Input, nPoints, log2N);        // generate twiddles + copy inputs

    printf("\n----------------------------------------\n");
    printf("Benchmark for FFT (real), num points: %d\n", nPoints);
    printf("----------------------------------------\n");

    // -----------------------------------------------
    // FFT C
    printf("FFT C:\n");
    do_CPC_measurement_of_FFT_func_C(r1dfft_f, Input, nPoints, Output_C);
	calculate_SNR(resTestDataPtrs[log2N-1], Output_C, nPoints);
	printf("----------------------------------------\n");
    // -----------------------------------------------
#if __hexagon__
    // -----------------------------------------------
    // FFT ASM
    printf("FFT ASM:\n");
    do_CPC_measurement_of_FFT_func_ASM(qhdsp_acf_r1dfft_af_opt, Input, nPoints, Output_ASM);
    calculate_SNR(resTestDataPtrs[log2N-1], Output_ASM, nPoints);
    printf("----------------------------------------\n");
    // -----------------------------------------------
#endif
    printf("\n----------------------------------------\n");
    printf("Benchmark for IFFT (real), num points: %d\n", nPoints);
    printf("----------------------------------------\n");
    // -----------------------------------------------
    // IFFT C
    printf("IFFT C:\n");
    do_CPC_measurement_of_IFFT_func(r1difft_f, Output_C, nPoints, IFFT_output);
    calculate_SNR((float complex *)Input, (float complex *)IFFT_output, nPoints/2);          // nPoints/2 since we are treating nPoints real values
																				// as nPoints/2 complex values - doesn't affect SNR
																				// calculation really
    printf("----------------------------------------\n");
    // -----------------------------------------------
#if __hexagon__
    // -----------------------------------------------
    // IFFT ASM
    printf("IFFT ASM:\n");
    do_CPC_measurement_of_IFFT_func(qhdsp_af_r1difft_acf, Output_C, nPoints, IFFT_output_ASM);
    calculate_SNR((float complex *)Input, (float complex *)IFFT_output_ASM, nPoints/2);
    printf("----------------------------------------\n");
    // -----------------------------------------------
#endif
    free_aligned_buffers();
}

int main(int argc, char const *argv[])
{
    int iWindow = 8;							//Since real FFT algorithm works for N>=8
#if __hexagon__
    performance_high();
#endif
    for(int i=3; i<=12; i++)
    {
        bench(iWindow, i);
        iWindow *= 2;       // (int)(pow(2,i))
        printf("\n");
    }
#if __hexagon__
    performance_normal();
#endif
    return 0;
}
