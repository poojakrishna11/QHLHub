/**=============================================================================
@file
    qhcomplex_hvx.h

@brief
    Header file of QHCOMPLEX_HVX library.

Copyright (c) 2026 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#ifndef _QHCOMPLEX_HVX_H
#define _QHCOMPLEX_HVX_H

#include <stdint.h>

#ifdef __cplusplus
#define restrict __restrict__
extern "C" {
#endif

#define complex _Complex /**< complex type */
#define _Complex_I (0.0f+1.0fi) /**< the complex unit i */
#define I _Complex_I /**< the complex or imaginary unit i */

/** @defgroup qhcomplex_hvx_library QHCOMPLEX_HVX library
 *  @brief QHCOMPLEX_HVX library
 *  @{
 */

/** @defgroup qhcomplex_hvx_exponential_functions QHCOMPLEX_HVX exponential functions
 *  @brief QHCOMPLEX_HVX functions computing exponentials of vector(s) of complex values
 *  @{
 */

/**
 * @brief       HVX function that computes the complex base-e exponential over the
 *              elements of an input array of float complex values. Input array must
 *              be aligned to the HVX vector size (128 bytes).
 * @param[in]   input   Input array of float complex values. Must be 128-byte aligned.
 * @param[out]  output  Output array of float complex values where results will be stored.
 *                       Must be 128-byte aligned.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhcomplex_hvx_cexp_acf(float complex *restrict input, float complex *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the complex natural (base-e)
 *              logarithm over the elements of an input array of float
 *              complex values. Input array must be aligned to the HVX
 *              vector size (128 bytes).
 * @param[in]   input   Input array of float complex values. Must be 128-byte aligned.
 * @param[out]  output  Output array of float complex values where results will be stored.
 *                       Must be 128-byte aligned.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhcomplex_hvx_clog_acf(float complex *restrict input, float complex *restrict output, uint32_t size);

/**
 * @}
 */

/** @defgroup qhcomplex_hvx_power_functions QHCOMPLEX_HVX power functions
 *  @brief QHCOMPLEX_HVX functions computing powers/roots of vector(s) of complex values
 *  @{
 */

/**
 * @brief       HVX function that computes the complex square root over the
 *              elements of an input array of float complex values. Input
 *              array must be aligned to the HVX vector size (128 bytes).
 * @param[in]   input   Input array of float complex values. Must be 128-byte aligned.
 * @param[out]  output  Output array of float complex values where results will be stored.
 *                       Must be 128-byte aligned.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhcomplex_hvx_csqrt_acf(float complex *restrict input, float complex *restrict output, uint32_t size);

/**
 * @}
 */

/** @defgroup qhcomplex_hvx_trigonometric_functions QHCOMPLEX_HVX trigonometric functions
 *  @brief QHCOMPLEX_HVX functions computing trigonometric operations on vector(s) of complex values
 *  @{
 */

/**
 * @brief       HVX function that computes the complex sine over the
 *              elements of an input array of float complex values. Accurate
 *              only for small input magnitudes (|real| < 1, |imag| < 0.5).
 *              Input array must be aligned to the HVX vector size (128 bytes).
 * @param[in]   input   Input array of float complex values. Must be 128-byte aligned.
 * @param[out]  output  Output array of float complex values where results will be stored.
 *                       Must be 128-byte aligned.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhcomplex_hvx_csin_acf(float complex *restrict input, float complex *restrict output, uint32_t size);

/**
 * @brief       HVX function that computes the complex tangent over the
 *              elements of an input array of float complex values. Input
 *              array must be aligned to the HVX vector size (128 bytes).
 * @param[in]   input   Input array of float complex values. Must be 128-byte aligned.
 * @param[out]  output  Output array of float complex values where results will be stored.
 *                       Must be 128-byte aligned.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhcomplex_hvx_ctan_acf(float complex *restrict input, float complex *restrict output, uint32_t size);

/**
 * @}
 */

/** @defgroup qhcomplex_hvx_conjugate_functions QHCOMPLEX_HVX conjugate functions
 *  @brief QHCOMPLEX_HVX functions computing the conjugate of vector(s) of complex values
 *  @{
 */

/**
 * @brief       HVX function that computes the complex conjugate over the
 *              elements of an input array of float complex values. Input
 *              array must be aligned to the HVX vector size (128 bytes).
 * @param[in]   input   Input array of float complex values. Must be 128-byte aligned.
 * @param[out]  output  Output array of float complex values where results will be stored.
 *                       Must be 128-byte aligned.
 * @param[in]   size    Number of elements in input/output array.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhcomplex_hvx_conj_acf(float complex *restrict input, float complex *restrict output, uint32_t size);

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* _QHCOMPLEX_HVX_H */
