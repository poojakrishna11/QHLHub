/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "qhl_common.h"
#if RUN_ON_HVX == 1
    #include "qhcomplex_hvx.h"
#else
    #include "qhcomplex.h"
#endif

#define ARR_LEN       1024
#define NR_ITERATIONS 10000

static range_float_t ranges0[] = {
    { -2.5f, -0.001f },
    {  0.001f, 2.5f  }
};

#define RANGE_CNT0 (sizeof(ranges0) / sizeof(range_float_t))

// Use dynamic allocation to avoid memory mapping issues on DSP
static float complex *input = NULL;
static float complex *output = NULL;

static int32_t qhl_csqrt_acf(float complex *input, float complex *output, uint32_t size)
{
#if RUN_ON_HVX == 1
    return qhcomplex_hvx_csqrt_acf(input, output, size);
#else
    return qhcomplex_csqrt_acf(input, output, size);
#endif
}

int main(void)
{
#if RUN_ON_HVX == 1
    // Allocate aligned memory for HVX
    input = (float complex *)memalign(128, ARR_LEN * sizeof(float complex));
    output = (float complex *)memalign(128, ARR_LEN * sizeof(float complex));
#else
    input = (float complex *)malloc(ARR_LEN * sizeof(float complex));
    output = (float complex *)malloc(ARR_LEN * sizeof(float complex));
#endif

    if (input == NULL || output == NULL)
    {
        printf("Error: Memory allocation failed\n");
        return -1;
    }

    // Initialize output buffer to zero
    memset(output, 0, ARR_LEN * sizeof(float complex));

    for (uint32_t i = 0; i < ARR_LEN; ++i)
    {
        uint32_t idx0 = i % RANGE_CNT0;
        float real = ranges0[idx0].lo + (ranges0[idx0].hi - ranges0[idx0].lo) * ((float)rand() / (float)RAND_MAX);
        float imag = ranges0[idx0].lo + (ranges0[idx0].hi - ranges0[idx0].lo) * ((float)rand() / (float)RAND_MAX);
        input[i] = _F_COMPLEX_(real, imag);
    }

    measurement_start();
    for (int i = 0; i < NR_ITERATIONS; ++i)
    {
        qhl_csqrt_acf(input, output, ARR_LEN);
    }
    measurement_finish();
    uint64_t total_cycles = measurement_get_cycles();
    double   total_us     = measurement_get_us();
    double cpc  = (double)total_cycles / (double)NR_ITERATIONS;
    double cpm  = cpc  / (double)ARR_LEN;
    double uspc = total_us             / (double)NR_ITERATIONS;
    double uspm = uspc / (double)ARR_LEN;
#if RUN_ON_HVX == 1
    printf("Benchmark: qhcomplex_hvx_csqrt_acf (arr_len=%d, iterations=%d)\n", ARR_LEN, NR_ITERATIONS);
#else
    printf("Benchmark: qhcomplex_csqrt_acf (arr_len=%d, iterations=%d)\n", ARR_LEN, NR_ITERATIONS);
#endif
    printf("  CPC  (cycles/call)    : %10.4f\n", cpc);
    printf("  CPM  (cycles/element) : %10.4f\n", cpm);
    printf("  USPC (us/call)        : %10.6f\n", uspc);
    printf("  USPM (us/element)     : %10.6f\n", uspm);

    // Don't free memory on DSP - process exit will reclaim it
    // Freeing memalign'd memory can cause heap corruption on some DSP heaps
#if RUN_ON_HVX != 1
    free(input);
    free(output);
#endif

    return 0;
}
