/**=============================================================================
@file
    qhcomplex_hvx_ctan_acf.c

@brief
    HVX function that computes the complex tangent over the elements of an
    input array of float complex values.

    Function prototype
        int32_t qhcomplex_hvx_ctan_acf(float complex *restrict input,
                                        float complex *restrict output,
                                        uint32_t size)

    Reference C code

       See qhcomplex_ctan_f.S

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include <stddef.h>

#include "qhcomplex_hvx.h"
#include <hexagon_types.h>
#include <hexagon_protos.h>

#define VLEN 128

static inline HVX_Vector splat_float(float f)
{
    union { float f; int i; } u;
    u.f = f;
    return Q6_V_vsplat_R(u.i);
}

/* Polynomial approximation of sin(x) (Horner's method). */
static inline HVX_Vector approx_sin(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector x3 = Q6_Vqf32_vmpy_VsfVsf(x2, x);
    HVX_Vector x5 = Q6_Vqf32_vmpy_VsfVsf(x3, x2);
    HVX_Vector x7 = Q6_Vqf32_vmpy_VsfVsf(x5, x2);

    HVX_Vector c1 = splat_float(1.0f);
    HVX_Vector c3 = splat_float(-0.166666667f);
    HVX_Vector c5 = splat_float(0.008333333f);
    HVX_Vector c7 = splat_float(-0.000198413f);

    HVX_Vector t = Q6_Vqf32_vmpy_VsfVsf(x7, c7);
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x5, c5));
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x3, c3));
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x, c1));

    return Q6_Vsf_equals_Vqf32(t);
}

/* Polynomial approximation of cos(x) (Horner's method). */
static inline HVX_Vector approx_cos(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector x4 = Q6_Vqf32_vmpy_VsfVsf(x2, x2);
    HVX_Vector x6 = Q6_Vqf32_vmpy_VsfVsf(x4, x2);

    HVX_Vector c0 = splat_float(1.0f);
    HVX_Vector c2 = splat_float(-0.5f);
    HVX_Vector c4 = splat_float(0.041666667f);
    HVX_Vector c6 = splat_float(-0.001388889f);

    HVX_Vector t = Q6_Vqf32_vmpy_VsfVsf(x6, c6);
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x4, c4));
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x2, c2));
    t = Q6_Vqf32_vadd_VsfVsf(t, c0);

    return Q6_Vsf_equals_Vqf32(t);
}

/* Polynomial approximation of sinh(x) (Horner's method). */
static inline HVX_Vector approx_sinh(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector x3 = Q6_Vqf32_vmpy_VsfVsf(x2, x);
    HVX_Vector x5 = Q6_Vqf32_vmpy_VsfVsf(x3, x2);
    HVX_Vector x7 = Q6_Vqf32_vmpy_VsfVsf(x5, x2);

    HVX_Vector c1 = splat_float(1.0f);
    HVX_Vector c3 = splat_float(0.166666667f);
    HVX_Vector c5 = splat_float(0.008333333f);
    HVX_Vector c7 = splat_float(0.000198413f);

    HVX_Vector t = Q6_Vqf32_vmpy_VsfVsf(x7, c7);
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x5, c5));
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x3, c3));
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x, c1));

    return Q6_Vsf_equals_Vqf32(t);
}

/* Polynomial approximation of cosh(x) (Horner's method). */
static inline HVX_Vector approx_cosh(HVX_Vector x)
{
    HVX_Vector x2 = Q6_Vqf32_vmpy_VsfVsf(x, x);
    HVX_Vector x4 = Q6_Vqf32_vmpy_VsfVsf(x2, x2);
    HVX_Vector x6 = Q6_Vqf32_vmpy_VsfVsf(x4, x2);

    HVX_Vector c0 = splat_float(1.0f);
    HVX_Vector c2 = splat_float(0.5f);
    HVX_Vector c4 = splat_float(0.041666667f);
    HVX_Vector c6 = splat_float(0.001388889f);

    HVX_Vector t = Q6_Vqf32_vmpy_VsfVsf(x6, c6);
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x4, c4));
    t = Q6_Vqf32_vadd_VsfVsf(t, Q6_Vqf32_vmpy_VsfVsf(x2, c2));
    t = Q6_Vqf32_vadd_VsfVsf(t, c0);

    return Q6_Vsf_equals_Vqf32(t);
}

/* Reciprocal seed using bit manipulation on the exponent field. */
static inline HVX_Vector recip_seed(HVX_Vector x)
{
    HVX_Vector x_bits = Q6_V_equals_V(x);
    HVX_Vector exp_mask = Q6_V_vsplat_R(0x7F800000);
    HVX_Vector sign_mask = Q6_V_vsplat_R(0x80000000);

    HVX_Vector x_exp = Q6_V_vand_VV(x_bits, exp_mask);
    HVX_Vector bias_254 = Q6_V_vsplat_R(0x7F000000);
    HVX_Vector seed_exp = Q6_Vw_vsub_VwVw(bias_254, x_exp);
    HVX_Vector x_sign = Q6_V_vand_VV(x_bits, sign_mask);
    HVX_Vector seed = Q6_V_vor_VV(seed_exp, x_sign);

    return seed;
}

/*
 * Complex tangent: tan(x + iy) = sin(2x)/(cos(2x)+cosh(2y)) + i*sinh(2y)/(cos(2x)+cosh(2y))
 * Division is computed via a Newton-Raphson reciprocal (3 iterations).
 */
int32_t qhcomplex_hvx_ctan_acf(float complex *restrict input, float complex *restrict output, uint32_t size)
{
    if ((input == NULL) || (output == NULL) || (size == 0))
    {
        return -1;
    }

    const float *src = (const float *)input;
    float *dst = (float *)output;

    int stride = 8;  /* complex numbers per iteration */
    int vec_iters = (int)size / stride;
    int tail = (int)size % stride;

    HVX_Vector two = splat_float(2.0f);
    HVX_Vector vzero = Q6_V_vzero();

    for (int i = 0; i < vec_iters; i++)
    {
        const float *ptr = src;

        HVX_Vector v0 = *((HVX_Vector *)ptr);
        HVX_Vector v1 = *((HVX_Vector *)(ptr + 32));

        HVX_VectorPair deint = Q6_W_vdeal_VVR(v1, v0, -4);
        HVX_Vector reals = Q6_V_lo_W(deint);
        HVX_Vector imags = Q6_V_hi_W(deint);

        HVX_Vector real2 = Q6_Vqf32_vmpy_VsfVsf(reals, two);
        HVX_Vector imag2 = Q6_Vqf32_vmpy_VsfVsf(imags, two);
        real2 = Q6_Vsf_equals_Vqf32(real2);
        imag2 = Q6_Vsf_equals_Vqf32(imag2);

        HVX_Vector sin2r = approx_sin(real2);
        HVX_Vector cos2r = approx_cos(real2);
        HVX_Vector sinh2i = approx_sinh(imag2);
        HVX_Vector cosh2i = approx_cosh(imag2);

        HVX_Vector denom = Q6_Vqf32_vadd_VsfVsf(cos2r, cosh2i);
        denom = Q6_Vsf_equals_Vqf32(denom);

        HVX_Vector seed = recip_seed(denom);

        HVX_Vector denom_qf = Q6_Vqf32_vadd_VsfVsf(denom, vzero);
        HVX_Vector sin2r_qf = Q6_Vqf32_vadd_VsfVsf(sin2r, vzero);
        HVX_Vector sinh2i_qf = Q6_Vqf32_vadd_VsfVsf(sinh2i, vzero);
        HVX_Vector two_qf = Q6_Vqf32_vadd_VsfVsf(two, vzero);
        HVX_Vector recip = Q6_Vqf32_vadd_VsfVsf(seed, vzero);

        for (int iter = 0; iter < 3; iter++)
        {
            HVX_Vector tmp = Q6_Vqf32_vmpy_Vqf32Vqf32(denom_qf, recip);
            HVX_Vector err = Q6_Vqf32_vsub_Vqf32Vqf32(two_qf, tmp);
            recip = Q6_Vqf32_vmpy_Vqf32Vqf32(recip, err);
        }

        HVX_Vector res_real_qf = Q6_Vqf32_vmpy_Vqf32Vqf32(sin2r_qf, recip);
        HVX_Vector res_imag_qf = Q6_Vqf32_vmpy_Vqf32Vqf32(sinh2i_qf, recip);
        HVX_Vector res_real = Q6_Vsf_equals_Vqf32(res_real_qf);
        HVX_Vector res_imag = Q6_Vsf_equals_Vqf32(res_imag_qf);

        HVX_VectorPair interleaved = Q6_W_vshuff_VVR(res_imag, res_real, -4);
        HVX_Vector result = Q6_V_lo_W(interleaved);

        *((HVX_Vector *)dst) = result;

        src += 16;  /* 8 complex * 2 floats */
        dst += 16;
    }

    /* Tail */
    if (tail > 0)
    {
        int tail_floats = tail * 2;
        int tail_bytes = tail_floats * (int)sizeof(float);
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail_bytes);

        HVX_Vector v0 = *((HVX_Vector *)src);
        HVX_Vector v1 = *((HVX_Vector *)(src + 32));

        HVX_VectorPair deint = Q6_W_vdeal_VVR(v1, v0, -4);
        HVX_Vector reals = Q6_V_lo_W(deint);
        HVX_Vector imags = Q6_V_hi_W(deint);

        HVX_Vector real2 = Q6_Vqf32_vmpy_VsfVsf(reals, two);
        HVX_Vector imag2 = Q6_Vqf32_vmpy_VsfVsf(imags, two);
        real2 = Q6_Vsf_equals_Vqf32(real2);
        imag2 = Q6_Vsf_equals_Vqf32(imag2);

        HVX_Vector sin2r = approx_sin(real2);
        HVX_Vector cos2r = approx_cos(real2);
        HVX_Vector sinh2i = approx_sinh(imag2);
        HVX_Vector cosh2i = approx_cosh(imag2);

        HVX_Vector denom = Q6_Vqf32_vadd_VsfVsf(cos2r, cosh2i);
        denom = Q6_Vsf_equals_Vqf32(denom);

        HVX_Vector seed = recip_seed(denom);

        HVX_Vector denom_qf = Q6_Vqf32_vadd_VsfVsf(denom, vzero);
        HVX_Vector sin2r_qf = Q6_Vqf32_vadd_VsfVsf(sin2r, vzero);
        HVX_Vector sinh2i_qf = Q6_Vqf32_vadd_VsfVsf(sinh2i, vzero);
        HVX_Vector two_qf = Q6_Vqf32_vadd_VsfVsf(two, vzero);
        HVX_Vector recip = Q6_Vqf32_vadd_VsfVsf(seed, vzero);

        for (int iter = 0; iter < 3; iter++)
        {
            HVX_Vector tmp = Q6_Vqf32_vmpy_Vqf32Vqf32(denom_qf, recip);
            HVX_Vector err = Q6_Vqf32_vsub_Vqf32Vqf32(two_qf, tmp);
            recip = Q6_Vqf32_vmpy_Vqf32Vqf32(recip, err);
        }

        HVX_Vector res_real_qf = Q6_Vqf32_vmpy_Vqf32Vqf32(sin2r_qf, recip);
        HVX_Vector res_imag_qf = Q6_Vqf32_vmpy_Vqf32Vqf32(sinh2i_qf, recip);
        HVX_Vector res_real = Q6_Vsf_equals_Vqf32(res_real_qf);
        HVX_Vector res_imag = Q6_Vsf_equals_Vqf32(res_imag_qf);

        HVX_VectorPair interleaved = Q6_W_vshuff_VVR(res_imag, res_real, -4);
        HVX_Vector result = Q6_V_lo_W(interleaved);

        Q6_vmaskedstorenq_QAV(Q6_Q_not_Q(pred), (HVX_Vector *)dst, result);
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
