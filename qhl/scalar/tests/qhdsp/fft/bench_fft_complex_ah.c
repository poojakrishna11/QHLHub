//=============================================================================
// @file
//  bench_fft_complex_af.cpp
// @brief
//  Benchmark-only GoogleTest harness for complex 2^N FFT/IFFT.
//  Reports CPC/performance via measurement_*;
//  Flow per size N = 2..4096: FFT C, FFT ASM (hexagon), IFFT C, IFFT ASM (hexagon)
//=============================================================================

#include <stdio.h>
#include <stdlib.h>
#if __hexagon__
#include <hexagon_protos.h>     // intrinsics
#else
#ifdef __ARM_ACLE
#include <arm_acle.h>
#endif /* __ARM_ACLE */
#include <malloc.h>
#include <stdint.h>
#endif

#if __hexagon__
#include "qhmath.h"
#include "qhcomplex.h"
#include "qhdsp.h"
#else
#include <math.h>
#include <complex.h>
#endif

#include "qhdsp_fft_internal.h"
#include "test_data/fft_fxp_complex_test_data.h"
#include "qhdsp_fft_complex.h"
#include "qhdsp_ifft_complex.h"
#include "qhdsp_common.h"
#include "qhl_common.h"


// ---- Globals ----
static int32_t *Input;
static int32_t *Output;
static int32_t *Output_ASM;
static int32_t *Wtwiddles;
static int32_t *IFFT_output;
static int32_t *IFFT_output_ASM;

short complex *inputTestDataPtrs[] =
{
    (short complex *)fxp_fft_complex_test_x2,
    (short complex *)fxp_fft_complex_test_x4,
    (short complex *)fxp_fft_complex_test_x8,
    (short complex *)fxp_fft_complex_test_x16,
    (short complex *)fxp_fft_complex_test_x32,
    (short complex *)fxp_fft_complex_test_x64,
    (short complex *)fxp_fft_complex_test_x128,
    (short complex *)fxp_fft_complex_test_x256,
    (short complex *)fxp_fft_complex_test_x512,
    (short complex *)fxp_fft_complex_test_x1024,
    (short complex *)fxp_fft_complex_test_x2048,
    (short complex *)fxp_fft_complex_test_x4096
};

static void init_inputs_and_twiddles(int nPoints, int log2N)
{
	// Generate twiddles and copy input
	qhdsp_fft_gen_twiddles_complex_ach(Wtwiddles, nPoints, log2N);
    const int32_t *src = (const int32_t *)inputTestDataPtrs[log2N - 1];
	for (int i = 0; i < nPoints; ++i) 
	{
		Input[i] = src[i]; 
	}
}

// Kernel signatures
typedef void (*fft_fn_t)(const int32_t*, int32_t,
                         const int32_t*, int32_t*);

// Benchmark wrapper: CPC only (no SNR)
static void do_CPC_only(fft_fn_t benchFunction,
                        const int32_t *inputData,
                        int32_t nPoints,
                        int32_t *outputData)
{
  measurement_start();
  benchFunction(inputData, nPoints, Wtwiddles, outputData);
  measurement_finish();
  measurement_print();
}

static void allocate_aligned_buffers(int nPoints)
{
    Input          = (int32_t *)memalign(nPoints * sizeof(int32_t), nPoints * sizeof(int32_t));
    Output         = (int32_t *)memalign(nPoints * sizeof(int32_t), nPoints * sizeof(int32_t));
    Output_ASM     = (int32_t *)memalign(sizeof(int32_t),             nPoints * sizeof(int32_t));
    Wtwiddles      = (int32_t *)memalign(sizeof(int32_t),             (3 * nPoints * sizeof(int32_t)) / 4);
    IFFT_output    = (int32_t *)memalign(sizeof(int32_t),             nPoints * sizeof(int32_t));
    IFFT_output_ASM= (int32_t *)memalign(sizeof(int32_t),             nPoints * sizeof(int32_t));
}

static void free_aligned_buffers()
{
  free(Input);
  free(Output);
  free(Output_ASM);
  free(Wtwiddles);
  free(IFFT_output);
  free(IFFT_output_ASM);
}

// Helper to run accuracy for one size (C then ASM, FFT then IFFT)
static void run_benchmark_for_size(int32_t nPoints, int32_t log2N)
{
	allocate_aligned_buffers(nPoints);
	init_inputs_and_twiddles(nPoints, log2N);
	
	// ---------- FFT section ----------
	printf("\n[BENCH] FFT size: %d\n", nPoints);
	
	// FFT C
	printf("FFT C (CPC):\n");
#if __hexagon__	
	do_CPC_only(c1dfft_h, Input, nPoints, Output);
#endif	

    // FFT ASM
    printf("FFT ASM:\n");
#if __hexagon__
	do_CPC_only(qhdsp_c1dfft_ach, Input, nPoints, Output_ASM);
#endif

	// ---------- FFT section ----------
	printf("\n[BENCH] IFFT size: %d\n", nPoints);
	
	printf("IFFT ASM:\n");
#if __hexagon__	
	do_CPC_only(c1difft_h, Output, nPoints, IFFT_output);
#endif	

    // FFT ASM
    printf("IFFT ASM:\n");
#if __hexagon__
	do_CPC_only(qhdsp_c1difft_ach, Output, nPoints, IFFT_output_ASM);
#endif

  free_aligned_buffers();
}

int main(int argc, char const *argv[])
{
    int iWindow = 2;
#if __hexagon__
    performance_high();
#endif
    for(int i=1; i<=12; i++)
    {
        run_benchmark_for_size(iWindow, i);
        iWindow *= 2;       // (int)(pow(2,i))
        printf("\n");
    }
#if __hexagon__
    performance_normal();
#endif
    return 0;
}
