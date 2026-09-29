/**=============================================================================
@file
    qhblas_hvx_hermitian_transpose_acf.c

@brief
    HVX function that calculates the conjugate (Hermitian) transpose of a
    complex input matrix and stores the result in the complex output matrix.

    Function prototype
        int32_t qhblas_hvx_hermitian_transpose_acf(float complex *restrict input,
                                                      float complex *restrict output,
                                                      uint32_t m,
                                                      uint32_t n);

    Reference C code

        for (i = 0; i < m; i++)
            for (j = 0; j < n; j++)
                output[j*m+i] = conjf(input[i*n+j]);

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include "qhblas_hvx.h"
#include <hexagon_types.h>
#include <hexagon_protos.h>

#define VLEN 128

int32_t qhblas_hvx_hermitian_transpose_acf(
    float complex *restrict input,
    float complex *restrict output,
    uint32_t m,
    uint32_t n)
{
    if ((input == NULL) || (output == NULL) || (m == 0) || (n == 0))
    {
        return -1;
    }

    const int32_t stride = VLEN / (int32_t)sizeof(float complex); /* 16 complex per vector */

    HVX_Vector neg_mask = Q6_V_vsplat_R(0x80000000);

    float complex __attribute__((aligned(VLEN))) gather_buf[16];

    for (uint32_t j = 0; j < n; j++)
    {
        float complex *out_row = output + (size_t)j * m;

        uint32_t i = 0;
        for (; i + (uint32_t)stride <= m; i += (uint32_t)stride)
        {
            for (int32_t u = 0; u < stride; u++)
            {
                gather_buf[u] = input[(size_t)(i + (uint32_t)u) * n + j];
            }

            HVX_Vector gathered = *(HVX_Vector *)gather_buf;

            HVX_VectorPair deinterleaved = Q6_W_vdeal_VVR(gathered, gathered, -4);
            HVX_Vector real = Q6_V_lo_W(deinterleaved);
            HVX_Vector imag = Q6_V_hi_W(deinterleaved);

            imag = Q6_V_vxor_VV(imag, neg_mask);

            HVX_VectorPair interleaved = Q6_W_vshuff_VVR(imag, real, -4);
            HVX_Vector conjugated = Q6_V_lo_W(interleaved);

            *(HVX_UVector *)(out_row + i) = conjugated;
        }

        if (i < m)
        {
            uint32_t tail_count = m - i;

            for (uint32_t u = 0; u < tail_count; u++)
            {
                gather_buf[u] = input[(size_t)(i + u) * n + j];
            }

            HVX_Vector gathered = *(HVX_Vector *)gather_buf;

            HVX_VectorPair deinterleaved = Q6_W_vdeal_VVR(gathered, gathered, -4);
            HVX_Vector real = Q6_V_lo_W(deinterleaved);
            HVX_Vector imag = Q6_V_hi_W(deinterleaved);

            imag = Q6_V_vxor_VV(imag, neg_mask);

            HVX_VectorPair interleaved = Q6_W_vshuff_VVR(imag, real, -4);
            HVX_Vector conjugated = Q6_V_lo_W(interleaved);

            int32_t tail_bytes = (int32_t)tail_count * (int32_t)sizeof(float complex);
            HVX_VectorPred pred = Q6_Q_vsetq2_R(tail_bytes);
            Q6_vmem_QRIV(pred, (HVX_Vector *)(out_row + i), conjugated);
        }
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
