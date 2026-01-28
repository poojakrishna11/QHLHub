
//=============================================================================
// @file
// bench_fft_real_ah.c
// @brief
// Benchmark-only harness for real 2^N FFT/IFFT.
// Reports CPC/performance via measurement_*; NO SNR, NO GTest.
//=============================================================================
#include <stdio.h>
#include <stdlib.h>
#if __hexagon__
  #include <hexagon_protos.h>
  #include "qhmath.h"
  #include "qhcomplex.h"
  #include "qhdsp.h"
#else
  #ifdef __ARM_ACLE
  #include <arm_acle.h>
  #endif
  #include <malloc.h>
  #include <stdint.h>
  #include <math.h>
#endif
#include "qhdsp_fft_internal.h"
#include "test_data/fft_fxp_real_test_data.h"
#include "qhdsp_fft_real.h"
#include "qhdsp_ifft_real.h"
#include "qhdsp_common.h"
#include "qhl_common.h"

// ---- Globals ----
static int16_t*  Input;
static int32_t*  Output;
static int32_t*  Output_ASM;
static int32_t*  Wtwiddle1;
static int32_t*  Wtwiddle2;
static int16_t*  IFFT_output;
static int16_t*  IFFT_output_ASM;

static int16_t* inputTestDataPtrs[] = {
  (int16_t*)fxp_fft_test_x2,   (int16_t*)fxp_fft_test_x4,
  (int16_t*)fxp_fft_test_x8,   (int16_t*)fxp_fft_test_x16,
  (int16_t*)fxp_fft_test_x32,  (int16_t*)fxp_fft_test_x64,
  (int16_t*)fxp_fft_test_x128, (int16_t*)fxp_fft_test_x256,
  (int16_t*)fxp_fft_test_x512, (int16_t*)fxp_fft_test_x1024,
  (int16_t*)fxp_fft_test_x2048,(int16_t*)fxp_fft_test_x4096
};

static void allocate_aligned_buffers(int32_t nPoints) {
  Input          = (int16_t*)  memalign(nPoints * sizeof(int16_t),      nPoints * sizeof(int16_t));
  Output         = (int32_t*)  memalign(sizeof(int32_t),                nPoints * sizeof(int32_t));
  Output_ASM     = (int32_t*)  memalign(sizeof(int32_t),                nPoints * sizeof(int32_t));
  Wtwiddle1      = (int32_t*)  memalign(sizeof(int32_t), (3 * nPoints * sizeof(int32_t)) / 8);
  Wtwiddle2      = (int32_t*)  memalign(sizeof(int32_t), (nPoints / 2) * sizeof(int32_t));
  IFFT_output    = (int16_t*)  memalign(sizeof(int16_t),                nPoints * sizeof(int16_t));
  IFFT_output_ASM= (int16_t*)  memalign(sizeof(int16_t) * 2,            nPoints * sizeof(int16_t));
}

static void free_aligned_buffers() {
  free(Input);
  free(Output);
  free(Output_ASM);
  free(Wtwiddle1);
  free(Wtwiddle2);
  free(IFFT_output);
  free(IFFT_output_ASM);
}

static void init_inputs_and_twiddles(int32_t nPoints, int32_t log2N) {
  qhdsp_fft_gen_twiddles_real_ach(Wtwiddle1, Wtwiddle2, nPoints, log2N);
  const int16_t* src = inputTestDataPtrs[log2N - 1];
  for (int32_t i = 0; i < nPoints; ++i) {
    Input[i] = src[i];
  }
}

// Function pointer signatures (match library prototypes)
typedef void (*fft_fn_t)  (const int16_t*, int32_t, const int32_t*, const int32_t*, int32_t*);
typedef void (*ifft_fn_t) (const int32_t*, int32_t, const int32_t*, const int32_t*, int16_t*);

// Benchmark wrappers: CPC only
static void do_CPC_only_fft(fft_fn_t benchFunction,
                            int16_t* inputData, int32_t nPoints,
                            int32_t* outputData) {
  measurement_start();
  benchFunction(inputData, nPoints, Wtwiddle1, Wtwiddle2, outputData);
  measurement_finish();
  measurement_print();
}

static void do_CPC_only_ifft(ifft_fn_t benchFunction,
                             int32_t* inputData, int32_t nPoints,
                             int16_t* outputData) {
  measurement_start();
  benchFunction(inputData, nPoints, Wtwiddle1, Wtwiddle2, outputData);
  measurement_finish();
  measurement_print();
}

static void run_benchmark_for_size(int32_t nPoints, int32_t log2N) {
  allocate_aligned_buffers(nPoints);
  init_inputs_and_twiddles(nPoints, log2N);

  // ---- FFT ----
  printf("\n[BENCH] FFT (real) size: %d\n", nPoints);
  printf("FFT C (CPC):\n");
  do_CPC_only_fft(r1dfft_h, Input, nPoints, Output);
#if __hexagon__
  printf("FFT ASM (CPC):\n");
  do_CPC_only_fft(qhdsp_ach_r1dfft_ah, Input, nPoints, Output_ASM);
#endif

  // ---- IFFT ----
  printf("\n[BENCH] IFFT (real) size: %d\n", nPoints);
  printf("IFFT C (CPC):\n");
  do_CPC_only_ifft(r1difft_h, Output, nPoints, IFFT_output);
#if __hexagon__
  printf("IFFT ASM (CPC):\n");
  do_CPC_only_ifft(qhdsp_ah_r1difft_ach, Output, nPoints, IFFT_output_ASM);
#endif

  free_aligned_buffers();
}

int main(int argc, char const *argv[]) {
  int32_t nPoints = 2;
#if __hexagon__
  performance_high();
#endif
  for (int32_t i = 1; i <= 12; ++i) {
    run_benchmark_for_size(nPoints, i);
    nPoints <<= 1;
    printf("\n");
  }
#if __hexagon__
  performance_normal();
#endif
  return 0;
}
