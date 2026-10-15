/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#ifndef _QHMATH_HVX_H
#define _QHMATH_HVX_H

#include <stdint.h>

/* Fixed data types with descriptive Q-format name */
//! @cond Doxygen_Suppress
typedef int16_t qhl_q0_t;
typedef int16_t qhl_q1_t;
typedef int16_t qhl_q2_t;
typedef int16_t qhl_q3_t;
typedef int16_t qhl_q4_t;
typedef int16_t qhl_q5_t;
typedef int16_t qhl_q6_t;
typedef int16_t qhl_q7_t;
typedef int16_t qhl_q8_t;
typedef int16_t qhl_q9_t;
typedef int16_t qhl_q10_t;
typedef int16_t qhl_q11_t;
typedef int16_t qhl_q12_t;
typedef int16_t qhl_q13_t;
typedef int16_t qhl_q14_t;
typedef int16_t qhl_q15_t;

typedef int32_t qhlw_q0_t;
typedef int32_t qhlw_q1_t;
typedef int32_t qhlw_q2_t;
typedef int32_t qhlw_q3_t;
typedef int32_t qhlw_q4_t;
typedef int32_t qhlw_q5_t;
typedef int32_t qhlw_q6_t;
typedef int32_t qhlw_q7_t;
typedef int32_t qhlw_q8_t;
typedef int32_t qhlw_q9_t;
typedef int32_t qhlw_q10_t;
typedef int32_t qhlw_q11_t;
typedef int32_t qhlw_q12_t;
typedef int32_t qhlw_q13_t;
typedef int32_t qhlw_q14_t;
typedef int32_t qhlw_q15_t;
typedef int32_t qhlw_q16_t;
typedef int32_t qhlw_q17_t;
typedef int32_t qhlw_q18_t;
typedef int32_t qhlw_q19_t;
typedef int32_t qhlw_q20_t;
typedef int32_t qhlw_q21_t;
typedef int32_t qhlw_q22_t;
typedef int32_t qhlw_q23_t;
typedef int32_t qhlw_q24_t;
typedef int32_t qhlw_q25_t;
typedef int32_t qhlw_q26_t;
typedef int32_t qhlw_q27_t;
typedef int32_t qhlw_q28_t;
typedef int32_t qhlw_q29_t;
typedef int32_t qhlw_q30_t;
typedef int32_t qhlw_q31_t;
typedef uint32_t qf32_t;
typedef uint16_t qf16_t;
//! @endcond
#ifdef __cplusplus
#define restrict __restrict__
extern "C" {
#endif

/** @defgroup qhmath_hvx_library QHMATH_HVX library
 *  @brief QHMATH_HVX library
 *  @{
 */

/** @defgroup qhmath_hvx_fixed_point_functions QHMATH_HVX fixed-point functions
 *  @brief QHMATH_HVX functions operating on vector(s) of fixed-point values
 *  @{
 */

/**
 * @brief       HVX function that clips 16-bit fixed-point values from input array and store results to the same-size output array.
 *              If particular member is greather than high_level parameter, its value is set to the high_level.
 *              If member's value is lower than low_level parameter, value of that member is set to the low_level.
 * @param[in]   input         Input vector of 16-bit fixed-point values.
 * @param[out]  output        Output vector of 16-bit fixed-point values where results will be stored.
 * @param[in]   size          Number of elements in input/output vector.
 * @param[in]   low_level     Minimum 16-bit fixed-point clipping value.
 * @param[in]   high_level    Maximum 16-bit fixed-point clipping value.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_clipping_ah(int16_t *input, int16_t *output, uint32_t size, int16_t low_level, int16_t high_level);

/**
 * @brief       HVX function that clips 32-bit fixed-point values from input array and store results to the same-size output array.
 *              If particular member is greather than high_level parameter, its value is set to the high_level.
 *              If member's value is lower than low_level parameter, value of that member is set to the low_level.
 * @param[in]   input         Input vector of 32-bit fixed-point values.
 * @param[out]  output        Output vector of 32-bit fixed-point values where results will be stored.
 * @param[in]   size          Number of elements in input/output vector.
 * @param[in]   low_level     Minimum 32-bit fixed-point clipping value.
 * @param[in]   high_level    Maximum 32-bit fixed-point clipping value.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_clipping_aw(int32_t *input, int32_t *output, uint32_t size, int32_t low_level, int32_t high_level);

/**
 * @brief       HVX function that computes the exponent on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q13 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-1,1)
 */
int32_t qhmath_hvx_exp_ah(qhl_q15_t *restrict input, qhl_q13_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the 2^(x) on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q14 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-1,1)
 */
int32_t qhmath_hvx_exp2_ah(qhl_q15_t *restrict input, qhl_q14_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the 10^(x) on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q11 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-1,1)
 */
int32_t qhmath_hvx_exp10_ah(qhl_q15_t *restrict input, qhl_q11_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent on 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input    	 Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output   	 Output array of 32-bit values in Q29 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-1,1)
 */
int32_t qhmath_hvx_exp_aw(qhlw_q31_t *restrict input, qhlw_q29_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the 2^(x) on 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q31 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-1,1)
 */
int32_t qhmath_hvx_exp2_aw(qhlw_q31_t *restrict input, qhlw_q31_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the 10^(x) on 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q25 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-1,1)
 */
int32_t qhmath_hvx_exp10_aw(qhlw_q31_t *restrict input, qhlw_q25_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the natural logarithm on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q15 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_log_ah(qhl_q15_t *restrict input, qhl_q15_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log2 on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q15 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_log2_ah(qhl_q15_t *restrict input, qhl_q15_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log10 on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q15 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_log10_ah(qhl_q15_t *restrict input, qhl_q15_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the natural logarithm on 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q25 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_log_aw(qhlw_q31_t *restrict input, qhlw_q25_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log2 on 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q28 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_log2_aw(qhlw_q31_t *restrict input, qhlw_q28_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log10 on 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q26 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_log10_aw(qhlw_q31_t *restrict input, qhlw_q26_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that divides each 16-bit fixed-point element in input_num array by
 *              corresponding 16-bit fixed-point in input_den array.
 * @param[in]   input_num  Input array of 16-bit fixed-point numerators in the same format as input_den.
 * @param[in]   input_den  Input array of 16-bit fixed-point denominators in the same format as input_num.
 * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
 * @param[in]   size       Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_div_ah(int16_t *input_num, int16_t *input_den, qhl_q8_t *output, uint32_t size);

/**
 * @brief       HVX function that divides each 32-bit fixed-point element in input_num array by
 *              corresponding 32-bit fixed-point in input_den array.
 * @param[in]   input_num  Input array of 32-bit fixed-point numerators in the same format as input_den.
 * @param[in]   input_den  Input array of 32-bit fixed-point denominators in the same format as input_num.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 * @param[in]   size       Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_div_aw(int32_t *input_num, int32_t *input_den, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the reciprocal value on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q14 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_inv_ah(qhl_q15_t *restrict input, qhl_q14_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the reciprocal value of 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q27 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_inv_aw(qhlw_q31_t *restrict input, qhlw_q27_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the square root on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q15 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_sqrt_ah(qhl_q15_t *restrict input, qhl_q15_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the square root of 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q29 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_sqrt_aw(qhlw_q31_t *restrict input, qhlw_q29_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse square root on 16-bit fixed-point values and stores result in
 *              16-bit fixed-point output array.
 * @param[in]   input            Input array of 16-bit values in Q15 format. No alignment constraints.
 * @param[out]  output           Output array of 16-bit values in Q14 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_rsqrt_ah(qhl_q15_t *restrict input, qhl_q14_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse square root of 32-bit fixed-point values and stores result in
 *              32-bit fixed-point output array.
 * @param[in]   input            Input array of 32-bit values in Q31 format. No alignment constraints.
 * @param[out]  output           Output array of 32-bit values in Q27 format where results will be stored.
 * @param[in]   size             Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (0.5,1)
 */
int32_t qhmath_hvx_rsqrt_aw(qhlw_q31_t *restrict input, qhlw_q27_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the hypotenuse where inputs are two arrays of 16-bit fixed-point values
 *              and result is stored into array of 16-bit fixed-point values.
 * @param[in]   input_1 Input1 array of 16-bit elements in Q14 format.
 * @param[in]   input_2 Input2 array of 16-bit elements in Q14 format.
 * @param[out]  output  Output array of 16-bit elements in Q14 format.
 * @param[in]   size    Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_hypot_ah(int16_t *restrict input_1, int16_t *restrict input_2, int16_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the hypotenuse where inputs are two arrays of 32-bit fixed-point values
 *              and result is stored into array of 32-bit fixed-point values.
 * @param[in]   input_1 Input1 array of 32-bit elements in Q31 format.
 * @param[in]   input_2 Input2 array of 32-bit elements in Q31 format.
 * @param[out]  output  Output array of 32-bit elements in Q30 format.
 * @param[in]   size    Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_hypot_aw(int32_t *restrict input_1, int32_t *restrict input_2, int32_t *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse cosine for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_acos_ah(qhl_q15_t *input, qhl_q13_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse cosine for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_acos_aw(qhlw_q31_t *input, qhlw_q23_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse sine for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_asin_ah(qhl_q15_t *input, qhl_q14_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse sine for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_asin_aw(qhlw_q31_t *input, qhlw_q23_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse tangent for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-16,16)
 */
int32_t qhmath_hvx_atan_ah(qhl_q11_t *input, qhl_q14_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse tangent for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-16,16)
 */
int32_t qhmath_hvx_atan_aw(qhlw_q27_t *input, qhlw_q30_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic cosine for elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_cosh_ah(qhl_q12_t *input, qhl_q4_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic cosine for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_cosh_aw(qhlw_q28_t *input, qhlw_q15_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the cosine for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_cos_ah(qhl_q13_t *input, qhl_q15_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the cosine for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_cos_aw(qhlw_q29_t *input, qhlw_q29_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the sigmoid for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sigmoid_ah(qhl_q12_t *input, qhl_q15_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the sigmoid for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sigmoid_aw(qhlw_q28_t *input, qhlw_q31_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic sine for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sinh_ah(qhl_q12_t *input, qhl_q4_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic sine for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sinh_aw(qhlw_q28_t *input, qhlw_q15_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the sine for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_sin_ah(qhl_q13_t *input, qhl_q15_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the sine for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_sin_aw(qhlw_q29_t *input, qhlw_q30_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic tangent for the elements of 16-bit fixed-point array
 *              and stores the result in the 16-bit fixed-point output array.
 * @param[in]   input           Input array of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-4,4)
 */
int32_t qhmath_hvx_tanh_ah(qhl_q13_t *input, qhl_q15_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic tangent for the elements of 32-bit fixed-point array
 *              and stores the result in the 32-bit fixed-point output array.
 * @param[in]   input           Input array of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit fixed-point values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-4,4)
 */
int32_t qhmath_hvx_tanh_aw(qhlw_q29_t *input, qhlw_q30_t *output, uint32_t size);

/**
 * @brief       Polynomial approximation of tan(x) function.
 * @param[in]   input   Input array of 16-bit elements in Q14 format.
 * @param[out]  output  Output array of 16-bit elements in Q11 format.
 * @param[in]   size  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 * @note        Input is limited to floating-point values in range (-1.5,1.5).
 */
int32_t qhmath_hvx_tan_ah(qhl_q14_t *restrict input, qhl_q11_t *restrict output, uint32_t size);

/**
 * @brief       Polynomial approximation of tan(x) function.
 * @param[in]   input   Input array of 32-bit elements in Q30 format.
 * @param[out]  output  Output array of 32-bit elements in Q18 format.
 * @param[in]   size  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 * @note        Input is limited to floating-point values in range (-1.5,1.5).
 */
int32_t qhmath_hvx_tan_aw(qhlw_q30_t *restrict input, qhlw_q18_t *restrict output, uint32_t size);

/**
 * @}
 */

/** @defgroup qhmath_hvx_floating_point_functions QHMATH_HVX floating-point functions
 *  @brief QHMATH_HVX functions operating on vector(s) of floating-point values
 *  @{
 */

/**
 * @brief       HVX function that clips 16-bit float values from input array and store results to the same-size output array.
 *              If particular member is greather than high_level parameter, its value is set to the high_level.
 *              If member's value is lower than low_level parameter, value of that member is set to the low_level.
 * @param[in]   input         Input vector of 16-bit float values.
 * @param[out]  output        Output vector of 16-bit float values where results will be stored.
 * @param[in]   size          Number of elements in input/output vector.
 * @param[in]   low_level     Minimum 16-bit float clipping value.
 * @param[in]   high_level    Maximum 16-bit float clipping value.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_clipping_ahf(__fp16 *input, __fp16 *output, uint32_t size, __fp16 *low_level, __fp16 *high_level);

/**
 * @brief       HVX function that clips 32-bit float values from input array and store results to the same-size output array.
 *              If particular member is greather than high_level parameter, its value is set to the high_level.
 *              If member's value is lower than low_level parameter, value of that member is set to the low_level.
 * @param[in]   input         Input vector of 32-bit float values.
 * @param[out]  output        Output vector of 32-bit float values where results will be stored.
 * @param[in]   size          Number of elements in input/output vector.
 * @param[in]   low_level     Minimum 32-bit float clipping value.
 * @param[in]   high_level    Maximum 32-bit float clipping value.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_clipping_af(float *input, float *output, uint32_t size, float low_level, float high_level);

/**
 * @brief       HVX function that composes a 16-bit float output array from input array by modifying sign of each input element to sign of y.
 * @param[in]   input   Input vector of 16-bit float values.
 * @param[in]   y       16-bit floating-point value from which sign is taken.
 * @param[out]  output  Output vector of 16-bit float values where results will be stored.
 * @param[in]   size    Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_copysign_ahf(__fp16 *input, __fp16 *y, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that composes a 32-bit float output array from input array by modifying sign of each input element to sign of y.
 * @param[in]   input   Input vector of 32-bit float values.
 * @param[in]   y       32-bit float value from which sign is taken.
 * @param[out]  output  Output vector of 32-bit float values where results will be stored.
 * @param[in]   size    Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_copysign_af(float *input, float y, float *output, uint32_t size);

/**
 * @brief       HVX function that composes a 16-bit float output array from input array by modifying exponent of each input element to k.
 * @param[in]   input   Input vector of 16-bit float values.
 * @param[out]  output  Output vector of 16-bit float values where results will be stored.
 * @param[in]   size    Number of elements of input and output arrays.
 * @param[in]   k       Exponent (base 2) which applies to all output members.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_modexp_ahf(__fp16 *input, __fp16 *output, uint32_t size, int32_t k);

/**
 * @brief       HVX function that composes a 32-bit float output array from input array by modifying exponent of each input element to k.
 * @param[in]   input   Input vector of 32-bit float values.
 * @param[out]  output  Output vector of 32-bit float values where results will be stored.
 * @param[in]   size    Number of elements of input and output arrays.
 * @param[in]   k       Exponent (base 2) which applies to all output members.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_modexp_af(float *input, float *output, uint32_t size, int32_t k);

/**
 * @brief       HVX function that computes the largest integer value not greater than given argument for the elements of 16-bit float input array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_floor_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the largest integer value not greater than given argument for the elements of 32-bit float input array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_floor_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the smallest integer value not less than given argument for the elements of 16-bit float input array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_ceil_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the smallest integer value not less than given argument for the elements of 32-bit float input array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_ceil_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that divides each 16-bit float element in input_num array by
 *              corresponding 16-bit float element in input_den array.
 * @param[in]   input_num  Input array of 16-bit float numerators.
 * @param[in]   input_den  Input array of 16-bit float denominators.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 * @param[in]   size         Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_div_ahf(__fp16 *input_num, __fp16 *input_den, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that divides each 32-bit float element in input_num array by
 *              corresponding 32-bit float element in input_den array.
 * @param[in]   input_num  Input array of 32-bit float numerators.
 * @param[in]   input_den  Input array of 32-bit float denominators.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 * @param[in]   size         Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_div_af(float *input_num, float *input_den, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates reciprocal value of 16-bit float input array.
 * @param[in]   input   Input array of 16-bit float values.
 * @param[out]  output  Output vector of 16-bit float values where results will be stored.
 * @param[in]   size      Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_inv_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates reciprocal value of 32-bit float input array.
 * @param[in]   input   Input array of 32-bit float values.
 * @param[out]  output  Output vector of 32-bit float values where results will be stored.
 * @param[in]   size      Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_inv_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates reciprocal value of 32-bit qfloat input array.
 * @param[in]   input   Input array of 32-bit qfloat values.
 * @param[out]  output  Output vector of 32-bit qfloat values where results will be stored.
 * @param[in]   size      Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_inv_aqf32(qf32_t *input, qf32_t *output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent function and stores in
 *              32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_exp_af(float *restrict input, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent function 2^(x) and stores in
 *              32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_exp2_af(float *restrict input, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent function 10^(x) and stores in
 *              32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_exp10_af(float *restrict input, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent function 2^(x) and stores in
 *              16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_exp2_ahf(__fp16 *restrict input, __fp16 *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent function and stores in
 *              16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_exp_ahf(__fp16 *restrict input, __fp16 *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the exponent function 10^(x) and stores in
 *              16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_exp10_ahf(__fp16 *restrict input, __fp16 *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the logE function and stores in
 *              32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_log_af(float *restrict input, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log2 function and stores in
 *              32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_log2_af(float *restrict input, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log10 function and stores in
 *              32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_log10_af(float *restrict input, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the logE function and stores in
 *              16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_log_ahf(__fp16 *restrict input, __fp16 *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log2 function and stores in
 *              16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_log2_ahf(__fp16 *restrict input, __fp16 *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the log10 function and stores in
 *              16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_log10_ahf(__fp16 *restrict input, __fp16 *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the square root for elements of 32-bit float input array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_sqrt_af(float *input, float * output, uint32_t size);

/**
 * @brief       HVX function that computes the square root for elements of 16-bit float input array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_sqrt_ahf(__fp16 *input, __fp16 * output, uint32_t size);

/**
 * @brief       HVX function that computes the square root for elements of 32-bit qfloat input array
 *              and stores the result in the 32-bit qfloat output array.
 * @param[in]   input           Input array of 32-bit qfloat values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit qfloat values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_sqrt_aqf32(qf32_t *input, qf32_t * output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse square root for elements of 32-bit float input array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_rsqrt_af(float *input, float * output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse square root for elements of 16-bit float input array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_rsqrt_ahf(__fp16 *input, __fp16 * output, uint32_t size);

/**
 * @brief       HVX function that computes the hypotenuse of right-angled triangle.
 * @param[in]   input_a         32-bit float input array of one cathetus.
 * @param[in]   input_b         32-bit float input array of another cathetus.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_hypot_af(float *input_a, float *input_b, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hypotenuse of right-angled triangle.
 * @param[in]   input_a         16-bit float input array of one cathetus.
 * @param[in]   input_b         16-bit float input array of another cathetus.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_hypot_ahf(__fp16 *input_a, __fp16 *input_b, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse cosine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_acos_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse cosine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_acos_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse sine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_asin_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse sine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_asin_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse tangent for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-16,16)
 */
int32_t qhmath_hvx_atan_af_finite_range(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse tangent for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_atan_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse tangent for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-16,16)
 */
int32_t qhmath_hvx_atan_ahf_finite_range(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the inverse tangent for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_atan_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic cosine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_cosh_af_finite_range(float *input, float *output, uint32_t size);


/**
 * @brief       HVX function that computes the hyperbolic cosine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_cosh_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic cosine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_cosh_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the cosine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_cos_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the cosine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note        Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_cos_fast_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the cosine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_cos_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the cosine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note        Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_cos_fast_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the sigmoid for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sigmoid_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the sigmoid for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sigmoid_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic sine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sinh_af_finite_range(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic sine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_sinh_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic sine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note	Input is limited to floating-point values in range (-8,8)
 */
int32_t qhmath_hvx_sinh_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the sine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_sin_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the sine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_sin_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the sine for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note        Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_sin_fast_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the sine for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note        Input is limited to floating-point values in range (-PI,PI)
 */
int32_t qhmath_hvx_sin_fast_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic tangent for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note        Input is limited to floating-point values in range (-4,4)
 */
int32_t qhmath_hvx_tanh_af_finite_range(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic tangent for the elements of 32-bit floating-point array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input           Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 32-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_tanh_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic tangent for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 * @note        Input is limited to floating-point values in range (-4,4)
 */
int32_t qhmath_hvx_tanh_ahf_finite_range(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the hyperbolic tangent for the elements of 16-bit floating-point array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input           Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output array of 16-bit float values where results will be stored.
 * @param[in]   size            Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_tanh_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the value of base raised to the power exponent for
 *              each 32-bit float element in input_x array by corresponding 32-bit float element
 *              in input_y array.
 * @param[in]   input_x    Input array of 32-bit float base elements.
 * @param[in]   input_y    Input array of 32-bit float exponent elements.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 * @param[in]   size       Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_pow_af(float *input_x, float *input_y, float *output, uint32_t size);

/**
 * @brief       HVX function that computes the value of base raised to the power exponent for
 *              each 16-bit float element in input_x array by corresponding 16-bit float element
 *              in input_y array.
 * @param[in]   input_x    Input array of 16-bit float base elements.
 * @param[in]   input_y    Input array of 16-bit float exponent elements.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 * @param[in]   size       Number of elements of input and output arrays.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_pow_ahf(__fp16 *input_x, __fp16 *input_y, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that computes the tan(x) function for elements of 16-bit float input array
 *              and stores the result in the 16-bit float output array.
 * @param[in]   input   Input array of 16-bit float values. No alignment constraints.
 * @param[out]  output  Output array of 16-bit float values where results will be stored.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_tan_ahf(__fp16 *input, __fp16 * output, uint32_t size);

/**
 * @brief       HVX function that computes the tan(x) function for elements of 32-bit float input array
 *              and stores the result in the 32-bit float output array.
 * @param[in]   input   Input array of 32-bit float values. No alignment constraints.
 * @param[out]  output  Output array of 32-bit float values where results will be stored.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhmath_hvx_tan_af(float *input, float * output, uint32_t size);


/**
 * @brief       Convert input data array from Qualcomm 32-bit float (qf32) format to int8_t.
 * @param[in]   x  128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy 128 byte-aligned Output array of elements in int8_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_ab_convert_aqf32 (qf32_t * x, int8_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from Qualcomm 32-bit float (qf32) format to uint8_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in uint8_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aub_convert_aqf32 (qf32_t * x, uint8_t * qy, uint32_t n);

 /**
 * @brief       Convert input data array from Qualcomm 32-bit float (qf32) format to int16_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in int16_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_ah_convert_aqf32 (qf32_t * x, int16_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from Qualcomm 32-bit float (qf32) format to uint16_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in uint16_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_auh_convert_aqf32 (qf32_t * x, uint16_t * qy, uint32_t n);

 /**
 * @brief       Convert input data array from Qualcomm 32-bit float (qf32) format to uint32_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in uint32_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_auw_convert_aqf32 (qf32_t * x, uint32_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from Qualcomm 32-bit float (qf32) format to int32_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in int32_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aw_convert_aqf32 (qf32_t * x, int32_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from int8_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in int8_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_ab (int8_t * x, qf32_t * qy, uint32_t npoints);
 /**
 * @brief       Convert input data array from uint8_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in uint8_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_aub (uint8_t * x, qf32_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from int16_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in int16_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_ah (int16_t * x, qf32_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from uint16_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in uint816t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_auh (uint16_t * x, qf32_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from uint32_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in uint32_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_auw (uint32_t * x, qf32_t * qy, uint32_t npoints);

 /**
 * @brief       Convert input data array from int32_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in int32_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_aw (int32_t * x, qf32_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from int16_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x   128 byte-aligned Input array of elements in int16_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_ah (int16_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to int16_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in int16_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_ah_convert_aqf16 (qf16_t * x, int16_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from uint16_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x  128 byte-aligned Input array of elements in uint16_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_auh (uint16_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to uint16_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in uint16_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_auh_convert_aqf16 (qf16_t * x, uint16_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from int32_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x   128 byte-aligned Input array of elements in int32_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_aw (int32_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to int32_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in int32_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aw_convert_aqf16 (qf16_t * x, int32_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from uint32_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x   128 byte-aligned Input array of elements in uint32_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_auw (uint32_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to uint32_t.
 * @param[in]   x  128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy 128 byte-aligned Output array of elements in uint32_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_auw_convert_aqf16 (qf16_t * x, uint32_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from int8_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x   128 byte-aligned Input array of elements in int8_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_ab (int8_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to int8_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in int8_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_ab_convert_aqf16 (qf16_t * x, int8_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from uint8_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x   128 byte-aligned Input array of elements in uint8_t format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_aub (uint8_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to uint8_t.
 * @param[in]   x   128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in uint8_t format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aub_convert_aqf16 (qf16_t * x, uint8_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from qf32_t format to Qualcomm 16-bit float (qf16).
 * @param[in]   x  128-byte aligned Input array of elements in qf32_t format.
 * @param[out]  qy  128-byte aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_aqf32( qf32_t * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from qf16_t format to Qualcomm 32-bit float (qf32).
 * @param[in]   x   128-byte aligned Input array of elements in qf16_t format.
 * @param[out]  qy  128-byte aligned Output array of elements in qf32 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf32_convert_aqf16( qf16_t * x, qf32_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from Qualcomm 16-bit float (qf16) to IEEE half float format
 * @param[in]   x   128 byte-aligned Input array of elements in qf16 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in IEEE half float format.
 * @param[in]   npoints Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_ahf_convert_aqf16 (qf16_t * x, __fp16 * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from IEEE half float format to Qualcomm 16-bit float (qf16).
 * @param[in]   x   128 byte-aligned Input array of elements in IEEE half float  format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf16 format.
 * @param[in]   npoints  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t qhmath_hvx_aqf16_convert_ahf (__fp16 * x, qf16_t * qy, uint32_t npoints);

/**
 * @brief       Convert input data array from IEEE float to Qualcomm 32-bit float format (qf32).
 * @param[in]   x   128 byte-aligned Input array of elements in float format.
 * @param[out]  qy  128 byte-aligned Output array of elements in qf32 format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t  qhmath_hvx_aqf32_convert_asf (float * x, qf32_t * qy, uint32_t n);

/**
 * @brief       Convert input data array from Qualcomm 32-bit float format (qf32) to IEEE float.
 * @param[in]   x   128 byte-aligned Input array of elements in qf32 format.
 * @param[out]  qy  128 byte-aligned Output array of elements in float format.
 * @param[in]   n  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t  qhmath_hvx_asf_convert_aqf32 (qf32_t * x, float * qy, uint32_t n);

/**
 * @brief       Convert input data array from IEEE float format to IEEE half float.
 * @param[in]   input   128 byte-aligned Input array of elements in float format.
 * @param[out]  output  128 byte-aligned Output array of elements in half float format.
 * @param[in]   length  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t  qhmath_hvx_ahf_convert_asf (float * x, __fp16 * y, uint32_t n);

/**
 * @brief       Convert input data array from IEEE float format to IEEE half float.
 * @param[in]   input   128 byte-aligned Input array of elements in float format.
 * @param[out]  output  128 byte-aligned Output array of elements in half float format.
 * @param[in]   length  Number of elements in input/output arrays.
 * @return      Returns 0 on successful execution. Otherwise -1.
 */
int32_t  qhmath_hvx_ahf_convert_soft_asf (float * x, __fp16 * y, uint32_t n);


/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* _QHMATH_HVX_H */
