
//=============================================================================
// @file
// bench_fft_real_opt_af.c
// @brief
// Benchmark-only harness for optimized real 2^N FFT/IFFT (AF).
// Reports CPC/performance via measurement_*; no SNR.
//=============================================================================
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
#include "test_data/fft_real_test_data.h" // real test vectors
#include "qhdsp_fft_real.h"               // r1dfft_f prototypes
#include "qhdsp_ifft_real.h"              // r1difft_f prototypes
#include "qhdsp_common.h"
#include "qhl_common.h"

// ---- Globals ----
static float *Input;
static float complex *Output_C;
static float complex *Output_ASM_Complex;
static float complex *Output_ASM;
static float *Wtwiddle1_new;
static float *Wtwiddle2_new;
static float complex *Wtwiddle1;
static float complex *Wtwiddle2;
static float *IFFT_output;
static float *IFFT_output_ASM;

// Input vectors per size (start at N=8)
static float* inputTestDataPtrs[] = {
  (float *)fft_test_x8,   (float *)fft_test_x16,  (float *)fft_test_x32,
  (float *)fft_test_x64,  (float *)fft_test_x128, (float *)fft_test_x256,
  (float *)fft_test_x512, (float *)fft_test_x1024,(float *)fft_test_x2048,
  (float *)fft_test_x4096
};

// Function pointer signatures
typedef void (*fft_c_fn_t)(const float*, int32_t,
                           const float complex*, const float complex*, float complex*);

// NOTE: Match the callee qhdsp_acf_r1dfft_af_opt as seen by the compiler:
//       void (float*, int32_t, float*, float*, _Complex float*, _Complex float*)
typedef void (*fft_asm_opt_fn_t)(float*, int32_t,
                                 float*, float*, float complex*, float complex*);

typedef void (*ifft_fn_t)(const float complex*, int32_t,
                          const float complex*, const float complex*, float*);

// Wrappers: CPC only
static void do_CPC_only_fft_c(fft_c_fn_t fn,
                              const float *in, int32_t n, float complex *out)
{
  measurement_start();
  fn(in, n, Wtwiddle1, Wtwiddle2, out);
  measurement_finish();
  measurement_print();
}

static void do_CPC_only_fft_asm_opt(fft_asm_opt_fn_t fn,
                                    float *in, int32_t n,
                                    float complex *out_complex_half, float complex *out_full)
{
  measurement_start();
  fn(in, n, Wtwiddle1_new, Wtwiddle2_new, out_complex_half, out_full);
  measurement_finish();
  measurement_print();
}

static void do_CPC_only_ifft(ifft_fn_t fn,
                             const float complex *in, int32_t n, float *out)
{
  measurement_start();
  fn(in, n, Wtwiddle1, Wtwiddle2, out);
  measurement_finish();
  measurement_print();
}

static void allocate_aligned_buffers(int n)
{
  Input               = (float*)         memalign(n*sizeof(float),               n*sizeof(float));
  Output_C            = (float complex*) memalign(sizeof(float complex),         n*sizeof(float complex));
  Output_ASM_Complex  = (float complex*) memalign(sizeof(float complex),        (n/2)*sizeof(float complex));
  Output_ASM          = (float complex*) memalign(sizeof(float complex),        (n+8)*sizeof(float complex));
  Wtwiddle1_new       = (float*)         memalign(8,                             3*n*sizeof(float));
  Wtwiddle2_new       = (float*)         memalign(8,                            (n/2)*sizeof(float));
  Wtwiddle1           = (float complex*) memalign(sizeof(float complex), (3*n*sizeof(float complex))/8);
  Wtwiddle2           = (float complex*) memalign(sizeof(float complex),        (n/2)*sizeof(float complex));
  IFFT_output         = (float*)         memalign(sizeof(float),                 n*sizeof(float));
  IFFT_output_ASM     = (float*)         memalign(sizeof(float),                 n*sizeof(float));
}

static void free_aligned_buffers()
{
  free(Input); free(Output_C); free(Output_ASM); free(Output_ASM_Complex);
  free(Wtwiddle1); free(Wtwiddle2); free(Wtwiddle1_new); free(Wtwiddle2_new);
  free(IFFT_output); free(IFFT_output_ASM);
}

static void init_inputs_and_twiddles(int n, int log2N)
{
  tw_gen(Wtwiddle1_new, n/2);   // special twiddles
  rw_gen(Wtwiddle2_new, n/2);   // cosine curve
  qhdsp_fft_gen_twiddles_real_acf(Wtwiddle1, Wtwiddle2, n, log2N); // IFFT twiddles
  float* src = inputTestDataPtrs[log2N - 3]; // vector for N>=8
  for (int i = 0; i < n; ++i) { Input[i] = src[i]; }
}

static void run_bench_for_size(int n, int log2N)
{
  allocate_aligned_buffers(n);
  init_inputs_and_twiddles(n, log2N);

  printf("\n[BENCH] Real FFT(opt) size: %d\n", n);
  printf("FFT C (CPC):\n");
  do_CPC_only_fft_c(r1dfft_f, Input, n, Output_C);

#if __hexagon__
  printf("FFT ASM(opt):\n");
  do_CPC_only_fft_asm_opt(qhdsp_acf_r1dfft_af_opt, Input, n, Output_ASM_Complex, Output_ASM);
#endif

  printf("\n[BENCH] Real IFFT size: %d\n", n);
  printf("IFFT C (CPC):\n");
  do_CPC_only_ifft(r1difft_f, Output_C, n, IFFT_output);

#if __hexagon__
  printf("IFFT ASM:\n");
  do_CPC_only_ifft(qhdsp_af_r1difft_acf, Output_C, n, IFFT_output_ASM);
#endif

  free_aligned_buffers();
}

int main(int argc, char const *argv[])
{
#if __hexagon__
  performance_high();
#endif
  for (int log2N = 3; log2N <= 12; ++log2N) { // N >= 8 for the optimized real FFT
    const int n = 1 << log2N;
    run_bench_for_size(n, log2N);
    printf("\n");
  }
#if __hexagon__
  performance_normal();
#endif
  return 0;
}
