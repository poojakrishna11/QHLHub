/**=============================================================================
@file
    qhcomplex_hvx_csqrt_acf.c

@brief
    HVX function that computes the complex square root over the elements of
    an input array of float complex values.

    Function prototype
        int32_t qhcomplex_hvx_csqrt_acf(float complex *restrict input,
                                         float complex *restrict output,
                                         uint32_t size)

    Reference C code

       See qhcomplex_csqrt_f.S

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#if __HVX_ARCH__ >= 68

#include <stddef.h>

#include "qhcomplex_hvx.h"
#include <hexagon_types.h>
#include <hexagon_protos.h>

#define VLEN 128
#define RSQRT_CONST     0x5f3759df
#define ONE_HALF        0x3f000000
#define THREE_HALVES_SF 0x3fc00000

/* Vectorized division num/den using a signed Newton-Raphson reciprocal (3 iterations). */
static inline HVX_Vector hvx_div_vf(HVX_Vector num, HVX_Vector den)
{
    HVX_Vector zero_v    = Q6_V_vzero();
    HVX_Vector one_sf    = Q6_V_vsplat_R(0x3F800000);
    HVX_Vector two_sf    = Q6_V_vsplat_R(0x40000000);
    HVX_Vector sign_mask = Q6_V_vsplat_R(0x80000000);

    HVX_Vector num_sign = Q6_V_vand_VV(num, sign_mask);
    HVX_Vector den_sign = Q6_V_vand_VV(den, sign_mask);
    HVX_Vector result_sign = Q6_V_vxor_VV(num_sign, den_sign);

    HVX_Vector num_abs = Q6_V_vand_VV(num, Q6_V_vnot_V(sign_mask));
    HVX_Vector den_abs = Q6_V_vand_VV(den, Q6_V_vnot_V(sign_mask));

    HVX_Vector num_qf = Q6_Vqf32_vadd_VsfVsf(num_abs, zero_v);
    HVX_Vector den_qf = Q6_Vqf32_vadd_VsfVsf(den_abs, zero_v);
    HVX_Vector one_qf = Q6_Vqf32_vadd_VsfVsf(one_sf, zero_v);
    HVX_Vector two_qf = Q6_Vqf32_vadd_VsfVsf(two_sf, zero_v);

    HVX_Vector r = one_qf;
    HVX_Vector t, e;

    t = Q6_Vqf32_vmpy_Vqf32Vqf32(den_qf, r);
    e = Q6_Vqf32_vsub_Vqf32Vqf32(two_qf, t);
    r = Q6_Vqf32_vmpy_Vqf32Vqf32(r, e);

    t = Q6_Vqf32_vmpy_Vqf32Vqf32(den_qf, r);
    e = Q6_Vqf32_vsub_Vqf32Vqf32(two_qf, t);
    r = Q6_Vqf32_vmpy_Vqf32Vqf32(r, e);

    t = Q6_Vqf32_vmpy_Vqf32Vqf32(den_qf, r);
    e = Q6_Vqf32_vsub_Vqf32Vqf32(two_qf, t);
    r = Q6_Vqf32_vmpy_Vqf32Vqf32(r, e);

    HVX_Vector result = Q6_Vqf32_vmpy_Vqf32Vqf32(num_qf, r);
    HVX_Vector result_sf = Q6_Vsf_equals_Vqf32(result);

    result_sf = Q6_V_vor_VV(result_sf, result_sign);

    return result_sf;
}

/* Vectorized sqrt via Newton-Raphson rsqrt (3 iterations) using a bit-trick seed. */
static inline HVX_Vector hvx_sqrt_vf(HVX_Vector sline)
{
    HVX_Vector rsqrtconst = Q6_V_vsplat_R(RSQRT_CONST);
    HVX_Vector onehalf = Q6_V_vsplat_R(ONE_HALF);
    HVX_Vector threehalfs = Q6_V_vsplat_R(THREE_HALVES_SF);
    HVX_Vector x2, y, temp;

    x2 = Q6_Vqf32_vmpy_VsfVsf(sline, onehalf);

    y = Q6_Vw_vasr_VwR(sline, 1);
    y = Q6_Vw_vsub_VwVw(rsqrtconst, y);

    /* 1st iteration */
    temp = Q6_Vqf32_vmpy_VsfVsf(y, y);
    temp = Q6_Vqf32_vmpy_Vqf32Vqf32(x2, temp);
    temp = Q6_Vsf_equals_Vqf32(temp);
    temp = Q6_Vqf32_vsub_VsfVsf(threehalfs, temp);
    temp = Q6_Vqf32_vmpy_VsfVsf(y, Q6_Vsf_equals_Vqf32(temp));

    /* 2nd iteration */
    y = temp;
    temp = Q6_Vqf32_vmpy_VsfVsf(y, y);
    temp = Q6_Vqf32_vmpy_Vqf32Vqf32(x2, temp);
    temp = Q6_Vsf_equals_Vqf32(temp);
    temp = Q6_Vqf32_vsub_VsfVsf(threehalfs, temp);
    temp = Q6_Vqf32_vmpy_VsfVsf(y, Q6_Vsf_equals_Vqf32(temp));

    /* 3rd iteration */
    y = temp;
    temp = Q6_Vqf32_vmpy_VsfVsf(y, y);
    temp = Q6_Vqf32_vmpy_Vqf32Vqf32(x2, temp);
    temp = Q6_Vsf_equals_Vqf32(temp);
    temp = Q6_Vqf32_vsub_VsfVsf(threehalfs, temp);
    temp = Q6_Vqf32_vmpy_VsfVsf(y, Q6_Vsf_equals_Vqf32(temp));

    temp = Q6_Vqf32_vmpy_VsfVsf(sline, temp);
    return Q6_Vsf_equals_Vqf32(temp);
}

/*
 * Complex sqrt: out = sqrt(in), where in/out are interleaved [real, imag, ...]
 * Algorithm:
 *   magnitude = sqrt(real^2 + imag^2)
 *   if real >= 0:
 *     out_real = sqrt((magnitude + real) / 2)
 *     out_imag = imag / (2 * out_real)
 *   else:
 *     out_imag = sign(imag) * sqrt((magnitude - real) / 2)
 *     out_real = imag / (2 * out_imag)
 */
int32_t qhcomplex_hvx_csqrt_acf(float complex *restrict input, float complex *restrict output, uint32_t size)
{
    if ((input == NULL) || (output == NULL) || (size == 0))
    {
        return -1;
    }

    int n = (int)size;
    int stride = (int)(VLEN / sizeof(float)) / 2;  /* 16 complex pairs per vector */
    int vec_iters = n / stride;
    int tail_elems = n % stride;

    const HVX_Vector *src = (const HVX_Vector *)input;
          HVX_Vector *dst = (HVX_Vector *)output;

    HVX_Vector zero_v = Q6_V_vzero();
    HVX_Vector half_v = Q6_V_vsplat_R(0x3f000000);  /* 0.5f */
    HVX_Vector two_v  = Q6_V_vsplat_R(0x40000000);  /* 2.0f */
    HVX_Vector tiny_v = Q6_V_vsplat_R(0x33800000);  /* 1e-7f (avoid div by zero) */

    /* Main loop: process 4 vectors (64 complex numbers) per iteration. */
    int i;
    for (i = 0; i < vec_iters / 4 * 4; i += 4)
    {
        HVX_Vector v0 = *src++;
        HVX_Vector v1 = *src++;
        HVX_Vector v2 = *src++;
        HVX_Vector v3 = *src++;

        HVX_VectorPair p01 = Q6_W_vshuff_VVR(v1, v0, -4);
        HVX_VectorPair p23 = Q6_W_vshuff_VVR(v3, v2, -4);

        HVX_Vector real_lo = Q6_V_lo_W(p01);
        HVX_Vector imag_lo = Q6_V_hi_W(p01);
        HVX_Vector real_hi = Q6_V_lo_W(p23);
        HVX_Vector imag_hi = Q6_V_hi_W(p23);

        HVX_Vector real2_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(real_lo, real_lo));
        HVX_Vector imag2_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(imag_lo, imag_lo));
        HVX_Vector mag2_lo  = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(real2_lo, imag2_lo));
        HVX_Vector mag_lo   = hvx_sqrt_vf(mag2_lo);

        HVX_Vector real2_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(real_hi, real_hi));
        HVX_Vector imag2_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(imag_hi, imag_hi));
        HVX_Vector mag2_hi  = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(real2_hi, imag2_hi));
        HVX_Vector mag_hi   = hvx_sqrt_vf(mag2_hi);

        HVX_Vector t1_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(mag_lo, real_lo));
        t1_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t1_lo, half_v));
        HVX_Vector sqrt_t1_lo = hvx_sqrt_vf(t1_lo);

        HVX_Vector t1_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(mag_hi, real_hi));
        t1_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t1_hi, half_v));
        HVX_Vector sqrt_t1_hi = hvx_sqrt_vf(t1_hi);

        HVX_Vector t2_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vsub_VsfVsf(mag_lo, real_lo));
        t2_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t2_lo, half_v));
        HVX_Vector sqrt_t2_lo = hvx_sqrt_vf(t2_lo);

        HVX_Vector t2_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vsub_VsfVsf(mag_hi, real_hi));
        t2_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t2_hi, half_v));
        HVX_Vector sqrt_t2_hi = hvx_sqrt_vf(t2_hi);

        HVX_VectorPred real_pos_lo = Q6_Q_vcmp_gt_VsfVsf(real_lo, zero_v);
        HVX_VectorPred real_pos_hi = Q6_Q_vcmp_gt_VsfVsf(real_hi, zero_v);

        HVX_Vector denom_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t1_lo));
        denom_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom_lo, tiny_v));
        HVX_Vector imag_div_lo = hvx_div_vf(imag_lo, denom_lo);

        HVX_Vector denom_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t1_hi));
        denom_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom_hi, tiny_v));
        HVX_Vector imag_div_hi = hvx_div_vf(imag_hi, denom_hi);

        HVX_Vector sign_mask = Q6_V_vsplat_R(0x80000000);
        HVX_Vector imag_sign_lo = Q6_V_vand_VV(imag_lo, sign_mask);
        HVX_Vector sqrt_t2_signed_lo = Q6_V_vor_VV(sqrt_t2_lo, imag_sign_lo);

        HVX_Vector denom2_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t2_signed_lo));
        denom2_lo = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom2_lo, tiny_v));
        HVX_Vector real_div_lo = hvx_div_vf(imag_lo, denom2_lo);

        HVX_Vector imag_sign_hi = Q6_V_vand_VV(imag_hi, sign_mask);
        HVX_Vector sqrt_t2_signed_hi = Q6_V_vor_VV(sqrt_t2_hi, imag_sign_hi);

        HVX_Vector denom2_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t2_signed_hi));
        denom2_hi = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom2_hi, tiny_v));
        HVX_Vector real_div_hi = hvx_div_vf(imag_hi, denom2_hi);

        HVX_Vector out_real_lo = Q6_V_vmux_QVV(real_pos_lo, sqrt_t1_lo, real_div_lo);
        HVX_Vector out_imag_lo = Q6_V_vmux_QVV(real_pos_lo, imag_div_lo, sqrt_t2_signed_lo);

        HVX_Vector out_real_hi = Q6_V_vmux_QVV(real_pos_hi, sqrt_t1_hi, real_div_hi);
        HVX_Vector out_imag_hi = Q6_V_vmux_QVV(real_pos_hi, imag_div_hi, sqrt_t2_signed_hi);

        HVX_VectorPair out_p01 = Q6_W_vshuff_VVR(out_imag_lo, out_real_lo, -4);
        HVX_VectorPair out_p23 = Q6_W_vshuff_VVR(out_imag_hi, out_real_hi, -4);

        *dst++ = Q6_V_lo_W(out_p01);
        *dst++ = Q6_V_hi_W(out_p01);
        *dst++ = Q6_V_lo_W(out_p23);
        *dst++ = Q6_V_hi_W(out_p23);
    }

    /* Remaining full vectors. */
    for (; i < vec_iters; i++)
    {
        HVX_Vector v0 = *src++;
        HVX_Vector v1 = *src++;

        HVX_VectorPair p = Q6_W_vshuff_VVR(v1, v0, -4);
        HVX_Vector real_v = Q6_V_lo_W(p);
        HVX_Vector imag_v = Q6_V_hi_W(p);

        HVX_Vector real2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(real_v, real_v));
        HVX_Vector imag2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(imag_v, imag_v));
        HVX_Vector mag2  = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(real2, imag2));
        HVX_Vector mag   = hvx_sqrt_vf(mag2);

        HVX_Vector t1 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(mag, real_v));
        t1 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t1, half_v));
        HVX_Vector sqrt_t1 = hvx_sqrt_vf(t1);

        HVX_Vector t2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vsub_VsfVsf(mag, real_v));
        t2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t2, half_v));
        HVX_Vector sqrt_t2 = hvx_sqrt_vf(t2);

        HVX_VectorPred real_pos = Q6_Q_vcmp_gt_VsfVsf(real_v, zero_v);

        HVX_Vector denom = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t1));
        denom = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom, tiny_v));
        HVX_Vector imag_div = hvx_div_vf(imag_v, denom);

        HVX_Vector sign_mask = Q6_V_vsplat_R(0x80000000);
        HVX_Vector imag_sign = Q6_V_vand_VV(imag_v, sign_mask);
        HVX_Vector sqrt_t2_signed = Q6_V_vor_VV(sqrt_t2, imag_sign);

        HVX_Vector denom2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t2_signed));
        denom2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom2, tiny_v));
        HVX_Vector real_div = hvx_div_vf(imag_v, denom2);

        HVX_Vector out_real = Q6_V_vmux_QVV(real_pos, sqrt_t1, real_div);
        HVX_Vector out_imag = Q6_V_vmux_QVV(real_pos, imag_div, sqrt_t2_signed);

        HVX_VectorPair out_p = Q6_W_vshuff_VVR(out_imag, out_real, -4);
        *dst++ = Q6_V_lo_W(out_p);
        *dst++ = Q6_V_hi_W(out_p);
    }

    /* Tail: predicated store. */
    if (tail_elems > 0)
    {
        int tail_bytes = tail_elems * 2 * (int)sizeof(float);  /* 2 floats per complex */
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail_bytes);

        HVX_Vector v0 = *src++;
        HVX_Vector v1 = *src;

        HVX_VectorPair p = Q6_W_vshuff_VVR(v1, v0, -4);
        HVX_Vector real_v = Q6_V_lo_W(p);
        HVX_Vector imag_v = Q6_V_hi_W(p);

        HVX_Vector real2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(real_v, real_v));
        HVX_Vector imag2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(imag_v, imag_v));
        HVX_Vector mag2  = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(real2, imag2));
        HVX_Vector mag   = hvx_sqrt_vf(mag2);

        HVX_Vector t1 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(mag, real_v));
        t1 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t1, half_v));
        HVX_Vector sqrt_t1 = hvx_sqrt_vf(t1);

        HVX_Vector t2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vsub_VsfVsf(mag, real_v));
        t2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(t2, half_v));
        HVX_Vector sqrt_t2 = hvx_sqrt_vf(t2);

        HVX_VectorPred real_pos = Q6_Q_vcmp_gt_VsfVsf(real_v, zero_v);

        HVX_Vector denom = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t1));
        denom = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom, tiny_v));
        HVX_Vector imag_div = hvx_div_vf(imag_v, denom);

        HVX_Vector sign_mask = Q6_V_vsplat_R(0x80000000);
        HVX_Vector imag_sign = Q6_V_vand_VV(imag_v, sign_mask);
        HVX_Vector sqrt_t2_signed = Q6_V_vor_VV(sqrt_t2, imag_sign);

        HVX_Vector denom2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vmpy_VsfVsf(two_v, sqrt_t2_signed));
        denom2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_VsfVsf(denom2, tiny_v));
        HVX_Vector real_div = hvx_div_vf(imag_v, denom2);

        HVX_Vector out_real = Q6_V_vmux_QVV(real_pos, sqrt_t1, real_div);
        HVX_Vector out_imag = Q6_V_vmux_QVV(real_pos, imag_div, sqrt_t2_signed);

        HVX_VectorPair out_p = Q6_W_vshuff_VVR(out_imag, out_real, -4);

        if (tail_bytes <= VLEN)
        {
            Q6_vmem_QRIV(pred, dst, Q6_V_lo_W(out_p));
        }
        else
        {
            *dst = Q6_V_lo_W(out_p);
            HVX_VectorPred pred2 = Q6_Q_vsetq_R(tail_bytes - VLEN);
            Q6_vmem_QRIV(pred2, dst + 1, Q6_V_hi_W(out_p));
        }
    }

    return 0;
}

#endif /* __HVX_ARCH__ >= 68 */
