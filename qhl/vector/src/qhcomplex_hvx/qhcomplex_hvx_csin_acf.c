/**=============================================================================
@file
    qhcomplex_hvx_csin_acf.c

@brief
    HVX function that computes the complex sine over the elements of an
    input array of float complex values.

    NOTE: Uses low-order polynomial approximations for sin/cos/sinh/cosh and
    is only accurate for small input magnitudes (|real| < 1, |imag| < 0.5).

    Function prototype
        int32_t qhcomplex_hvx_csin_acf(float complex *restrict input,
                                        float complex *restrict output,
                                        uint32_t size)

    Reference C code

       See qhcomplex_csin_f.S

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include <stddef.h>

#include "qhcomplex_hvx.h"
#include <hexagon_types.h>
#include <hexagon_protos.h>

#define VLEN 128

/* Polynomial approximation of sin(x) (Horner's method), valid for |x| < 1. */
static inline HVX_Vector hvx_sin_approx(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector c3 = Q6_V_vsplat_R(0x3D2AAAAB);  /* 1/24 */
    HVX_Vector c2 = Q6_V_vsplat_R(0x3E2AAAAB);  /* 1/6 */
    HVX_Vector one = Q6_V_vsplat_R(0x3F800000);

    HVX_Vector term = Q6_Vqf32_vmpy_VsfVsf(x2, c3);
    term = Q6_Vqf32_vsub_VsfVsf(c2, term);
    term = Q6_Vqf32_vmpy_VsfVsf(x2, term);
    term = Q6_Vqf32_vsub_VsfVsf(one, term);
    HVX_Vector result = Q6_Vqf32_vmpy_VsfVsf(x, term);

    return Q6_Vsf_equals_Vqf32(result);
}

/* Polynomial approximation of cos(x) (Horner's method), valid for |x| < 1. */
static inline HVX_Vector hvx_cos_approx(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector c1 = Q6_V_vsplat_R(0x3F000000);  /* 0.5 */
    HVX_Vector c2 = Q6_V_vsplat_R(0x3D2AAAAB);  /* 1/24 */
    HVX_Vector one = Q6_V_vsplat_R(0x3F800000);

    HVX_Vector term = Q6_Vqf32_vmpy_VsfVsf(x2, c2);
    term = Q6_Vqf32_vsub_VsfVsf(c1, term);
    term = Q6_Vqf32_vmpy_VsfVsf(x2, term);
    HVX_Vector result = Q6_Vqf32_vsub_VsfVsf(one, term);

    return Q6_Vsf_equals_Vqf32(result);
}

/* Polynomial approximation of sinh(x) (Horner's method), valid for |x| < 0.5. */
static inline HVX_Vector hvx_sinh_approx(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector c1 = Q6_V_vsplat_R(0x3E2AAAAB);  /* 1/6 */
    HVX_Vector c2 = Q6_V_vsplat_R(0x3C088889);  /* 1/120 */
    HVX_Vector one = Q6_V_vsplat_R(0x3F800000);

    HVX_Vector term = Q6_Vqf32_vmpy_VsfVsf(x2, c2);
    term = Q6_Vqf32_vadd_VsfVsf(c1, term);
    term = Q6_Vqf32_vmpy_VsfVsf(x2, term);
    term = Q6_Vqf32_vadd_VsfVsf(one, term);
    HVX_Vector result = Q6_Vqf32_vmpy_VsfVsf(x, term);

    return Q6_Vsf_equals_Vqf32(result);
}

/* Polynomial approximation of cosh(x) (Horner's method), valid for |x| < 0.5. */
static inline HVX_Vector hvx_cosh_approx(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector c1 = Q6_V_vsplat_R(0x3F000000);  /* 0.5 */
    HVX_Vector c2 = Q6_V_vsplat_R(0x3D2AAAAB);  /* 1/24 */
    HVX_Vector one = Q6_V_vsplat_R(0x3F800000);

    HVX_Vector term = Q6_Vqf32_vmpy_VsfVsf(x2, c2);
    term = Q6_Vqf32_vadd_VsfVsf(c1, term);
    term = Q6_Vqf32_vmpy_VsfVsf(x2, term);
    HVX_Vector result = Q6_Vqf32_vadd_VsfVsf(one, term);

    return Q6_Vsf_equals_Vqf32(result);
}

int32_t qhcomplex_hvx_csin_acf(float complex *restrict input, float complex *restrict output, uint32_t size)
{
    if ((input == NULL) || (output == NULL) || (size == 0))
    {
        return -1;
    }

    int stride = VLEN / (int)sizeof(float complex);  /* 16 complex per vector */
    int vec_iters = (int)size / stride;
    int tail_elems = (int)size % stride;

    const HVX_Vector *src = (const HVX_Vector *)input;
          HVX_Vector *dst = (HVX_Vector *)output;

    /* Main vectorized loop - process 16 complex numbers per iteration. */
    for (int i = 0; i < vec_iters; i++)
    {
        HVX_Vector v = *src++;

        HVX_VectorPair deinterleaved = Q6_W_vdeal_VVR(v, v, -4);
        HVX_Vector real = Q6_V_lo_W(deinterleaved);
        HVX_Vector imag = Q6_V_hi_W(deinterleaved);

        HVX_Vector sin_real = hvx_sin_approx(real);
        HVX_Vector cos_real = hvx_cos_approx(real);
        HVX_Vector sinh_imag = hvx_sinh_approx(imag);
        HVX_Vector cosh_imag = hvx_cosh_approx(imag);

        HVX_Vector real_out = Q6_Vqf32_vmpy_VsfVsf(sin_real, cosh_imag);
        HVX_Vector imag_out = Q6_Vqf32_vmpy_VsfVsf(cos_real, sinh_imag);
        real_out = Q6_Vsf_equals_Vqf32(real_out);
        imag_out = Q6_Vsf_equals_Vqf32(imag_out);

        HVX_VectorPair interleaved = Q6_W_vshuff_VVR(imag_out, real_out, -4);
        *dst++ = Q6_V_lo_W(interleaved);
    }

    /* Tail: remaining elements, handled with a predicated store. */
    if (tail_elems > 0)
    {
        int tail_bytes = tail_elems * (int)sizeof(float complex);
        HVX_VectorPred pred = Q6_Q_vsetq2_R(tail_bytes);

        HVX_Vector v = *src;

        HVX_VectorPair deinterleaved = Q6_W_vdeal_VVR(v, v, -4);
        HVX_Vector real = Q6_V_lo_W(deinterleaved);
        HVX_Vector imag = Q6_V_hi_W(deinterleaved);

        HVX_Vector sin_real = hvx_sin_approx(real);
        HVX_Vector cos_real = hvx_cos_approx(real);
        HVX_Vector sinh_imag = hvx_sinh_approx(imag);
        HVX_Vector cosh_imag = hvx_cosh_approx(imag);

        HVX_Vector real_out = Q6_Vqf32_vmpy_VsfVsf(sin_real, cosh_imag);
        HVX_Vector imag_out = Q6_Vqf32_vmpy_VsfVsf(cos_real, sinh_imag);
        real_out = Q6_Vsf_equals_Vqf32(real_out);
        imag_out = Q6_Vsf_equals_Vqf32(imag_out);

        HVX_VectorPair interleaved = Q6_W_vshuff_VVR(imag_out, real_out, -4);
        HVX_Vector tail_r = Q6_V_lo_W(interleaved);

        Q6_vmem_QRIV(pred, dst, tail_r);
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
