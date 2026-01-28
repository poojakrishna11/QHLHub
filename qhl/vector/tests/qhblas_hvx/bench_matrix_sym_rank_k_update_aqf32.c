/**=============================================================================
@file
    bench_matrix_sym_rank_k_update_aqf32.c

@brief
    Benchmark for measuring performance of qhblas_hvx_matrix_sym_rank_k_update_aqf32 function.

    Benchmark measures number of cycles needed for executing qhblas_hvx_matrix_sym_rank_k_update_aqf32 function
    certain number of times on randomly generated values.
    Performance is shown in cycles per call (CPC) and cycles per member (CPM) and it is calculated as

    CPC = elapsed_nr_of_cycles / nr_of_calls
    CPM = CPC / (height_of_output_mtx * width_of_output_mtx)

Copyright (c) 2022 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HEXAGON_ARCH__ >= 68 && __HEXAGON_ARCH__ < 79

#include <stdio.h>
#include <stdlib.h>
#include "qhblas_hvx.h"
#include "qhblas_test.h"
#include "hvx_internal.h"

#define N 128

static range_float_t ranges0[] = {
    {-10000.0f, -0.001f},
    {-0.001f, -0.0f},
    {0.0f, 0.001f},
    {0.001f, 10000.0f},
};

static range_uint32_t vector_ranges[] = {
    {0, 100},
    {100, 500},
    {500, 1000},
    {1000, 5000},
};

static uint32_t lengths_of_arrays[VEC_LEN];
static float *input_mtx1;
static float *input_mtx2;

static void clear_cache(uint32_t length)
{
#if __hexagon__
    hexagon_buffer_cleaninv((uint8_t *)input_mtx1, N * N * sizeof(float));
    hexagon_buffer_cleaninv((uint8_t *)input_mtx2, N * length * sizeof(float));
#endif
}

#define RANGE_CNT0 (sizeof(ranges0) / sizeof(*ranges0))
#define RANGE_VECTOR (sizeof(vector_ranges) / sizeof(*vector_ranges))

static qf32_t convert_float_to_qf32_helper(float sf)
{
    qhl_hvx_vector_array temp_in;
    qhl_hvx_vector_array temp_out;
    temp_in.float32_array[0] = sf;

    temp_out.vector = Q6_Vqf32_vadd_VsfVsf(temp_in.vector, Q6_V_vzero());
    return temp_out.qf32_array[0];
}

void convert_to_qf32(float *in, qf32_t *out, int row, int col)
{
    for(size_t i = 0; i < row; i++)
    {
        for(size_t j = 0; j < col; j++)
        {
            out[i*col+j] = convert_float_to_qf32_helper(in[i*col+j]);
        }
    }

}

int main(void)
{
    BENCH_VECTOR_INIT_INPUT(lengths_of_arrays, VEC_LEN, vector_ranges, RANGE_VECTOR, RAND_MAX)

    performance_high();

    printf("Benchmark for qhblas_hvx_matrix_sym_rank_k_update_aqf32 function:\n");

    double cpc_sum = 0.0;
    double cpm_sum = 0.0;
    double uspc_sum = 0.0;
    double uspm_sum = 0.0;
    uint64_t length_sum = 0;
    for (uint32_t i = 0; i < RANGE_VECTOR; ++i)
    {
        double cpc = 0.0;
        double cpm = 0.0;
        double uspc = 0.0;
        double uspm = 0.0;
        uint32_t length = lengths_of_arrays[i];
        input_mtx1 = (float*)malloc(N*N*sizeof(float));
        input_mtx2 = (float*)malloc(N*length*sizeof(float));
        uint32_t *in_mtx1_qf32 = (uint32_t*)malloc(N*N*sizeof(uint32_t));
        uint32_t *in_mtx2_qf32 = (uint32_t*)malloc(N*length*sizeof(uint32_t));
        uint32_t *op_qf32 = (uint32_t*)malloc(N*N*sizeof(uint32_t));

        INIT_INPUT_FLOAT(input_mtx1, N * N, ranges0, RANGE_CNT0, RAND_MAX);
        INIT_INPUT_FLOAT(input_mtx2, N * length, ranges0, RANGE_CNT0, RAND_MAX);

        convert_to_qf32(input_mtx1, in_mtx1_qf32, N, N);
        convert_to_qf32(input_mtx2, in_mtx2_qf32, N, length);
        for (uint32_t j = 0; j < NR_OF_ITERATIONS; ++j)
        {
            clear_cache(length);
            measurement_start();
            qhblas_hvx_matrix_sym_rank_k_update_aqf32(in_mtx1_qf32, in_mtx2_qf32, op_qf32, N, length);
            measurement_finish();
            cpc += measurement_get_cycles();
            uspc += measurement_get_us();
        }
        cpc /= (double)NR_OF_ITERATIONS;
        cpm = cpc / (double)(N * length);
        uspc /= (double)NR_OF_ITERATIONS;
        uspm = uspc / (double)(N * length);
        length_sum += N * length;
        cpc_sum += cpc;
        uspc_sum += uspc;
        printf("  %11.4f CPC %11.4f MPS |  %11.4f CPM  %11.4f MPSpm | matix1 size = %lux%lu | matix2 size = %lux%lu\n",
               cpc, 1.0 / uspc, cpm, 1.0 / uspm, N, N, N, length);
        free(input_mtx1);
        free(input_mtx2);
        free(in_mtx1_qf32);
        free(in_mtx2_qf32);
        free(op_qf32);
    }
    cpm_sum = cpc_sum / (double)length_sum;
    uspm_sum = uspc_sum / (double)length_sum;
    printf("\nSummary:\n");
    printf("  %11.4f CPC %11.4f MPS | %11.4f CPM %11.4f MPSPM\n",
           cpc_sum, 1.0 / uspc_sum, cpm_sum, 1.0 / uspm_sum);

    performance_normal();

    return 0;
}

#else /* __HEXAGON_ARCH__ >= 68 && __HEXAGON_ARCH__ < 79 */
#include <stdio.h>
int main()
{
    printf("Not supported!\n");
    return 0;
}
#endif /* __HEXAGON_ARCH__ >= 68 && __HEXAGON_ARCH__ < 79 */
