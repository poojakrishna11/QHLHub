/**=============================================================================
@file
    bench_bkfir_af.c

@brief
    Benchmark for measuring performance of qhdsp_hvx_bkfir_af function.

Copyright (c) 2020 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HEXAGON_ARCH__ >= 68

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <hexagon_cache.h>
#include "qhl_common.h"
#include "qhdsp_hvx.h"
#include <math.h>

#define VLEN 128

// generate randomly distributed float numbers in the range [lo, hi]
void init_data(float *input, uint32_t length, float lo, float hi)
{
    for (uint32_t i = 0; i < length; ++i)
    {
        input[i] = lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
    }
}

static void bkfir(float *xin, float *coefs, float taps, uint32_t length, float *yout)
{
  float sum;
  for (uint32_t i = 0; i < length; i++)  {
      sum = 0;

      for (uint32_t j = 0; j < taps; j++) {
         sum += coefs[j] * xin[i+j];
      }

      yout[i] = sum;
  }
}

int main(int argc, char* argv[])
{
    printf("Test for test_bkfir_af function:\n");

    int32_t blockSize, numTaps;
    int32_t failed = 0;
    /* -----------------------------------------------------*/
    /*  Get input parameters                                */
    /* -----------------------------------------------------*/
    if (argc != 3)
    {
        printf("Error: Usage is %s <blockSize> <numTaps>\n", argv[0]);
        return 1;
    }

    blockSize  = atoi(argv[1]);
    numTaps = atoi(argv[2]);

    /* -----------------------------------------------------*/
    /*  Allocate memory for input/output                    */
    /* -----------------------------------------------------*/
    float *input  = memalign(VLEN, (blockSize+numTaps)*sizeof(float));
    float *coefs = memalign(VLEN, numTaps*sizeof(float));
    float *output = memalign(VLEN, blockSize*sizeof(float));

    float *ref_output = memalign(VLEN, blockSize*sizeof(float));

    if (input == NULL || coefs == NULL || output == NULL)
    {
        printf("Error: Could not allocate Memory for image\n");
        return 1;
    }

    /* -----------------------------------------------------*/
    /*  Generate both the input and coefficients            */
    /* -----------------------------------------------------*/
    init_data((float *)coefs, numTaps, -1.0f, 1.0f);
    init_data((float *)input, blockSize+numTaps, -1.0f, 1.0f);

    /*------------------------------------------------------*/
    /*  Initialise output buffer to zero                    */
    /*------------------------------------------------------*/
    memset(output, 0, blockSize*sizeof(float));

    /* -----------------------------------------------------*/
    /*  Call test function                                  */
    /* -----------------------------------------------------*/

    bkfir(input, coefs, numTaps, blockSize, ref_output);
    qhdsp_hvx_bkfir_af(input, coefs, numTaps, blockSize, output);

    // Check outputs.
    for (uint32_t j = 0; j < blockSize; ++j)
    {
        if ((ref_output[j] - output[j]) > 0.00001)
        {
            failed++;
            printf("Error:\tOutput buffer | got = %f | OK = %f | "
                   " input length = %d | taps = %ld | "
                   "iter = %ld\n",
                   output[j], ref_output[j], blockSize, numTaps, j);
        }
    }

    if(failed == 0)
    {
        printf("SUCCESS\n");
    }

    free(input);
    free(coefs);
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
#endif /* __HEXAGON_ARCH__ >= 68 */
