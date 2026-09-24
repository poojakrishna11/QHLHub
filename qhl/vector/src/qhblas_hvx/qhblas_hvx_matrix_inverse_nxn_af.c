/**=============================================================================
@file
    qhblas_hvx_matrix_inverse_nxn_af.c

@brief
    HVX function that calculates the inverse of a 32-bit float NxN input
    matrix via Gauss-Jordan elimination on an augmented [A|I] matrix, and
    stores the result in the 32-bit float output matrix.

    Function prototype
        int32_t qhblas_hvx_matrix_inverse_nxn_af(float *restrict input_matrix,
                                                   float *restrict output_matrix,
                                                   float *restrict scratch,
                                                   uint32_t n);

    scratch must point to a caller-allocated, VLEN-byte aligned buffer of
    n * (2 * n) floats, used as the augmented [A|I] Gauss-Jordan workspace.

    Reference C code

        augment [A|I] into a n x 2n matrix
        for (p = 0; p < n; p++)
        {
            partial-pivot search column p, swap rows
            scale pivot row by 1/aug[p][p]
            for (r = 0; r < n; r++)
                if (r != p)
                    aug[r] -= aug[r][p] * aug[p]
        }
        output_matrix = right half of aug

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include <stddef.h>
#include "hvx_internal.h"
#include "qhmath.h"

#define MATRIX_INVERSE_SINGULAR_TOL 1e-10f

static inline void hvx_row_scale_af(float *restrict row, float scale, uint32_t count)
{
    int32_t stride = VLEN / (int32_t)sizeof(float);
    HVX_Vector zero_v = Q6_V_vzero();
    HVX_Vector scale_v = Q6_Vqf32_vadd_VsfVsf(Q6_V_vsplat_R(*(uint32_t *)&scale), zero_v);

    uint32_t k = 0;
    for (; k + (uint32_t)stride <= count; k += (uint32_t)stride)
    {
        HVX_Vector v = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row + k), zero_v);
        v = Q6_Vqf32_vmpy_Vqf32Vqf32(v, scale_v);
        *(HVX_UVector *)(row + k) = Q6_Vsf_equals_Vqf32(v);
    }

    if (k < count)
    {
        int32_t tail_bytes = (int32_t)(count - k) * (int32_t)sizeof(float);
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail_bytes);

        HVX_Vector v = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row + k), zero_v);
        v = Q6_Vqf32_vmpy_Vqf32Vqf32(v, scale_v);
        Q6_vmem_QRIV(pred, (HVX_Vector *)(row + k), Q6_Vsf_equals_Vqf32(v));
    }
}

static inline void hvx_row_eliminate_af(float *restrict row_dst, const float *restrict row_src,
                                         float factor, uint32_t count)
{
    int32_t stride = VLEN / (int32_t)sizeof(float);
    HVX_Vector zero_v = Q6_V_vzero();
    HVX_Vector factor_v = Q6_Vqf32_vadd_VsfVsf(Q6_V_vsplat_R(*(uint32_t *)&factor), zero_v);

    uint32_t k = 0;
    for (; k + (uint32_t)stride <= count; k += (uint32_t)stride)
    {
        HVX_Vector d = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_dst + k), zero_v);
        HVX_Vector s = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_src + k), zero_v);
        HVX_Vector prod = Q6_Vqf32_vmpy_Vqf32Vqf32(s, factor_v);
        d = Q6_Vqf32_vsub_Vqf32Vqf32(d, prod);
        *(HVX_UVector *)(row_dst + k) = Q6_Vsf_equals_Vqf32(d);
    }

    if (k < count)
    {
        int32_t tail_bytes = (int32_t)(count - k) * (int32_t)sizeof(float);
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail_bytes);

        HVX_Vector d = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_dst + k), zero_v);
        HVX_Vector s = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_src + k), zero_v);
        HVX_Vector prod = Q6_Vqf32_vmpy_Vqf32Vqf32(s, factor_v);
        d = Q6_Vqf32_vsub_Vqf32Vqf32(d, prod);
        Q6_vmem_QRIV(pred, (HVX_Vector *)(row_dst + k), Q6_Vsf_equals_Vqf32(d));
    }
}

int32_t qhblas_hvx_matrix_inverse_nxn_af(
    float *restrict input_matrix,
    float *restrict output_matrix,
    float *restrict scratch,
    uint32_t n)
{
    if ((input_matrix == NULL) || (output_matrix == NULL) || (scratch == NULL) || (n == 0))
    {
        return -1;
    }

    uint32_t n2 = 2u * n;
    float *aug = scratch;

    for (uint32_t i = 0; i < n; i++)
    {
        for (uint32_t j = 0; j < n; j++)
        {
            aug[i * n2 + j] = input_matrix[i * n + j];
        }
        for (uint32_t j = 0; j < n; j++)
        {
            aug[i * n2 + n + j] = (i == j) ? 1.0f : 0.0f;
        }
    }

    for (uint32_t p = 0; p < n; p++)
    {
        uint32_t pivot_row = p;
        float pivot_val = qhmath_abs_f(aug[p * n2 + p]);
        for (uint32_t r = p + 1; r < n; r++)
        {
            float cand = qhmath_abs_f(aug[r * n2 + p]);
            if (cand > pivot_val)
            {
                pivot_val = cand;
                pivot_row = r;
            }
        }

        if (pivot_val < MATRIX_INVERSE_SINGULAR_TOL)
        {
            return -1;
        }

        if (pivot_row != p)
        {
            float *row_p = aug + p * n2;
            float *row_r = aug + pivot_row * n2;
            for (uint32_t j = 0; j < n2; j++)
            {
                float tmp = row_p[j];
                row_p[j] = row_r[j];
                row_r[j] = tmp;
            }
        }

        float *pivot_ptr = aug + p * n2;
        hvx_row_scale_af(pivot_ptr, 1.0f / pivot_ptr[p], n2);

        for (uint32_t r = 0; r < n; r++)
        {
            if (r == p)
            {
                continue;
            }

            float *row_r = aug + r * n2;
            float factor = row_r[p];
            if (factor != 0.0f)
            {
                hvx_row_eliminate_af(row_r, pivot_ptr, factor, n2);
            }
        }
    }

    for (uint32_t i = 0; i < n; i++)
    {
        for (uint32_t j = 0; j < n; j++)
        {
            output_matrix[i * n + j] = aug[i * n2 + n + j];
        }
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
