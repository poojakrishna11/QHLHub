/**=============================================================================
@file
    qhblas_hvx_hermitian_matmul_acf.c

@brief
    HVX function that calculates the product of a Hermitian complex input
    matrix and a general complex input matrix (C = H * B) and stores the
    result in the complex output matrix.

    Function prototype
        int32_t qhblas_hvx_hermitian_matmul_acf(float complex *restrict H,
                                                  float complex *restrict B,
                                                  float complex *restrict C,
                                                  uint32_t m,
                                                  uint32_t k,
                                                  uint32_t n);

    Reference C code

        for (i = 0; i < m; i++)
            for (j = 0; j < n; j++)
            {
                C[i*n+j] = 0;
                for (kk = 0; kk < k; kk++)
                    C[i*n+j] += H[i*k+kk] * B[kk*n+j];
            }

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include "qhblas_hvx.h"
#include <hexagon_types.h>
#include <hexagon_protos.h>

#define VLEN 128

int32_t qhblas_hvx_hermitian_matmul_acf(
    float complex *restrict H,
    float complex *restrict B,
    float complex *restrict C,
    uint32_t m,
    uint32_t k,
    uint32_t n)
{
    if ((H == NULL) || (B == NULL) || (C == NULL) || (m == 0) || (k == 0) || (n == 0))
    {
        return -1;
    }

    const int32_t stride = VLEN / (int32_t)sizeof(float complex); /* 16 complex per vector */
    int32_t n_vecs = (int32_t)n / stride;
    int32_t n_tail = (int32_t)n % stride;

    HVX_Vector zero_v = Q6_V_vzero();

    for (uint32_t i = 0; i < m; i++)
    {
        const float complex *H_row = H + i * k;
        float complex *C_row = C + i * n;

        for (int32_t j_vec = 0; j_vec < n_vecs; j_vec++)
        {
            uint32_t j_base = (uint32_t)j_vec * (uint32_t)stride;

            HVX_Vector acc_real_qf = Q6_Vqf32_vadd_VsfVsf(zero_v, zero_v);
            HVX_Vector acc_imag_qf = Q6_Vqf32_vadd_VsfVsf(zero_v, zero_v);

            for (uint32_t kk = 0; kk < k; kk++)
            {
                float complex h_elem = H_row[kk];
                const float complex *B_row = B + (size_t)kk * n + j_base;

                HVX_Vector b_interleaved = *(const HVX_UVector *)B_row;
                HVX_VectorPair b_dealt = Q6_W_vdeal_VVR(zero_v, b_interleaved, -4);
                HVX_Vector b_real_v = Q6_V_lo_W(b_dealt);
                HVX_Vector b_imag_v = Q6_V_hi_W(b_dealt);

                uint32_t h_real_bits = *((uint32_t *)&h_elem);
                uint32_t h_imag_bits = *(((uint32_t *)&h_elem) + 1);
                HVX_Vector h_real_v = Q6_V_vsplat_R(h_real_bits);
                HVX_Vector h_imag_v = Q6_V_vsplat_R(h_imag_bits);

                HVX_Vector h_real_qf = Q6_Vqf32_vadd_VsfVsf(h_real_v, zero_v);
                HVX_Vector h_imag_qf = Q6_Vqf32_vadd_VsfVsf(h_imag_v, zero_v);
                HVX_Vector b_real_qf = Q6_Vqf32_vadd_VsfVsf(b_real_v, zero_v);
                HVX_Vector b_imag_qf = Q6_Vqf32_vadd_VsfVsf(b_imag_v, zero_v);

                HVX_Vector hr_br = Q6_Vqf32_vmpy_Vqf32Vqf32(h_real_qf, b_real_qf);
                HVX_Vector hi_bi = Q6_Vqf32_vmpy_Vqf32Vqf32(h_imag_qf, b_imag_qf);
                HVX_Vector hr_bi = Q6_Vqf32_vmpy_Vqf32Vqf32(h_real_qf, b_imag_qf);
                HVX_Vector hi_br = Q6_Vqf32_vmpy_Vqf32Vqf32(h_imag_qf, b_real_qf);

                HVX_Vector prod_real = Q6_Vqf32_vsub_Vqf32Vqf32(hr_br, hi_bi);
                HVX_Vector prod_imag = Q6_Vqf32_vadd_Vqf32Vqf32(hr_bi, hi_br);

                acc_real_qf = Q6_Vqf32_vadd_Vqf32Vqf32(acc_real_qf, prod_real);
                acc_imag_qf = Q6_Vqf32_vadd_Vqf32Vqf32(acc_imag_qf, prod_imag);
            }

            HVX_Vector result_real_sf = Q6_Vsf_equals_Vqf32(acc_real_qf);
            HVX_Vector result_imag_sf = Q6_Vsf_equals_Vqf32(acc_imag_qf);

            HVX_VectorPair result_pair = Q6_W_vshuff_VVR(result_imag_sf, result_real_sf, -4);
            HVX_Vector result_lo = Q6_V_lo_W(result_pair);

            *(HVX_UVector *)(C_row + j_base) = result_lo;
        }

        if (n_tail > 0)
        {
            uint32_t j_base = (uint32_t)n_vecs * (uint32_t)stride;

            HVX_Vector acc_real_qf = Q6_Vqf32_vadd_VsfVsf(zero_v, zero_v);
            HVX_Vector acc_imag_qf = Q6_Vqf32_vadd_VsfVsf(zero_v, zero_v);

            for (uint32_t kk = 0; kk < k; kk++)
            {
                float complex h_elem = H_row[kk];
                const float complex *B_row = B + (size_t)kk * n + j_base;

                HVX_Vector b_interleaved = *(const HVX_UVector *)B_row;
                HVX_VectorPair b_dealt = Q6_W_vdeal_VVR(zero_v, b_interleaved, -4);
                HVX_Vector b_real_v = Q6_V_lo_W(b_dealt);
                HVX_Vector b_imag_v = Q6_V_hi_W(b_dealt);

                uint32_t h_real_bits = *((uint32_t *)&h_elem);
                uint32_t h_imag_bits = *(((uint32_t *)&h_elem) + 1);
                HVX_Vector h_real_v = Q6_V_vsplat_R(h_real_bits);
                HVX_Vector h_imag_v = Q6_V_vsplat_R(h_imag_bits);

                HVX_Vector h_real_qf = Q6_Vqf32_vadd_VsfVsf(h_real_v, zero_v);
                HVX_Vector h_imag_qf = Q6_Vqf32_vadd_VsfVsf(h_imag_v, zero_v);
                HVX_Vector b_real_qf = Q6_Vqf32_vadd_VsfVsf(b_real_v, zero_v);
                HVX_Vector b_imag_qf = Q6_Vqf32_vadd_VsfVsf(b_imag_v, zero_v);

                HVX_Vector hr_br = Q6_Vqf32_vmpy_Vqf32Vqf32(h_real_qf, b_real_qf);
                HVX_Vector hi_bi = Q6_Vqf32_vmpy_Vqf32Vqf32(h_imag_qf, b_imag_qf);
                HVX_Vector hr_bi = Q6_Vqf32_vmpy_Vqf32Vqf32(h_real_qf, b_imag_qf);
                HVX_Vector hi_br = Q6_Vqf32_vmpy_Vqf32Vqf32(h_imag_qf, b_real_qf);

                HVX_Vector prod_real = Q6_Vqf32_vsub_Vqf32Vqf32(hr_br, hi_bi);
                HVX_Vector prod_imag = Q6_Vqf32_vadd_Vqf32Vqf32(hr_bi, hi_br);

                acc_real_qf = Q6_Vqf32_vadd_Vqf32Vqf32(acc_real_qf, prod_real);
                acc_imag_qf = Q6_Vqf32_vadd_Vqf32Vqf32(acc_imag_qf, prod_imag);
            }

            HVX_Vector result_real_sf = Q6_Vsf_equals_Vqf32(acc_real_qf);
            HVX_Vector result_imag_sf = Q6_Vsf_equals_Vqf32(acc_imag_qf);

            HVX_VectorPair result_pair = Q6_W_vshuff_VVR(result_imag_sf, result_real_sf, -4);
            HVX_Vector result_lo = Q6_V_lo_W(result_pair);

            int32_t tail_bytes = n_tail * (int32_t)sizeof(float complex);
            HVX_VectorPred pred = Q6_Q_vsetq2_R(tail_bytes);
            Q6_vmem_QRIV(pred, (HVX_Vector *)(C_row + j_base), result_lo);
        }
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
