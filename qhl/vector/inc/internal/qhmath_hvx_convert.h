/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#ifndef __QHMATH_HVX_CONVERT__
#define __QHMATH_HVX_CONVERT__

#include <stdint.h>
#include <stddef.h>
#include <hexagon_types.h>

#define vmem(A)     *((HVX_Vector *)(A))
#define vmemu(A)    *((HVX_UVector *)(A))
#define Q6_V_vmem_R(A) *((HVX_Vector*)(A))

#define HVX_INLINE_ALWAYS inline __attribute__((unused,always_inline))

#if __HVX_ARCH__ >= 68
/**
 * @brief       Converts a vector of IEEE 32-bit float elements to a vector of QFloat 32-bit elements.
 * @param[in]   vin           Vector of IEEE 32-bit float values.
 * @return      Vector of QFloat 32-bit values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf32_convert_vsf(HVX_Vector vin) {
    HVX_Vector vzero =  Q6_V_vzero();
    return Q6_Vqf32_vadd_VsfVsf(vin, vzero);
}

/**
 * @brief       Converts a vector of IEEE 16-bit float elements to a vector of QFloat 16-bit elements.
 * @param[in]   vin           Vector of IEEE 16-bit float values.
 * @return      Vector of QFloat 16-bit values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf16_convert_vhf(HVX_Vector vin) {
    HVX_Vector vzero =  Q6_V_vzero();
    return Q6_Vqf16_vadd_VhfVhf(vin, vzero);
}

/**
 * @brief       Converts a vector of QFloat 32-bit float elements to a vector of IEEE 32-bit elements.
 * @param[in]   vin           Vector of IEEE 32-bit float values.
 * @return      Vector of IEEE 32-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vsf_convert_vqf32(HVX_Vector vin) {
    return Q6_Vsf_equals_Vqf32(vin);
}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector of IEEE 16-bit elements.
 * @param[in]   vin           Vector of QFloat 16-bit float values.
 * @return      Vector of IEEE  16-bit values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_vqf16(HVX_Vector vin) {
    return Q6_Vhf_equals_Vqf16(vin);
}

/**
 * @brief       Converts a vector of QFloat 32-bit float elements to a vector of IEEE 16-bit elements.
 * @param[in]   vin_vp         Vector pair of IEEE 16-bit float values.
 * @return      Vector of IEEE 32-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_vqf32(HVX_VectorPair vin_vp) {
    HVX_Vector vout;
    vout =  Q6_Vhf_equals_Wqf32(vin_vp);
    return Q6_Vh_vdeal_Vh(vout);
}

/**
 * @brief       Converts a vector of IEEE 32-bit float elements to a vector of QFloat 32-bit float elements
 *              and modify each element in preparation for their final conversion to IEEE 16-bit float format.
 *              This function does the following operations:
 *                1. saturate the input to the maximum IEEE 16-bit float value,
 *                2. call qhmath_hvx_vqf32_convert_vsf,
 *                3. clear conditionally some of the lower bits so that the subsequent call to function qhmath_hvx_vhf_convert_vqf32
 *              will end-up rounding bits to even as part of the conversion to IEEE 16-bit float.
 *              example1: input=31208.0. Its mantissa is 0x73D000. The correct output of the conversion to IEEE 16-bit float should
 *                        be 31200.0. The lowest 13 bits of the input's mantissa is 0x1000, the 14th bit is 0, so no 1 should be added
 *                        according to IEEE round-to-near-even rule. However, the call to qhmath_hvx_vhf_convert_vqf32 will result in
 *                        performing Vd.hf=Vuu.qf32, which simply does (mantissa+0x1000)>>13 and results in adding 1 to the 13th bit.
 *                        To compensate for this unwanted addition, the 13th bit is cleared, thus adjusting the mantissa to 0x73C000.
 *              example2: input=5610.00048828125. Its mantissa is 0x2F5001. The correct output of the conversion to IEEE 16-bit float
 *                        should be 5612.0. Under IEEE's rounding rule, the 14th bit should be increased by 1, since the lowest 13 bits
 *                        of the mantissa is 0x1001. This is due to being an implied LSB=1 number system for QFloat, the Vd.qf32=vadd(Vu.sf,Vv.sf)
 *                        in the prior function call will set the LSB to be zero. This results in the mantissa is 0x57A800. If the
 *                        lowest 12 bits are 0x800 and the 13th bit is 0, the 12th bit will be cleared as in example 1. In other words,
 *                        if the IEEE mantissa LSB is 1, it should not trigger a clear of the bit as in the example 1.
 *              example3: input=5610.0009765625. Its mantissa is 0x2F5002. The correct output of the conversion to IEEE 16-bit float
 *                        should be 5612.0. Under IEEE's rounding rule, the 14th bit should be increased by 1, since the lowest 13 bits
 *                        of the mantissa is 0x1002. This is due to being an implied LSB=1 number system for QFloat, the Vd.qf32=vadd(Vu.sf,Vv.sf)
 *                        in the prior function call will right shift by 1 and set the LSB to be zero. This results in the mantissa being
 *                        0x2BD400. As a result, the same test to assess whether the two IEEE mantissa LSBs are equal to 0x2 is needed as
 *                        with example 2.
 *
 * @param[in]   vin         Vector of IEEE 32-bit float values.
 * @return      Vector of QFloat 32-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf32_convert_helper_sat_rte_vsf(HVX_Vector vin) {
    HVX_Vector sign = Q6_V_vand_VV(vin, Q6_V_vsplat_R(0x80000000));

    // get the absolute value by stripping the sign bit
    HVX_Vector vin_abs = Q6_V_vand_VV(vin, Q6_V_vsplat_R(0x7FFFFFFF));

    // 65504.0 is the largest number IEEE 16-bit float can represent. Numbers larger than this value
    // are saturated to this value.
    HVX_VectorPred vin_abs_gt_65536 = Q6_Q_vcmp_gt_VwVw(vin_abs, Q6_V_vsplat_R(0x47800000));
    HVX_Vector vin_capped = Q6_V_vmux_QVV(vin_abs_gt_65536, Q6_V_vsplat_R(0x47800000), vin_abs);

    // restore the sign part
    vin_capped = Q6_V_vor_VV(vin_capped, sign);

    HVX_Vector vout_qf32 = qhmath_hvx_vqf32_convert_vsf(vin_capped);

    // The subsequent conversion from QFloat32 to IEEE half float will round by adding half an LSB. This addition may go against the round-to-nearest-even
    // rule. The code below compensates for this addition by conditionally clearing the 11th bit of the mantissa. The conditions that must be met to clear
    // that bit are:
    // 1) the lowest 13 bits of mantissa is 0x800
    // 2) the original lowest two bits of IEEE float are not all zeros
    HVX_Vector vin_mask = Q6_V_vand_VV(vin, Q6_V_vsplat_R(0x3));
    HVX_VectorPred vin_mask_equ = Q6_Q_vcmp_eq_VwVw(vin_mask, Q6_V_vzero());
    // the last eight bits of 0x1FF00 and 0x80000 are exponent part of QFloat32
    HVX_Vector vout_qf32_mask = Q6_V_vand_VV(vout_qf32, Q6_V_vsplat_R(0x1FFF00));
    vout_qf32_mask = Q6_Q_vcmp_eqand_QVwVw(vin_mask_equ, vout_qf32_mask, Q6_V_vsplat_R(0x80000));
    HVX_Vector and_operand = Q6_V_vmux_QVV(vout_qf32_mask, Q6_V_vsplat_R(0xFFF7FFFF), Q6_V_vsplat_R(0xFFFFFFFF));

    // clear the 12th bit of the mantissa if meeting the above two conditions
    return Q6_V_vand_VV(vout_qf32, and_operand);
}


/**
 * @brief       Converts a vector of IEEE 32-bit float elements to a vector of IEEE 16-bit float elements.
 *              It uses QFloat instruction.
 * @param[in]   vin_vp         Vector pair of IEEE 32-bit float values.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_sat_rte_vsf(HVX_VectorPair vin_vp) {
    HVX_Vector vin_vp_l = Q6_V_lo_W(vin_vp);
    HVX_Vector vin_vp_h = Q6_V_hi_W(vin_vp);

    HVX_Vector vout_qf32_l = qhmath_hvx_vqf32_convert_helper_sat_rte_vsf(vin_vp_l);
    HVX_Vector vout_qf32_h = qhmath_hvx_vqf32_convert_helper_sat_rte_vsf(vin_vp_h);

    HVX_VectorPair vout_vp_qf32 = Q6_W_vcombine_VV(vout_qf32_h, vout_qf32_l);
    return qhmath_hvx_vhf_convert_vqf32(vout_vp_qf32);
}
#endif

/**
 * @brief       Converts a vector of IEEE 32-bit float elements to a vector of IEEE 16-bit float elements.
 *              This implementation saturates the value to the representable range of the 16-bit float.
 * @param[in]   vin           Vector of IEEE 32-bit float values.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_sat_soft_unpack_vsf(HVX_Vector vin) {
    HVX_Vector sign = Q6_V_vand_VV(vin, Q6_V_vsplat_R(0x80000000));

    // get the absolute value by stripping the sign bit
    HVX_Vector vin_abs = Q6_V_vand_VV(vin, Q6_V_vsplat_R(0x7FFFFFFF));

    // 65504.0 is the largest number IEEE 16-bit float can represent. Numbers larger than this value
    // are saturated to this value.
    HVX_VectorPred vin_abs_gt_65536 = Q6_Q_vcmp_gt_VwVw(vin_abs, Q6_V_vsplat_R(0x47800000));
    HVX_Vector vin_adj = Q6_V_vmux_QVV(vin_abs_gt_65536, Q6_V_vsplat_R(0x47800000), vin_abs);

    // 0x38800000=6.103515625e-05 is the smallest number that will result in a normalized number after conversion
    HVX_VectorPred vin_abs_lt_2_n14 = Q6_Q_vcmp_gt_VwVw(Q6_V_vsplat_R(0x38800000), vin_adj);

    // saturate all numbers smaller than smallest representable to zero
    vin_adj = Q6_V_vmux_QVV(vin_abs_lt_2_n14, Q6_V_vsplat_R(0x38000000), vin_adj);

    // abstract the lower 14 bits from the mantissa
    HVX_Vector mantissa_3fff=Q6_V_vand_VV(vin_adj, Q6_V_vsplat_R(0x3FFF));

    // 0x1000 is conditionally added to the mantissa part due to the round-to-nearest-even rounding mode
    const HVX_Vector const_1000 = Q6_V_vsplat_R(0x1000);
    HVX_VectorPred mantissa_3fff_equ = Q6_Q_vcmp_eq_VwVw(mantissa_3fff, const_1000);

    HVX_Vector add_operand_adj = Q6_V_vmux_QVV(mantissa_3fff_equ, Q6_V_vzero(), const_1000);
    vin_adj = Q6_Vw_vadd_VwVw(vin_adj, add_operand_adj);

    // abstract the higher 10 bits from the mantissa
    HVX_Vector mantissa = Q6_V_vand_VV(vin_adj, Q6_V_vsplat_R(0x007FE000));

    // abstract the exp part
    HVX_Vector expo = Q6_V_vand_VV(vin_adj, Q6_V_vsplat_R(0x7F800000));

    // shift left to let the exp align with the right position in a word
    expo = Q6_Vuw_vlsr_VuwR(expo, 23);

    // need to do the conversion for the coded exp part since float32's exp bias is 127
    // and float16's is 15.
    expo = Q6_Vw_vsub_VwVw(expo, Q6_V_vsplat_R(112));

    // shift the exp and mantissa to the position of higher 16 bits within the word
    expo = Q6_Vw_vasl_VwR(expo, 26);
    mantissa = Q6_Vw_vasl_VwR(mantissa, 3);

    // add the sign part
    HVX_Vector res = Q6_V_vor_VV(expo, sign);
    res = Q6_V_vor_VV(res, mantissa);

    return res;
}

/**
 * @brief       Converts a vector of IEEE 32-bit float elements to a vector of IEEE 16-bit float elements.
 *              This implementation saturates the value to the representable range of the 16-bit float.
 * @param[in]   vin_vp         Vector pair of IEEE 32-bit float values.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_sat_soft_vsf(HVX_VectorPair vin_vp) {
    HVX_Vector vin_vp_l = Q6_V_lo_W(vin_vp);
    HVX_Vector vin_vp_h = Q6_V_hi_W(vin_vp);

    HVX_Vector res_l = qhmath_hvx_vhf_convert_sat_soft_unpack_vsf(vin_vp_l);
    HVX_Vector res_h = qhmath_hvx_vhf_convert_sat_soft_unpack_vsf(vin_vp_h);

    return Q6_Vh_vpacko_VwVw(res_h, res_l);
}


/**
 * @brief       Round 32-bit mantissa to zero. Only used within the function qhmath_hvx_vw_convert_vqf32_rmode.
 * @param[in]   vout           Vector of IEEE 32-bit mantissa, after bit shift by vexp amount.
 * @param[in]   vxl            Vector of IEEE 32-bit mantissa, before bit shift by vexp amount.
 * @param[in]   vexp           Vector of exp.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_rtz_vw(HVX_Vector vout, HVX_Vector vxl, HVX_Vector vexp) {

    // Round to zero adjustment
    HVX_Vector vzero =  Q6_V_vzero();
    // Shift mantissa back to check for truncated bits
    HVX_Vector vchk = Q6_Vw_vasl_VwVw(vout, vexp);
    // If (bits truncated/differ) && (vout negative) -> round to zero, else no change
    HVX_VectorPred q1_vxlo_equ = Q6_Q_vcmp_eq_VwVw(vxl, vchk);
    HVX_VectorPred q1_vxlo_neq = Q6_Q_not_Q(q1_vxlo_equ);
    HVX_VectorPred q1_vxlo_rtz = Q6_Q_vcmp_gtand_QVwVw(q1_vxlo_neq, vzero, vout);
    HVX_Vector vone  = Q6_V_vsplat_R(1);
    HVX_Vector vout1 = Q6_Vw_vadd_VwVw(vout, vone);
    vout  = Q6_V_vmux_QVV(q1_vxlo_rtz, vout1, vout);

    return vout;
}

/**
 * @brief       Round 16-bit mantissa to zero. Only used within the function qhmath_hvx_vh_convert_vqf16_rmode.
 * @param[in]   vout           Vector of IEEE 16-bit mantissa, after bit shift by vexp amount.
 * @param[in]   vxl            Vector of IEEE 16-bit mantissa, before bit shift by vexp amount.
 * @param[in]   vexp           Vector of exp part.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_rtz_vh(HVX_Vector vout, HVX_Vector vxl, HVX_Vector vexp) {

    // Round to zero adjustment
    HVX_Vector vzero =  Q6_V_vzero();
    // Shift mantissa back to check for truncated bits
    HVX_Vector vchk = Q6_Vh_vasl_VhVh(vout, vexp);
    // If (bits truncated/differ) && (vout negative) -> round to zero, else no change
    HVX_VectorPred q1_vxlo_equ = Q6_Q_vcmp_eq_VhVh(vxl, vchk);
    HVX_VectorPred q1_vxlo_neq = Q6_Q_not_Q(q1_vxlo_equ);
    HVX_VectorPred q1_vxlo_rtz = Q6_Q_vcmp_gtand_QVhVh(q1_vxlo_neq, vzero, vout);
    HVX_Vector vone  = Q6_Vh_vsplat_R(1);
    HVX_Vector vout1 = Q6_Vh_vadd_VhVh(vout, vone);
    vout  = Q6_V_vmux_QVV(q1_vxlo_rtz, vout1, vout);

    return vout;
}

/**
 * @brief       Converts a vector of QFloat 32-bit float elements to a vector of int32 elements.
 * @param[in]   vxl           Vector of QFloat 32-bit float values.
 * @param[in]   rmode         0 - round to zero, -1 - fastest mode (rounding not specified)
 * @return      Vector of int32 values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vw_convert_vqf32_rmode(HVX_Vector vxl, int rmode) {

    HVX_Vector exp_mask = Q6_V_vsplat_R(0xff);
    HVX_Vector exp_offset = Q6_V_vsplat_R(149);   // 127 exp0 + 22 frac

    HVX_Vector el_exponent, vout;
    // Obtain the exponent part: bits (0-7)
    el_exponent = Q6_V_vand_VV(exp_mask, vxl);
    // Obtain the un-biased exponent: qfp offset(127) + max normalization factor(22 + 8) - exp = 149 - xp + 8
    el_exponent = Q6_Vw_vsub_VwVw(exp_offset, el_exponent);
    // Shift away the exponent (by 8)
    vxl = Q6_Vw_vasr_VwR(vxl, 8);
    // obtain the integer by compensating for exponent.
    vout = Q6_Vw_vasr_VwVw(vxl, el_exponent);

    if (rmode == 0) {   // Round to zero
        vout = qhmath_hvx_rtz_vw(vout, vxl, el_exponent);
    }

    return vout;
}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector of IEEE 16-bit float elements.
 * @param[in]   vin           Vector of QFloat 16-bit float values.
 * @param[in]   rmode         0 - round to zero, -1 - fastest mode (rounding not specified)
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vh_convert_vqf16_rmode(HVX_Vector vxl, int rmode) {

    HVX_Vector exp_mask = Q6_Vh_vsplat_R(0x1f);
    HVX_Vector exp_offset = Q6_Vh_vsplat_R(24);   // 15 exp0 + 9 frac

    HVX_Vector el_exponent, vout;
    // Obtain the Exponent part: bits (0-4)
    el_exponent = Q6_V_vand_VV(exp_mask, vxl);
    // Obtain the un-biased exponent: qfp offset(15) + max normalization factor(9 + 5) - exp = 24 - exp + 5
    el_exponent = Q6_Vh_vsub_VhVh(exp_offset, el_exponent);
    // Shift away the exponent (by 5)
    vxl = Q6_Vh_vasr_VhR(vxl, 5);
    // obtain the integer by compensating for exponent.
    vout = Q6_Vh_vasr_VhVh(vxl, el_exponent);

    if (rmode == 0) {   // Round to zero
        vout = qhmath_hvx_rtz_vh(vout, vxl, el_exponent);
    }

    return vout;
}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector of int32 elements.
 * @param[in]   vxl           Vector of QFloat 16-bit float values.
 * @param[in]   rmode         0 - round to zero, -1 - fastest mode (rounding not specified)
 * @return      Vector pair of int32 values.
 */
static HVX_INLINE_ALWAYS HVX_VectorPair qhmath_hvx_vw_convert_vqf16_rmode(HVX_Vector vxl, int rmode) {

    HVX_Vector exp_mask = Q6_Vh_vsplat_R(0x1f);
    HVX_Vector exp_offset = Q6_Vh_vsplat_R(29);   // 15 exp0 + 9 frac + 5 exp shift
    HVX_Vector mantissa_mask = Q6_Vh_vsplat_R(0xffe0);
    HVX_VectorPair  vxw_vp, el_exponent_vp;
    HVX_Vector el_exponent, vxl_w, vxh_w;
    HVX_Vector vzero =  Q6_V_vzero();
    // Obtain the Exponent part: bits (0-4)
    el_exponent = Q6_V_vand_VV(exp_mask, vxl);
    // Obtain the mantissa part: bits (5-15)
    vxl = Q6_V_vand_VV(mantissa_mask, vxl);
    // widen to 32-bits
    vxw_vp = Q6_Ww_vadd_VhVh(vxl,vzero);
    // Obtain the un-biased exponent: qfp offset(15) + max normalization factor(14) - exp
    el_exponent = Q6_Vh_vsub_VhVh(exp_offset, el_exponent);
    // Widen to 32-bits
    el_exponent_vp = Q6_Ww_vadd_VhVh(el_exponent,vzero);
    // obtain the integer by compensating for exponent.
    vxl_w  = Q6_Vw_vasr_VwVw(Q6_V_lo_W(vxw_vp), Q6_V_lo_W(el_exponent_vp));
    vxh_w  = Q6_Vw_vasr_VwVw(Q6_V_hi_W(vxw_vp), Q6_V_hi_W(el_exponent_vp));

    if (rmode == 0) {   // Round to zero
        vxl_w = qhmath_hvx_rtz_vw(vxl_w, Q6_V_lo_W(vxw_vp), Q6_V_lo_W(el_exponent_vp));
        vxh_w = qhmath_hvx_rtz_vw(vxh_w, Q6_V_hi_W(vxw_vp), Q6_V_hi_W(el_exponent_vp));
    }

    //return Q6_W_vcombine_VV(vxh_w, vxl_w);
    return  Q6_W_vshuff_VVR(vxh_w, vxl_w, -4);

}

/**
 * @brief       Converts a vector of QFloat 32-bit float elements to a vector of int32 elements.
 * @param[in]   vxl           Vector of QFloat 32-bit float values.
 * @return      Vector of int32 values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vw_convert_vqf32(HVX_Vector vxl) {

    return qhmath_hvx_vw_convert_vqf32_rmode(vxl, 0);
}

/**
 * @brief       Converts a vector of QFloat 32-bit float elements to a vector of uint32 elements.
 * @param[in]   vxl           Vector of QFloat 32-bit float values.
 * @return      Vector of uint32 values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vuw_convert_vqf32(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_VectorPred q1_vxl_neg;

    // Check if is value < zero
    q1_vxl_neg = Q6_Q_vcmp_gt_VwVw(vzero, vxl);
    // Clip values < zero (for unsigned result)
    vxl = Q6_V_vmux_QVV(q1_vxl_neg, vzero, vxl);

    return qhmath_hvx_vw_convert_vqf32_rmode(vxl, -1);

}

 /**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector int16 elements.
 * @param[in]   vxl           Vector of QFloat 16-bit float values.
 * @return      Vector of int16 values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vh_convert_vqf16(HVX_Vector vxl) {

    return qhmath_hvx_vh_convert_vqf16_rmode(vxl, 0);
}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector uint16 elements.
 * @param[in]   vxl           Vector of QFloat 16-bit float values.
 * @return      Vector of uint16 values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vuh_convert_vqf16(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_VectorPred q1_vxl_neg;

    // Check if is value < zero
    q1_vxl_neg = Q6_Q_vcmp_gt_VhVh(vzero, vxl);
    // Clip values < zero (for unsigned result)
    vxl = Q6_V_vmux_QVV(q1_vxl_neg, vzero, vxl);

    return qhmath_hvx_vh_convert_vqf16_rmode(vxl, -1);

}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector of int32 elements.
 * @param[in]   vxl           Vector of QFloat 16-bit float values.
 * @return      Vector pair of int32 values.
 */
static HVX_INLINE_ALWAYS HVX_VectorPair qhmath_hvx_vw_convert_vqf16(HVX_Vector vxl) {

    return qhmath_hvx_vw_convert_vqf16_rmode(vxl, 0);
}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector uint32 elements.
 * @param[in]   vxl           Vector of QFloat 16-bit float values.
 * @return      Vector pair of uint32 values.
 */
static HVX_INLINE_ALWAYS HVX_VectorPair qhmath_hvx_vuw_convert_vqf16(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_VectorPred q1_vxl_neg;

    // Check if is value < zero
    q1_vxl_neg = Q6_Q_vcmp_gt_VhVh(vzero, vxl);
    // Clip values < zero (for unsigned result)
    vxl = Q6_V_vmux_QVV(q1_vxl_neg, vzero, vxl);

    return qhmath_hvx_vw_convert_vqf16_rmode(vxl, -1);

}

/**
 * @brief       Converts a vector of uint32 elements to a vector of QFloat 32-bit elements.
 * @param[in]   vxl           Vector of uint32 values.
 * @return      Vector of QFloat 32-bit values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf32_convert_vuw(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_Vector exp_offset = Q6_V_vsplat_R(157); // 127 exp0 + 22 frac + 8 exp shift
    HVX_VectorPred  ql_equals_zero;
    HVX_Vector el_exponent, zl_norm_mantissa;


    // Check if any of the elements are zeros
    ql_equals_zero = Q6_Q_vcmp_eq_VwVw(vxl, vzero);
    // Count the Leading Sign bits
    el_exponent = Q6_Vw_vnormamt_Vw(vxl);
    // Normalize the input to obtain normalized mantissa
    zl_norm_mantissa = Q6_Vw_vasl_VwVw(vxl, el_exponent);
    // Obtain the exponent with qfp offset and normalization factor( 127 + (30 - normant) = 157 - normant)
    el_exponent = Q6_Vw_vsub_VwVw(exp_offset, el_exponent);
    // Append the exponent to the mantissa
    zl_norm_mantissa = Q6_Vw_vadd_VwVw(zl_norm_mantissa, el_exponent);
    // Handle Zero specially, zero is 0 in qfp
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_equals_zero, vzero, zl_norm_mantissa);

    return zl_norm_mantissa;

}
// This function converts a vector of int32 elements to a vector of qf32 elements.
// This is a bit slower than qhmath_hvx_vqf32_convert_vw as we need an explicit mask to get the Mantissa
// This is needed for int32 conversions

static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf32_convert_vw_masked(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_Vector minus_one = Q6_V_vsplat_R(0x80000000);
    HVX_Vector mant_neg_pow_2 = Q6_V_vsplat_R(0xc0000001);
    HVX_Vector exp_offset = Q6_V_vsplat_R(157); // 127 exp0 + 22 frac + 8 exp shift
    HVX_Vector exp_mask = Q6_V_vsplat_R(0xffffff00);
    HVX_VectorPred  ql_equals_zero, ql_neg_mantissa;
    HVX_Vector el_exponent, zl_norm_mantissa;


    // Check if any of the elements are zeros
    ql_equals_zero = Q6_Q_vcmp_eq_VwVw(vxl, vzero);
    // Count the Leading Sign bits
    el_exponent = Q6_Vw_vnormamt_Vw(vxl);
    // Normalize the input to obtain normalized mantissa
    zl_norm_mantissa = Q6_Vw_vasl_VwVw(vxl, el_exponent);
    // Truncate sign bit + mantissa bits to top 24 bits
    zl_norm_mantissa = Q6_V_vand_VV(zl_norm_mantissa, exp_mask);
    // Check if input element is a negative power of 2 (will become -1 after normalization)
    ql_neg_mantissa = Q6_Q_vcmp_eq_VwVw(zl_norm_mantissa, minus_one); //see if mantissa is -1
    // Obtain the exponent with qfp offset and normalization factor( 127 + (30 - normant) = 157 - normant)
    el_exponent = Q6_Vw_vsub_VwVw(exp_offset, el_exponent);
    // Correct mantissa  for negative numbers which are power of 2 (will become -1 after normalization)
    // Corrected mantissa is 0xc0000000, now adjust exponent by 1 as we have right shifted number by 1 to correct mantissa.
    // Hence choose num: 0xc0000001 when normalized number is -1
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_neg_mantissa, mant_neg_pow_2, zl_norm_mantissa);
    // Append the exponent to the mantissa
    zl_norm_mantissa = Q6_Vw_vadd_VwVw(zl_norm_mantissa, el_exponent);
    // Handle Zero specially, zero is 0 in qfp
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_equals_zero, vzero, zl_norm_mantissa);

    return zl_norm_mantissa;

}

/**
 * @brief       Converts a vector of int32 elements to a vector of QFloat 32-bit elements.
 * @param[in]   vxl           Vector of int32 values.
 * @return      Vector of QFloat 32-bit values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf32_convert_vw(HVX_Vector vxl) {
	return qhmath_hvx_vqf32_convert_vw_masked(vxl);
}

// This function converts a vector of uint32 elements to a vector of qf32 elments.
// This is a bit slower than qhmath_hvx_vqf32_convert_vuw as we need an explicit mask to get the Mantissa
// This is needed for uint32 conversions

static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf32_convert_vuw_masked(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_Vector exp_offset = Q6_V_vsplat_R(157); // 127 exp0 + 22 frac + 8 exp shift
    HVX_VectorPred  ql_equals_zero;
    HVX_Vector el_exponent, zl_norm_mantissa;

    // Check if any of the elements are zeros
    ql_equals_zero = Q6_Q_vcmp_eq_VwVw(vxl, vzero);
    // Count the Leading zeros
    el_exponent = Q6_Vuw_vcl0_Vuw(vxl);
    // Normalize the input to obtain normalized mantissa
    zl_norm_mantissa = Q6_Vw_vasl_VwVw(vxl, el_exponent);

    // Shift right 8 bits (clear out exponent) + 1 bit (unsigned = zero sign bit)
    zl_norm_mantissa = Q6_Vuw_vlsr_VuwR(zl_norm_mantissa, 9);
    // Shift back left 8 bits for exponent
    zl_norm_mantissa = Q6_Vw_vasl_VwR(zl_norm_mantissa, 8);
    HVX_Vector vone  = Q6_V_vsplat_R(1);
    el_exponent = Q6_Vw_vsub_VwVw(el_exponent, vone); // account for 0 sign bit

    // Obtain the exponent with qfp offset and normalization factor( 127 + (30 - normant) = 157 - normant)
    el_exponent = Q6_Vw_vsub_VwVw(exp_offset, el_exponent);
    // Append the exponent to the mantissa
    zl_norm_mantissa = Q6_Vw_vadd_VwVw(zl_norm_mantissa, el_exponent);
    // Handle Zero specially, zero is 0 in qfp
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_equals_zero, vzero, zl_norm_mantissa);

    return zl_norm_mantissa;


}


/**
 * @brief       Converts a vector of int16 elements to a vector of QFloat 16-bit float elements.
 * @param[in]   vxl           Vector of int16 values.
 * @return      Vector of QFloat 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf16_convert_vh(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_Vector minus_one = Q6_V_vsplat_R(0x80008000);
    HVX_Vector mant_neg_pow_2 = Q6_V_vsplat_R(0xc001c001);
    HVX_Vector exp_offset = Q6_V_vsplat_R(0x001d001d);
    HVX_Vector mantissa_mask = Q6_V_vsplat_R(0xffe0ffe0);
    HVX_VectorPred  ql_equals_zero, ql_neg_mantissa;
    HVX_Vector el_exponent, zl_norm_mantissa;

    ql_equals_zero = Q6_Q_vcmp_eq_VhVh(vxl, vzero);
    // Count the Leading Sign bits
    el_exponent = Q6_Vh_vnormamt_Vh(vxl);
    // Normalize the input to obtain normalized mantissa
    zl_norm_mantissa = Q6_Vh_vasl_VhVh(vxl, el_exponent);
    // Obtain the mantissa part: bits (15-6)
    zl_norm_mantissa = Q6_V_vand_VV(zl_norm_mantissa, mantissa_mask);
    // Check if input element is a negative power of 2 (will become -1 after normalization)
    ql_neg_mantissa = Q6_Q_vcmp_eq_VhVh(zl_norm_mantissa, minus_one); //see if mantissa is -1
    // Obtain the exponent with qfp offset and normalization factor( 15 + (14 - normant) = 29 - normant)
    el_exponent = Q6_Vh_vsub_VhVh(exp_offset, el_exponent);
    // Correct manttissa  for negative numbers which are power of 2 (will become -1 after normalization)
    // Corrected mantissa is 0xc000, now adjust exponent by 1 as we have right shifted number by 1 to correct mantissa.
    // Hence choose num: 0xc001 when normalized number is -1
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_neg_mantissa, mant_neg_pow_2, zl_norm_mantissa);
    // Append the exponent to the mantissa
    zl_norm_mantissa = Q6_Vh_vadd_VhVh(zl_norm_mantissa, el_exponent);
    // Handle Zero specially, zero is 0 in qfp
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_equals_zero, vzero, zl_norm_mantissa);

    return zl_norm_mantissa;
}

/**
 * @brief       Converts a vector of uint16 elements to a vector of QFloat 16-bit float elements.
 * @param[in]   vxl           Vector of uint16 values.
 * @return      Vector of QFloat 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf16_convert_vuh(HVX_Vector vxl) {

    HVX_Vector vzero =  Q6_V_vzero();
    HVX_Vector exp_offset = Q6_Vh_vsplat_R(29);   // 15 exp0 + 9 frac + 5 exp shift
    HVX_VectorPred  ql_equals_zero;
    HVX_Vector el_exponent, zl_norm_mantissa;

    ql_equals_zero = Q6_Q_vcmp_eq_VhVh(vxl, vzero);
    // Count the Leading zeros
    el_exponent = Q6_Vuh_vcl0_Vuh(vxl);
    // Normalize the input to obtain normalized mantissa
    zl_norm_mantissa = Q6_Vh_vasl_VhVh(vxl, el_exponent);

    // Shift right 5 bits (clear out exponent) + 1 bit (unsigned = zero sign bit)
    zl_norm_mantissa = Q6_Vuh_vlsr_VuhR(zl_norm_mantissa, 6);
    // Shift back left 5 bits for exponent
    zl_norm_mantissa = Q6_Vh_vasl_VhR(zl_norm_mantissa, 5);
    HVX_Vector vone  = Q6_Vh_vsplat_R(1);
    el_exponent = Q6_Vh_vsub_VhVh(el_exponent, vone); // account for 0 sign bit

    // Obtain the exponent with qfp offset and normalization factor( 15 + (14 - normant) = 29 - normant)
    el_exponent = Q6_Vh_vsub_VhVh(exp_offset, el_exponent);
    // Append the exponent to the mantissa
    zl_norm_mantissa = Q6_Vh_vadd_VhVh(zl_norm_mantissa, el_exponent);
    // Handle Zero specially, zero is 0 in qfp
    zl_norm_mantissa = Q6_V_vmux_QVV(ql_equals_zero, vzero, zl_norm_mantissa);

    return zl_norm_mantissa;

}

/**
 * @brief       Converts a vector of QFloat 16-bit float elements to a vector of QFloat 32-bit float elements.
 * @param[in]   vxl           Vector of QFloat 16-bit float values.
 * @return      Vector pair of QFloat 32-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_VectorPair qhmath_hvx_vqf32_convert_vqf16(HVX_Vector vxl) {
    HVX_VectorPair  vxw_vp, exponent_vp;
    HVX_Vector mantissa_mask = Q6_Vh_vsplat_R(0xffe0);
    HVX_Vector exp_mask = Q6_Vh_vsplat_R(0x1f);
    HVX_Vector exp_offset = Q6_Vh_vsplat_R(0x70);
    HVX_Vector mant32_shift = Q6_Vh_vsplat_R(0x10);
    HVX_Vector reql, reqh, vxl_w, vxh_w, mantissa;
    HVX_Vector el_exponent, eh_exponent;

    el_exponent = Q6_V_vand_VV(exp_mask, vxl);
    // Obtain the mantissa part: bits (5-15)
    mantissa = Q6_V_vand_VV(mantissa_mask, vxl);
    // Convert qf16 biassed exponent to qf32 biased exponent
    // new exp = exp + ( 127 (qf32 bias) -15(qf16 biass) ) = 112
    el_exponent = Q6_Vh_vadd_VhVh(exp_offset, el_exponent);

    vxw_vp = Q6_Ww_vunpack_Vh(mantissa);
    vxl_w = Q6_V_lo_W(vxw_vp);
    vxh_w = Q6_V_hi_W(vxw_vp);


    exponent_vp = Q6_Ww_vunpack_Vh(el_exponent);
    el_exponent = Q6_V_lo_W(exponent_vp);
    eh_exponent = Q6_V_hi_W(exponent_vp);
    // Convert q16 mantiss to q32 mantissa
    reql = Q6_Vw_vasl_VwVw(vxl_w, mant32_shift);
    reqh = Q6_Vw_vasl_VwVw(vxh_w, mant32_shift);
    // Add the exponent
    vxl_w = Q6_Vw_vadd_VwVw(reql, el_exponent);
    vxh_w = Q6_Vw_vadd_VwVw(reqh, eh_exponent);

    return Q6_W_vcombine_VV(vxh_w, vxl_w);
}

#if __HVX_ARCH__ >= 68
/**
 * @brief       Converts a vector of QFloat 32-bit float elements to a vector of QFloat 16-bit float elements.
 * @param[in]   vxl_vp           Vector pair of QFloat 32-bit float values.
 * @return      Vector of QFloat 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf16_convert_vqf32(HVX_VectorPair vxl_vp) {
    HVX_Vector vhf = qhmath_hvx_vhf_convert_vqf32(vxl_vp);
    return qhmath_hvx_vqf16_convert_vhf(vhf);
}

/**
 * @brief       Converts a vector of int32 elements to a vector of IEEE 16-bit float elements.
 * @param[in]   vxw_vp         Vector pair of uint32 float values.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_vw(HVX_VectorPair vxw_vp) {

    HVX_Vector vqf32_l, vqf32_h, vxl_w, vxh_w;
    HVX_VectorPair vqf32_vp;

    vxl_w = Q6_V_lo_W(vxw_vp);
    vxh_w = Q6_V_hi_W(vxw_vp);
    vqf32_l   = qhmath_hvx_vqf32_convert_vw(vxl_w);
    vqf32_h   = qhmath_hvx_vqf32_convert_vw(vxh_w);

    vqf32_vp = Q6_W_vcombine_VV(vqf32_h, vqf32_l);

    return qhmath_hvx_vhf_convert_vqf32(vqf32_vp);

}

/**
 * @brief       Converts a vector of int32 elements to a vector of QFloat 16-bit float elements.
 * @param[in]   vxw_vp         Vector pair of int32 float values.
 * @return      Vector of QFloat 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf16_convert_vw(HVX_VectorPair vxw_vp) {
    HVX_Vector vhf = qhmath_hvx_vhf_convert_vw(vxw_vp);
    return qhmath_hvx_vqf16_convert_vhf(vhf);
}

/**
 * @brief       Converts a vector of uint32 elements to a vector of IEEE 16-bit float elements.
 * @param[in]   vxw_vp         Vector pair of uint32 float values.
 * @return      Vector of IEEE 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vhf_convert_vuw(HVX_VectorPair vxw_vp) {

    HVX_Vector vqf32_l, vqf32_h, vxl_w, vxh_w;
    HVX_VectorPair vqf32_vp;

    vxl_w = Q6_V_lo_W(vxw_vp);
    vxh_w = Q6_V_hi_W(vxw_vp);
    vqf32_l   = qhmath_hvx_vqf32_convert_vuw(vxl_w);
    vqf32_h   = qhmath_hvx_vqf32_convert_vuw(vxh_w);

    vqf32_vp = Q6_W_vcombine_VV(vqf32_h, vqf32_l);

    return qhmath_hvx_vhf_convert_vqf32(vqf32_vp);

}

/**
 * @brief       Converts a vector of uint32 elements to a vector of QFloat 16-bit float elements.
 * @param[in]   vxw_vp         Vector pair of uint32 float values.
 * @return      Vector of QFloat 16-bit float values.
 */
static HVX_INLINE_ALWAYS HVX_Vector qhmath_hvx_vqf16_convert_vuw(HVX_VectorPair vxw_vp) {
    HVX_Vector vhf = qhmath_hvx_vhf_convert_vuw(vxw_vp);
    return qhmath_hvx_vqf16_convert_vhf(vhf);
}
#endif

#endif /* __QHMATH_HVX_CONVERT__  */
