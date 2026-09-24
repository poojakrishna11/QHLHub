/**=============================================================================
@file
    bench_matmul_transpose_af.c

@brief
    Benchmark for measuring performance of qhblas_hvx_matmul_transpose_af function.

    Benchmark measures number of cycles needed for executing qhblas_hvx_matmul_transpose_af function
    certain number of times on randomly generated values.
    Performance is shown in cycles per call (CPC) and cycles per member (CPM) and it is calculated as

    CPC = elapsed_nr_of_cycles / nr_of_calls
    CPM = CPC / (height_of_output_mtx * width_of_output_mtx)

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HEXAGON_ARCH__ >= 68

#include <stdio.h>
#include <stdlib.h>
#include "qhl_common.h"
#include "qhmath.h"
#if (RUN_ON_HVX == 1)
    #include "qhblas_hvx.h"
#endif

#define M 16
#define N 100
#define P 140

static float input_mtx1[M * N];
static float input_mtx2[P * N];
static float output[M * P];

static int32_t qhl_matmul_transpose_af(float *restrict input_matrix1, float *restrict input_matrix2,
                                        float *restrict output, uint32_t m, uint32_t n, uint32_t p)
{
    #if (RUN_ON_HVX == 1)
        return qhblas_hvx_matmul_transpose_af(input_matrix1, input_matrix2, output, m, n, p);
    #else
        return 0;
    #endif
}

int main(void)
{
    #if(RUN_ON_HVX != 1)
        printf("Not supported for scalar\n");
        return 0;
    #endif

    for (uint32_t i = 0; i < M * N; ++i)
        input_mtx1[i] = (float)rand() / (float)RAND_MAX;
    for (uint32_t i = 0; i < P * N; ++i)
        input_mtx2[i] = (float)rand() / (float)RAND_MAX;

    performance_high();
    printf("Benchmark for qhl_matmul_transpose_af function:\n");

    double cpc = 0.0;
    double uspc = 0.0;
    for (uint32_t j = 0; j < NR_OF_ITERATIONS; ++j)
    {
        measurement_start();
        qhl_matmul_transpose_af(input_mtx1, input_mtx2, output, M, N, P);
        measurement_finish();
        cpc += measurement_get_cycles();
        uspc += measurement_get_us();
    }
    cpc /= (double)NR_OF_ITERATIONS;
    uspc /= (double)NR_OF_ITERATIONS;
    double cpm = cpc / (double)(M * P);
    double uspm = uspc / (double)(M * P);

    printf("  %11.4f CPC %11.4f MPS |  %11.4f CPM  %11.4f MPSpm | m=%lu n=%lu p=%lu\n",
           cpc, 1.0 / uspc, cpm, 1.0 / uspm, (unsigned long)M, (unsigned long)N, (unsigned long)P);

    performance_normal();
    return 0;
}

#else /* __HEXAGON_ARCH__ >= 68 */
#include <stdio.h>
int main()
{
    printf("HVX float is not supported for this architecture.\n");
    return 0;
}
#endif /* __HEXAGON_ARCH__ >= 68 */
