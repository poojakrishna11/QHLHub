/**=============================================================================
@file
    test_back_substitution_af.c

@brief
    Accuracy test for qhblas_hvx_back_substitution_af function

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HEXAGON_ARCH__ >= 68

#include <stdio.h>
#include <stdlib.h>

#include "qhmath.h"
#include "qhblas_hvx.h"
#include "qhblas_test.h"

#define M 300
#define TOLERANCE 0.001f

static float *input_mtx1;
static float *input_mtx2;
static float *output;
static float *ref_output;

void transpose(float *in, int row, int col)
{
    for(int i = 0; i < row; i++) {
        for(int j = 0; j < col; j++) {
            if(j>=i)
                continue;
            float temp = in[i*row+j];
            in[i*row+j] = in[j*row+i];
            in[j*row+i] = temp;
        }
    }
}

static void generate_input(uint32_t m)
{
    float lo = 1.0f;
    float hi = 2.0f;
    float random_value = 0;

    float *temp = (float*)malloc(sizeof(float)*M*M);

    for (size_t i = 0; i < m; i++)
    {
        for (size_t j = 0; j < m; j++)
        {
            if (j <= i)
            {
                random_value = (float)(lo + (hi - lo) * ((float)rand() / (float)RAND_MAX));
                if (j == i)
                    random_value *= (i + m);

                temp[i * m + j] = random_value;
                temp[j * m + i] = random_value;
            }
        }
    }

    qhblas_hvx_cholesky_decomposition_af(temp, input_mtx1, m);
    transpose(input_mtx1, m, m);

    for(size_t i = 0; i < m; i++) {
        random_value = (float)(lo + (hi - lo) * ((float)rand() / (float)RAND_MAX));
        input_mtx2[i] = random_value;
    }
    free(temp);
}

static void generate_ref_output(uint32_t m)
{
    float s;
    for(int i=m-1; i>=0; i--)
    {
        s=0;
        for(int j=i+1; j<m; j++)
        {
            s = s + input_mtx1[i*m + j]*ref_output[j];
        }
        ref_output[i]=(input_mtx2[i]-s)/input_mtx1[i*m + i];
    }
}

int main(void)
{
    float error = 0;
    uint32_t pass = 0;
    uint32_t fail = 0;

    float *in_mtx1 = (float*)malloc(sizeof(float) * M * M);
    float *in_mtx2 = (float*)malloc(sizeof(float)*M);
    float *op = (float*)malloc(sizeof(float)*M);
    float *ref_op = (float*)malloc(sizeof(float)*M);

    input_mtx1 = in_mtx1;
    input_mtx2 = in_mtx2;
    output = op;
    ref_output = ref_op;

    printf("Test for qhblas_hvx_back_substitution_af function:\n");

    for (uint32_t i = M; i <= M; ++i)
    {
        printf("Running accuracy tests for input matrix %dx%d...\n", i, i);

        generate_input(i);
        generate_ref_output(i);

        memset(output, 0, i * sizeof(float));
        qhblas_hvx_back_substitution_af(input_mtx1, input_mtx2, output, i);

        for (uint32_t j = 0; j < i; ++j)
        {
            error = ref_output[j] - output[j];
            if (error < 0)
                error = -error;
            if (error > TOLERANCE)
            {
                printf("Error: qhblas_hvx_back_substitution_af(x) = %.7f | OK = %.7f "
                       "| matrix size = %u x %u | i = %u\n",
                       output[j], ref_output[j], i, i, j);
                ++fail;
            }
            else
            {
                ++pass;
            }
        }
        memset(output, 0, i * sizeof(float));
        memset(ref_output, 0, i * sizeof(float));
    }

    printf("%s ", (fail == 0) ? "PASSED" : "FAILED");
    printf("(%u tests passed, %u failed)\n", pass, fail);

    free(input_mtx1);
    free(input_mtx2);
    free(ref_output);
    free(output);
    return 0;
}

#else /* __HEXAGON_ARCH__ >= 68 */
#include <stdio.h>
int main()
{
    printf("HVX float is not supported for this architecture.\n");
    return 0;
}
#endif
