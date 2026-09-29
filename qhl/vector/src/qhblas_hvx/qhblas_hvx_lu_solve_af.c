/**=============================================================================
@file
    qhblas_hvx_lu_solve_af.c

@brief
    HVX function that solves the linear system Ax = b for a 32-bit float
    square input matrix A and right-hand-side vector b, via partial-pivot
    LU decomposition followed by forward/backward substitution, storing the
    solution in the 32-bit float output vector x.

    Function prototype
        int32_t qhblas_hvx_lu_solve_af(float *restrict input_matrix,
                                         float *restrict input_vector,
                                         float *restrict output_vector,
                                         float *restrict lu_scratch,
                                         int32_t *restrict piv_scratch,
                                         uint32_t n);

    lu_scratch must point to a caller-allocated, VLEN-byte aligned buffer of
    n * n floats, used as the in-place LU decomposition workspace (a copy of
    input_matrix, since input_matrix itself is left unmodified). piv_scratch
    must point to a caller-allocated buffer of n int32_t values, used as the
    row-pivot permutation vector.

    Reference C code

        LU-decompose A (with partial pivoting) into piv, L, U (packed into A)
        solve Ly = Pb for y                 (forward substitution)
        solve Ux = y for x                  (backward substitution)

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include <stddef.h>
#include "hvx_internal.h"
#include "qhmath.h"

#define LU_SOLVE_SINGULAR_TOL 1e-12f

static inline void hvx_row_swap_af(float *restrict row_a, float *restrict row_b, uint32_t count)
{
    int32_t stride = VLEN / (int32_t)sizeof(float);
    uint32_t j = 0;
    for (; j + (uint32_t)stride <= count; j += (uint32_t)stride)
    {
        HVX_Vector va = *(HVX_UVector *)(row_a + j);
        HVX_Vector vb = *(HVX_UVector *)(row_b + j);
        *(HVX_UVector *)(row_a + j) = vb;
        *(HVX_UVector *)(row_b + j) = va;
    }

    for (; j < count; j++)
    {
        float tmp = row_a[j];
        row_a[j] = row_b[j];
        row_b[j] = tmp;
    }
}

static inline void hvx_row_saxpy_af(float *restrict row_i, const float *restrict row_k,
                                     float factor, uint32_t count)
{
    int32_t stride = VLEN / (int32_t)sizeof(float);
    HVX_Vector zero_v = Q6_V_vzero();
    HVX_Vector factor_v = Q6_Vqf32_vadd_VsfVsf(Q6_V_vsplat_R(*(uint32_t *)&factor), zero_v);

    uint32_t j = 0;
    for (; j + (uint32_t)stride <= count; j += (uint32_t)stride)
    {
        HVX_Vector k_v = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_k + j), zero_v);
        HVX_Vector i_v = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_i + j), zero_v);
        HVX_Vector prod = Q6_Vqf32_vmpy_Vqf32Vqf32(factor_v, k_v);
        HVX_Vector res = Q6_Vqf32_vsub_Vqf32Vqf32(i_v, prod);
        *(HVX_UVector *)(row_i + j) = Q6_Vsf_equals_Vqf32(res);
    }

    if (j < count)
    {
        int32_t tail_bytes = (int32_t)(count - j) * (int32_t)sizeof(float);
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail_bytes);

        HVX_Vector k_v = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_k + j), zero_v);
        HVX_Vector i_v = Q6_Vqf32_vadd_VsfVsf(*(const HVX_UVector *)(row_i + j), zero_v);
        HVX_Vector prod = Q6_Vqf32_vmpy_Vqf32Vqf32(factor_v, k_v);
        HVX_Vector res = Q6_Vqf32_vsub_Vqf32Vqf32(i_v, prod);
        Q6_vmem_QRIV(pred, (HVX_Vector *)(row_i + j), Q6_Vsf_equals_Vqf32(res));
    }
}

/* Partial-pivot LU decomposition (in-place on A). Row-swap and elimination
 * are vectorized; pivot search is inherently scalar/sequential. */
static int32_t hvx_lu_decompose_af(float *restrict A, int32_t *restrict piv, uint32_t n)
{
    for (uint32_t i = 0; i < n; i++)
    {
        piv[i] = (int32_t)i;
    }

    for (uint32_t k = 0; k < n - 1; k++)
    {
        uint32_t pivot_row = k;
        float max_val = qhmath_abs_f(A[k * n + k]);
        for (uint32_t i = k + 1; i < n; i++)
        {
            float val = qhmath_abs_f(A[i * n + k]);
            if (val > max_val)
            {
                max_val = val;
                pivot_row = i;
            }
        }

        if (max_val < LU_SOLVE_SINGULAR_TOL)
        {
            return -1;
        }

        if (pivot_row != k)
        {
            int32_t tmp_piv = piv[k];
            piv[k] = piv[pivot_row];
            piv[pivot_row] = tmp_piv;

            hvx_row_swap_af(&A[k * n], &A[pivot_row * n], n);
        }

        float pivot_inv = 1.0f / A[k * n + k];

        for (uint32_t i = k + 1; i < n; i++)
        {
            float factor = A[i * n + k] * pivot_inv;
            A[i * n + k] = factor;

            if (k + 1 < n)
            {
                hvx_row_saxpy_af(&A[i * n + k + 1], &A[k * n + k + 1], factor, n - k - 1);
            }
        }
    }

    return 0;
}

/* Forward/backward substitution are inherently sequential (each element
 * depends on all previously-computed elements of the same output array),
 * so they are not vectorized -- matches the reference algorithm. */
static void hvx_forward_substitute_af(const float *restrict L, const int32_t *restrict piv,
                                       const float *restrict b, float *restrict y, uint32_t n)
{
    for (uint32_t i = 0; i < n; i++)
    {
        float sum = b[piv[i]];
        for (uint32_t j = 0; j < i; j++)
        {
            sum -= L[i * n + j] * y[j];
        }
        y[i] = sum;
    }
}

static void hvx_backward_substitute_af(const float *restrict U, float *restrict x, uint32_t n)
{
    for (int32_t i = (int32_t)n - 1; i >= 0; i--)
    {
        float sum = x[i];
        for (uint32_t j = (uint32_t)i + 1; j < n; j++)
        {
            sum -= U[(uint32_t)i * n + j] * x[j];
        }
        x[i] = sum / U[(uint32_t)i * n + (uint32_t)i];
    }
}

int32_t qhblas_hvx_lu_solve_af(
    float *restrict input_matrix,
    float *restrict input_vector,
    float *restrict output_vector,
    float *restrict lu_scratch,
    int32_t *restrict piv_scratch,
    uint32_t n)
{
    if ((input_matrix == NULL) || (input_vector == NULL) || (output_vector == NULL)
        || (lu_scratch == NULL) || (piv_scratch == NULL) || (n == 0))
    {
        return -1;
    }

    for (uint32_t i = 0; i < n * n; i++)
    {
        lu_scratch[i] = input_matrix[i];
    }

    if (hvx_lu_decompose_af(lu_scratch, piv_scratch, n) != 0)
    {
        return -1;
    }

    /* output_vector holds y (forward substitution result), then is
     * overwritten in-place by backward substitution to hold x. */
    hvx_forward_substitute_af(lu_scratch, piv_scratch, input_vector, output_vector, n);
    hvx_backward_substitute_af(lu_scratch, output_vector, n);

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
