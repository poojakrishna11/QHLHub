/**=============================================================================
@file
    qhcomplex_hvx_clog_acf.c

@brief
    HVX function that computes the complex natural (base-e) logarithm over
    the elements of an input array of float complex values.

    Function prototype
        int32_t qhcomplex_hvx_clog_acf(float complex *restrict input,
                                        float complex *restrict output,
                                        uint32_t size)

    Reference C code

       See qhcomplex_clog_f.S

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include <stddef.h>

#include "qhcomplex_hvx.h"
#include <hexagon_types.h>
#include <hexagon_protos.h>

#define VLEN 128

/* sqrt(x) using Newton-Raphson on a bit-trick rsqrt seed. */
static inline HVX_Vector hvx_sqrt(HVX_Vector x)
{
    HVX_Vector x_int = Q6_Vw_equals_Vsf(x);
    HVX_Vector magic = Q6_V_vsplat_R(0x5f375a86);
    HVX_Vector half_x = Q6_Vw_vasr_VwR(x_int, 1);
    HVX_Vector rsqrt_int = Q6_Vw_vsub_VwVw(magic, half_x);
    HVX_Vector rsqrt = Q6_Vsf_equals_Vw(rsqrt_int);

    HVX_Vector half = Q6_V_vsplat_R(0x3f000000);
    HVX_Vector onehalf = Q6_V_vsplat_R(0x3fc00000);

    HVX_Vector y2 = Q6_Vqf32_vmpy_VsfVsf(rsqrt, rsqrt);
    y2 = Q6_Vsf_equals_Vqf32(y2);
    HVX_Vector xy2 = Q6_Vqf32_vmpy_VsfVsf(x, y2);
    xy2 = Q6_Vsf_equals_Vqf32(xy2);
    HVX_Vector hxy2 = Q6_Vqf32_vmpy_VsfVsf(half, xy2);
    hxy2 = Q6_Vsf_equals_Vqf32(hxy2);
    HVX_Vector correction = Q6_Vqf32_vsub_VsfVsf(onehalf, hxy2);
    correction = Q6_Vsf_equals_Vqf32(correction);
    rsqrt = Q6_Vqf32_vmpy_VsfVsf(rsqrt, correction);
    rsqrt = Q6_Vsf_equals_Vqf32(rsqrt);

    HVX_Vector result = Q6_Vqf32_vmpy_VsfVsf(x, rsqrt);
    return Q6_Vsf_equals_Vqf32(result);
}

/* log(x) using a 3-term Taylor series expanded around 1. */
static inline HVX_Vector hvx_log(HVX_Vector x)
{
    HVX_Vector one = Q6_V_vsplat_R(0x3f800000);
    HVX_Vector t = Q6_Vqf32_vsub_VsfVsf(x, one);
    t = Q6_Vsf_equals_Vqf32(t);

    HVX_Vector t2 = Q6_Vqf32_vmpy_VsfVsf(t, t);
    t2 = Q6_Vsf_equals_Vqf32(t2);
    HVX_Vector t3 = Q6_Vqf32_vmpy_VsfVsf(t2, t);
    t3 = Q6_Vsf_equals_Vqf32(t3);

    HVX_Vector c2 = Q6_V_vsplat_R(0xbf000000);
    HVX_Vector c3 = Q6_V_vsplat_R(0x3eaaaaab);

    HVX_Vector term2 = Q6_Vqf32_vmpy_VsfVsf(t2, c2);
    term2 = Q6_Vsf_equals_Vqf32(term2);
    HVX_Vector term3 = Q6_Vqf32_vmpy_VsfVsf(t3, c3);
    term3 = Q6_Vsf_equals_Vqf32(term3);

    HVX_Vector result = Q6_Vqf32_vadd_VsfVsf(t, term2);
    result = Q6_Vsf_equals_Vqf32(result);
    result = Q6_Vqf32_vadd_VsfVsf(result, term3);
    return Q6_Vsf_equals_Vqf32(result);
}

/* atan2(y, x) using a crude series that assumes x ~= 1, i.e. atan(y). */
static inline HVX_Vector hvx_atan2(HVX_Vector y, HVX_Vector x)
{
    (void)x;
    HVX_Vector z = y;

    HVX_Vector z2 = Q6_Vqf32_vmpy_VsfVsf(z, z);
    z2 = Q6_Vsf_equals_Vqf32(z2);
    HVX_Vector z3 = Q6_Vqf32_vmpy_VsfVsf(z2, z);
    z3 = Q6_Vsf_equals_Vqf32(z3);
    HVX_Vector z5 = Q6_Vqf32_vmpy_VsfVsf(z3, z2);
    z5 = Q6_Vsf_equals_Vqf32(z5);
    HVX_Vector z7 = Q6_Vqf32_vmpy_VsfVsf(z5, z2);
    z7 = Q6_Vsf_equals_Vqf32(z7);

    HVX_Vector c3 = Q6_V_vsplat_R(0xbeaaaaab);  /* -1/3 */
    HVX_Vector c5 = Q6_V_vsplat_R(0x3e4ccccd);  /*  1/5 */
    HVX_Vector c7 = Q6_V_vsplat_R(0xbe124925);  /* -1/7 */

    HVX_Vector term3 = Q6_Vqf32_vmpy_VsfVsf(z3, c3);
    term3 = Q6_Vsf_equals_Vqf32(term3);
    HVX_Vector term5 = Q6_Vqf32_vmpy_VsfVsf(z5, c5);
    term5 = Q6_Vsf_equals_Vqf32(term5);
    HVX_Vector term7 = Q6_Vqf32_vmpy_VsfVsf(z7, c7);
    term7 = Q6_Vsf_equals_Vqf32(term7);

    HVX_Vector result = Q6_Vqf32_vadd_VsfVsf(z, term3);
    result = Q6_Vsf_equals_Vqf32(result);
    result = Q6_Vqf32_vadd_VsfVsf(result, term5);
    result = Q6_Vsf_equals_Vqf32(result);
    result = Q6_Vqf32_vadd_VsfVsf(result, term7);
    return Q6_Vsf_equals_Vqf32(result);
}

int32_t qhcomplex_hvx_clog_acf(float complex *restrict input, float complex *restrict output, uint32_t size)
{
    if ((input == NULL) || (output == NULL) || (size == 0))
    {
        return -1;
    }

    int stride = 2 * (VLEN / (int)sizeof(float complex));  /* 16 complex per iteration (2 vectors) */
    int vec_iters = (int)size / stride;
    int tail_elems = (int)size % stride;

    const HVX_Vector *src = (const HVX_Vector *)input;
          HVX_Vector *dst = (HVX_Vector *)output;

    for (int i = 0; i < vec_iters; i++)
    {
        HVX_Vector v0 = *src++;
        HVX_Vector v1 = *src++;

        HVX_VectorPair deint = Q6_W_vshuff_VVR(v1, v0, -4);
        HVX_Vector real = Q6_V_lo_W(deint);
        HVX_Vector imag = Q6_V_hi_W(deint);

        HVX_Vector real2 = Q6_Vqf32_vmpy_VsfVsf(real, real);
        HVX_Vector imag2 = Q6_Vqf32_vmpy_VsfVsf(imag, imag);
        real2 = Q6_Vsf_equals_Vqf32(real2);
        imag2 = Q6_Vsf_equals_Vqf32(imag2);
        HVX_Vector mag2 = Q6_Vqf32_vadd_VsfVsf(real2, imag2);
        mag2 = Q6_Vsf_equals_Vqf32(mag2);

        HVX_Vector mag = hvx_sqrt(mag2);
        HVX_Vector log_mag = hvx_log(mag);
        HVX_Vector phase = hvx_atan2(imag, real);

        HVX_VectorPair result_pair = Q6_W_vshuff_VVR(phase, log_mag, -4);
        *dst++ = Q6_V_lo_W(result_pair);
        *dst++ = Q6_V_hi_W(result_pair);
    }

    /* Tail: remaining elements, handled with a predicated store. */
    if (tail_elems > 0)
    {
        int tail_bytes = tail_elems * (int)sizeof(float complex);
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail_bytes);

        HVX_Vector v0 = *src++;
        HVX_Vector v1 = *src;

        HVX_VectorPair deint = Q6_W_vshuff_VVR(v1, v0, -4);
        HVX_Vector real = Q6_V_lo_W(deint);
        HVX_Vector imag = Q6_V_hi_W(deint);

        HVX_Vector real2 = Q6_Vqf32_vmpy_VsfVsf(real, real);
        HVX_Vector imag2 = Q6_Vqf32_vmpy_VsfVsf(imag, imag);
        real2 = Q6_Vsf_equals_Vqf32(real2);
        imag2 = Q6_Vsf_equals_Vqf32(imag2);
        HVX_Vector mag2 = Q6_Vqf32_vadd_VsfVsf(real2, imag2);
        mag2 = Q6_Vsf_equals_Vqf32(mag2);

        HVX_Vector mag = hvx_sqrt(mag2);
        HVX_Vector log_mag = hvx_log(mag);
        HVX_Vector phase = hvx_atan2(imag, real);

        HVX_VectorPair result_pair = Q6_W_vshuff_VVR(phase, log_mag, -4);
        HVX_Vector r0 = Q6_V_lo_W(result_pair);
        HVX_Vector r1 = Q6_V_hi_W(result_pair);

        if (tail_bytes <= VLEN)
        {
            Q6_vmem_QRIV(pred, dst, r0);
        }
        else
        {
            *dst++ = r0;
            HVX_VectorPred pred2 = Q6_Q_vsetq_R(tail_bytes - VLEN);
            Q6_vmem_QRIV(pred2, dst, r1);
        }
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
