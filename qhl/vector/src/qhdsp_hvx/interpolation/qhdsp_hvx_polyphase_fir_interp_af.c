/**=============================================================================
@file
    qhdsp_hvx_polyphase_fir_interp_af.c

@brief
    Polyphase FIR interpolator for real float input, plus a companion
    phase-grouped-to-interleaved reorder helper, both HVX vectorized.

    Function prototypes
        int32_t qhdsp_hvx_polyphase_fir_interp_af(const float *restrict input,
                                                   float *restrict output,
                                                   const float *restrict coeffs,
                                                   uint32_t input_len,
                                                   uint32_t L,
                                                   uint32_t N)

        int32_t qhdsp_hvx_polyphase_interleave_af(const float *restrict phase_grouped,
                                                   float *restrict interleaved,
                                                   uint32_t length,
                                                   uint32_t L)

    qhdsp_hvx_polyphase_fir_interp_af: output_len = input_len * L.
    taps_per_phase = N / L. For output index n: phase = n % L,
    in_offset = n / L, phase_coeffs = coeffs + phase*taps_per_phase.
        output[n] = sum_{k=0}^{taps_per_phase-1} input[in_offset+k] * phase_coeffs[k]
                     (skipping terms where in_offset+k >= input_len)
    Each output's dot product is computed with genuine HVX qf32 vector
    multiply-accumulate over up to 32 taps at a time, followed by a tree
    reduction to a scalar. The per-tap input window is contiguous (stride 1),
    but is still gathered through a bounds-checked scalar loop into an
    aligned buffer before the vector MAC, since input has no guaranteed
    padding past input_len and an unmasked unaligned vector load could read
    out of bounds near the end of the buffer.

    qhdsp_hvx_polyphase_interleave_af: reorders a phase-grouped buffer into
    standard sample order. For the identity ordering used by this port's
    qhdsp_hvx_polyphase_fir_interp_af (whose output is already in standard
    interleaved order), this degenerates to an HVX-vectorized copy.

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/
#if __HVX_ARCH__ >= 68 && __HVX_ARCH__ < 79

#include "hvx_internal.h"

#ifndef VLEN
#define VLEN 128
#endif

#define QFLOATS_PER_VEC (VLEN/sizeof(float))

static inline float hvx_horizontal_sum_qf32(HVX_Vector acc_qf, HVX_Vector zero_v)
{
    HVX_Vector acc_sf = Q6_Vsf_equals_Vqf32(acc_qf);
    HVX_Vector r16 = Q6_V_vror_VR(acc_sf, 64);
    HVX_Vector s16 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_Vqf32Vqf32(
        Q6_Vqf32_vadd_VsfVsf(acc_sf, zero_v), Q6_Vqf32_vadd_VsfVsf(r16, zero_v)));
    HVX_Vector r8 = Q6_V_vror_VR(s16, 32);
    HVX_Vector s8 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_Vqf32Vqf32(
        Q6_Vqf32_vadd_VsfVsf(s16, zero_v), Q6_Vqf32_vadd_VsfVsf(r8, zero_v)));
    HVX_Vector r4 = Q6_V_vror_VR(s8, 16);
    HVX_Vector s4 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_Vqf32Vqf32(
        Q6_Vqf32_vadd_VsfVsf(s8, zero_v), Q6_Vqf32_vadd_VsfVsf(r4, zero_v)));
    HVX_Vector r2 = Q6_V_vror_VR(s4, 8);
    HVX_Vector s2 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_Vqf32Vqf32(
        Q6_Vqf32_vadd_VsfVsf(s4, zero_v), Q6_Vqf32_vadd_VsfVsf(r2, zero_v)));
    HVX_Vector r1 = Q6_V_vror_VR(s2, 4);
    HVX_Vector s1 = Q6_Vsf_equals_Vqf32(Q6_Vqf32_vadd_Vqf32Vqf32(
        Q6_Vqf32_vadd_VsfVsf(s2, zero_v), Q6_Vqf32_vadd_VsfVsf(r1, zero_v)));

    union { HVX_Vector v; float f[QFLOATS_PER_VEC]; } u;
    u.v = s1;
    return u.f[0];
}

static float polyphase_phase_dot(const float *restrict input,
                                 uint32_t input_len,
                                 uint32_t in_offset,
                                 const float *restrict phase_coeffs,
                                 uint32_t taps_per_phase,
                                 HVX_Vector zero_v,
                                 HVX_Vector zero_qf)
{
    uint32_t stride    = QFLOATS_PER_VEC;
    uint32_t vec_iters  = taps_per_phase / stride;
    uint32_t tail_taps  = taps_per_phase % stride;
    HVX_Vector acc_qf  = zero_qf;

    float gather_buf[QFLOATS_PER_VEC] __attribute__((aligned(VLEN)));

    for (uint32_t t = 0; t < vec_iters; t++)
    {
        uint32_t tap_base = t * stride;
        for (uint32_t i = 0; i < stride; i++)
        {
            uint32_t idx = in_offset + tap_base + i;
            gather_buf[i] = (idx < input_len) ? input[idx] : 0.0f;
        }

        HVX_Vector input_v = *(const HVX_Vector *)gather_buf;
        HVX_Vector coeff_v = *(const HVX_UVector *)(phase_coeffs + tap_base);
        HVX_Vector input_qf = Q6_Vqf32_vadd_VsfVsf(input_v, zero_v);
        HVX_Vector coeff_qf = Q6_Vqf32_vadd_VsfVsf(coeff_v, zero_v);
        acc_qf = Q6_Vqf32_vadd_Vqf32Vqf32(acc_qf, Q6_Vqf32_vmpy_Vqf32Vqf32(input_qf, coeff_qf));
    }

    if (tail_taps > 0)
    {
        float coeff_buf[QFLOATS_PER_VEC] __attribute__((aligned(VLEN)));
        uint32_t tap_base = vec_iters * stride;

        for (uint32_t i = 0; i < stride; i++)
        {
            if (i < tail_taps)
            {
                uint32_t idx = in_offset + tap_base + i;
                gather_buf[i] = (idx < input_len) ? input[idx] : 0.0f;
                coeff_buf[i]  = phase_coeffs[tap_base + i];
            }
            else
            {
                gather_buf[i] = 0.0f;
                coeff_buf[i]  = 0.0f;
            }
        }

        HVX_Vector input_v = *(const HVX_Vector *)gather_buf;
        HVX_Vector coeff_v = *(const HVX_Vector *)coeff_buf;
        HVX_Vector input_qf = Q6_Vqf32_vadd_VsfVsf(input_v, zero_v);
        HVX_Vector coeff_qf = Q6_Vqf32_vadd_VsfVsf(coeff_v, zero_v);
        acc_qf = Q6_Vqf32_vadd_Vqf32Vqf32(acc_qf, Q6_Vqf32_vmpy_Vqf32Vqf32(input_qf, coeff_qf));
    }

    return hvx_horizontal_sum_qf32(acc_qf, zero_v);
}

int32_t qhdsp_hvx_polyphase_fir_interp_af(const float *restrict input,
                                          float *restrict output,
                                          const float *restrict coeffs,
                                          uint32_t input_len,
                                          uint32_t L,
                                          uint32_t N)
{
    if ((input == NULL) || (output == NULL) || (coeffs == NULL) ||
        ((uint32_t) input & (VLEN-1)) || ((uint32_t) output & (VLEN-1)) ||
        ((uint32_t) coeffs & (VLEN-1)) ||
        (input_len == 0) || (L == 0) || (N == 0) || ((N % L) != 0))
    {
        return -1;
    }

    uint32_t taps_per_phase = N / L;
    uint32_t output_len     = input_len * L;
    uint32_t stride           = QFLOATS_PER_VEC;

    HVX_Vector zero_v  = Q6_V_vzero();
    HVX_Vector zero_qf = Q6_Vqf32_vadd_VsfVsf(zero_v, zero_v);

    float out_buf[QFLOATS_PER_VEC] __attribute__((aligned(VLEN)));

    for (uint32_t block_start = 0; block_start < output_len; block_start += stride)
    {
        uint32_t block_len = ((output_len - block_start) < stride) ? (output_len - block_start) : stride;

        for (uint32_t lane = 0; lane < block_len; lane++)
        {
            uint32_t n         = block_start + lane;
            uint32_t phase     = n % L;
            uint32_t in_offset = n / L;
            const float *phase_coeffs = coeffs + phase * taps_per_phase;

            out_buf[lane] = polyphase_phase_dot(input, input_len, in_offset,
                                                phase_coeffs, taps_per_phase,
                                                zero_v, zero_qf);
        }

        for (uint32_t lane = block_len; lane < stride; lane++)
        {
            out_buf[lane] = 0.0f;
        }

        if (block_len == stride)
        {
            *(HVX_Vector *)(output + block_start) = *(HVX_Vector *)out_buf;
        }
        else
        {
            HVX_VectorPred pred = Q6_Q_vsetq_R(block_len * (uint32_t)sizeof(float));
            Q6_vmem_QRIV(pred, (HVX_Vector *)(output + block_start), *(HVX_Vector *)out_buf);
        }
    }

    return 0;
}

int32_t qhdsp_hvx_polyphase_interleave_af(const float *restrict phase_grouped,
                                          float *restrict interleaved,
                                          uint32_t length,
                                          uint32_t L)
{
    if ((phase_grouped == NULL) || (interleaved == NULL) ||
        ((uint32_t) phase_grouped & (VLEN-1)) || ((uint32_t) interleaved & (VLEN-1)) ||
        (length == 0) || (L == 0))
    {
        return -1;
    }

    uint32_t stride    = QFLOATS_PER_VEC;
    uint32_t vec_iters  = length / stride;
    uint32_t tail       = length % stride;

    const HVX_Vector *src = (const HVX_Vector *)phase_grouped;
    HVX_Vector *dst = (HVX_Vector *)interleaved;

    for (uint32_t i = 0; i < vec_iters; i++)
    {
        HVX_Vector v = Q6_V_vlalign_VVR(*src, *src, 0);
        *dst = v;
        src++;
        dst++;
    }

    if (tail > 0)
    {
        HVX_VectorPred pred = Q6_Q_vsetq_R(tail * (uint32_t)sizeof(float));
        HVX_Vector v = Q6_V_vlalign_VVR(*src, *src, 0);
        Q6_vmem_QRIV(pred, dst, v);
    }

    return 0;
}
#endif /* __HVX_ARCH__ >= 68 && __HVX_ARCH__ < 79 */
