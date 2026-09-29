/**=============================================================================
@file
    bench_matrix_transpose_int32_outofplace.c

@brief
    Benchmark for measuring performance of qhblas_hvx_matrix_transpose_int32_outofplace
    function.

    Benchmark measures number of cycles needed for executing the function
    certain number of times on randomly generated values.
    Performance is shown in cycles per call (CPC) and cycles per member (CPM) and it is calculated as

    CPC = elapsed_nr_of_cycles / nr_of_calls
    CPM = CPC / (height_of_mtx * width_of_mtx)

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

#define M 256
#define N 256

static int32_t input_mtx[M * N];
static int32_t output_mtx[M * N];

static int32_t qhl_matrix_transpose_int32_outofplace(int32_t *restrict input_matrix,
                                                       int32_t *restrict output_matrix,
                                                       uint32_t m, uint32_t n)
{
    #if (RUN_ON_HVX == 1)
        return qhblas_hvx_matrix_transpose_int32_outofplace(input_matrix, output_matrix, m, n);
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
        input_mtx[i] = (int32_t)rand();

    performance_high();
    printf("Benchmark for qhl_matrix_transpose_int32_outofplace function:\n");

    double cpc = 0.0;
    double uspc = 0.0;
    for (uint32_t j = 0; j < NR_OF_ITERATIONS; ++j)
    {
        measurement_start();
        qhl_matrix_transpose_int32_outofplace(input_mtx, output_mtx, M, N);
        measurement_finish();
        cpc += measurement_get_cycles();
        uspc += measurement_get_us();
    }
    cpc /= (double)NR_OF_ITERATIONS;
    uspc /= (double)NR_OF_ITERATIONS;
    double cpm = cpc / (double)(M * N);
    double uspm = uspc / (double)(M * N);
    printf("  %11.4f CPC %11.4f MPS |  %11.4f CPM  %11.4f MPSpm | matrix size = %lux%lu\n",
           cpc, 1.0 / uspc, cpm, 1.0 / uspm, (unsigned long)M, (unsigned long)N);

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
