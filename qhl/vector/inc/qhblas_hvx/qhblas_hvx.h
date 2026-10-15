/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#ifndef _QHBLAS_HVX_H
#define _QHBLAS_HVX_H

#include <stdint.h>
#include <stddef.h>
#include <complex.h>

typedef uint32_t qf32_t;
typedef uint16_t qf16_t;

#ifdef __cplusplus
#define restrict __restrict__
extern "C" {
#endif

#include <stdint.h>

/** @defgroup qhblas_hvx_library QHBLAS_HVX library
 *  @brief QHBLAS_HVX library
 *  @{
 */

/** @defgroup qhblas_hvx_fixed_point_functions QHBLAS_HVX fixed-point functions
 *  @brief QHBLAS_HVX functions operating on vector(s) of fixed-point values
 *  @{
 */

 /**
  * @brief       HVX function that calculates element-wise sum of two 8-bit input vectors
  *              and stores the 8-bit result in the output vector.
  * @param[in]   input_1    Input vector of 8-bit fixed-point values. No alignment constraints.
  * @param[in]   input_2    Input vector of 8-bit fixed-point values. No alignment constraints.
  * @param[out]  output     Output vector of 8-bit fixed-point values where results will be stored.
  *                         No alignment constraints.
  * @param[in]   size       Number of elements in input/output vector.
  * @return      Function status: returns 0 on successful execution, otherwise -1.
  */

 int32_t qhblas_hvx_vector_add_ab(int8_t *input_1, int8_t *input_2, int8_t *output, uint32_t size);

 /**
  * @brief       HVX function that calculates element-wise difference of two 8-bit input vectors
  *              and stores the 8-bit result in the output vector.
  * @param[in]   input_1    Input vector of 8-bit fixed-point values. No alignment constraints.
  * @param[in]   input_2    Input vector of 8-bit fixed-point values. No alignment constraints.
  * @param[out]  output     Output vector of 8-bit fixed-point values where results will be stored.
  *                         No alignment constraints.
  * @param[in]   size       Number of elements in input/output vector.
  * @return      Function status: returns 0 on successful execution, otherwise -1.
  */

 int32_t qhblas_hvx_vector_sub_ab(int8_t *input_1, int8_t *input_2, int8_t *output, uint32_t size);
 
 /**
  * @brief       HVX function that calculates element-wise sum of two 8-bit input vectors
  *              and stores the 16-bit result in the output vector.
  * @param[in]   input_1    Input vector of 8-bit fixed-point values. No alignment constraints.
  * @param[in]   input_2    Input vector of 8-bit fixed-point values. No alignment constraints.
  * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
  *                         No alignment constraints.
  * @param[in]   size       Number of elements in input/output vector.
  * @return      Function status: returns 0 on successful execution, otherwise -1.
  */

 int32_t qhblas_hvx_ah_vector_add_ab(int8_t *input_1, int8_t *input_2, int16_t *output, uint32_t size);

 /**
  * @brief       HVX function that calculates element-wise sum of two 16-bit input vectors
  *              and stores the result in the output vector.
  * @param[in]   input_1    Input vector of 16-bit fixed-point values. No alignment constraints.
  * @param[in]   input_2    Input vector of 16-bit fixed-point values. No alignment constraints.
  * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
  *                         No alignment constraints.
  * @param[in]   size       Number of elements in input/output vector.
  * @return      Function status: returns 0 on successful execution, otherwise -1.
  */

 int32_t qhblas_hvx_vector_add_ah(int16_t *input_1, int16_t *input_2, int16_t *output, uint32_t size);

 /**
  * @brief       HVX function that calculates element-wise difference of two 16-bit input vectors
  *              and stores the result in the output vector.
  * @param[in]   input_1    Input vector of 16-bit fixed-point values. No alignment constraints.
  * @param[in]   input_2    Input vector of 16-bit fixed-point values. No alignment constraints.
  * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
  *                         No alignment constraints.
  * @param[in]   size       Number of elements in input/output vector.
  * @return      Function status: returns 0 on successful execution, otherwise -1.
  */

 int32_t qhblas_hvx_vector_sub_ah(int16_t *input_1, int16_t *input_2, int16_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise sum of two 16-bit input vectors
 *              and stores the 32-bit result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_aw_vector_add_ah(int16_t *input_1, int16_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise sum of two 32-bit input vectors
 *              and stores the 32-bit result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_add_aw(int32_t *input_1, int32_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise difference of two 32-bit input vectors
 *              and stores the 32-bit result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_sub_aw(int32_t *input_1, int32_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates dot product of two input 16-bit vectors.
 * @param[in]   input_1    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output     32-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_w_vector_dot_ah(int16_t *input_1, int16_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates dot product of two input 8-bit vectors.
 * @param[in]   input_1    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output     16-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_h_vector_dot_ab(int8_t *input_1, int8_t *input_2, int16_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates dot product of two input 32-bit vectors.
 * @param[in]   input_1    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output     32-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_w_vector_dot_aw(int32_t *input_1, int32_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates maximum element of 8-bit input vector.
 * @param[in]   input      Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  maximum    Maximum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_b_vector_self_max_ab(int8_t *input, int8_t *maximum, uint32_t size);

/**
 * @brief       HVX function that calculates maximum element of 16-bit input vector.
 * @param[in]   input      Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  maximum    Maximum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_h_vector_self_max_ah(int16_t *input, int16_t *maximum, uint32_t size);

/**
 * @brief       HVX function that calculates maximum element of 32-bit input vector.
 * @param[in]   input      Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  maximum    Maximum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_w_vector_self_max_aw(int32_t *input, int32_t *maximum, uint32_t size);

/**
 * @brief       HVX function that calculates minimum element of 8-bit input vector.
 * @param[in]   input      Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  minimum    Minimum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_b_vector_self_min_ab(int8_t *input, int8_t *minimum, uint32_t size);

/**
 * @brief       HVX function that calculates minimum element of 16-bit input vector.
 * @param[in]   input      Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  minimum    Minimum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_h_vector_self_min_ah(int16_t *input, int16_t *minimum, uint32_t size);

/**
 * @brief       HVX function that calculates minimum element of 32-bit input vector.
 * @param[in]   input      Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  minimum    Minimum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_w_vector_self_min_aw(int32_t *input, int32_t *minimum, uint32_t size);

/**
 * @brief       HVX function that calculates maximum of two 8-bit input vectors
 *              and stores the 8-bit result in the output vector.
 * @param[in]   input_1    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 8-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_max_ab(int8_t *input_1, int8_t *input_2, int8_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates maximum of two 16-bit input vectors
 *              and stores the 16-bit result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_max_ah(int16_t *input_1, int16_t *input_2, int16_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates maximum of two 32-bit input vectors
 *              and stores the 32-bit result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_max_aw(int32_t *input_1, int32_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates minimum of two 8-bit input vectors
 *              and stores the 8-bit result in the output vector.
 * @param[in]   input_1    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 8-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_min_ab(int8_t *input_1, int8_t *input_2, int8_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates minimum of two 16-bit input vectors
 *              and stores the 16-bit result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_min_ah(int16_t *input_1, int16_t *input_2, int16_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates minimum of two 32-bit input vectors
 *              and stores the 32-bit result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_min_aw(int32_t *input_1, int32_t *input_2, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that scales 16-bit input vector with scaling factor
 *              and stores the result in the 32-bit output vector.
 * @param[in]   input           Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   scale_factor    Scaling factor (16-bit fixed-point value).
 * @param[out]  output          Output vector of 32-bit fixed-point values where results will be stored.
 *                              No alignment constraints.
 * @param[in]   size            Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_aw_vector_scaling_ah(int16_t *input, int16_t scale_factor, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that scales 8-bit input vector with scaling factor
 *              and stores the result in the 16-bit output vector.
 * @param[in]   input           Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   scale_factor    Scaling factor (8-bit fixed-point value).
 * @param[out]  output          Output vector of 16-bit fixed-point values where results will be stored.
 *                              No alignment constraints.
 * @param[in]   size            Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_ah_vector_scaling_ab(int8_t *input, int8_t scale_factor, int16_t *output, uint32_t size);

/**
 * @brief       HVX function that scales 32-bit input vector with scaling factor
 *              and stores the result in the 32-bit output vector.
 * @param[in]   input           Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   scale_factor    Scaling factor (32-bit fixed-point value).
 * @param[out]  output          Output vector of 32-bit fixed-point values where results will be stored.
 *                              No alignment constraints.
 * @param[in]   size            Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_vector_scaling_aw(int32_t *input, int32_t scale_factor, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates norm of 8-bit input vector.
 * @param[in]   input      Input vector of 8-bit float values. No alignment constraints.
 * @param[out]  output     32-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_w_vector_norm_ab(int8_t *input, int32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates norm of 32-bit input vector.
 * @param[in]   input      Input vector of 32-bit  values. No alignment constraints.
 * @param[out]  output     64-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_i_vector_norm_aw(int32_t *input, int64_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates norm of 16-bit input vector.
 * @param[in]   input      Input vector of 16-bit  values. No alignment constraints.
 * @param[out]  output     64-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_i_vector_norm_ah(int16_t *input, int64_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates product of 8-bit input matrix and 8-bit input vector
 *              and stores the result in the 8-bit output vector.
 * @param[in]   input_matrix    Input matrix of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output vector of 8-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_vector_mpy_ab(int8_t *input_matrix, int8_t *input_vector, int8_t *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of 8-bit input matrix and 8-bit input vector
 *              and stores the result in the 16-bit output vector.
 * @param[in]   input_matrix    Input matrix of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output vector of 16-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_ah_matrix_vector_mpy_ab(int8_t *input_matrix, int8_t *input_vector, int16_t *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of 16-bit input matrix and 16-bit input vector
 *              and stores the result in the 16-bit output vector.
 * @param[in]   input_matrix    Input matrix of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output vector of 16-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_vector_mpy_ah(int16_t *input_matrix, int16_t *input_vector, int16_t *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of 16-bit input matrix and 16-bit input vector
 *              and stores the result in the 32-bit output vector.
 * @param[in]   input_matrix    Input matrix of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output vector of 32-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_aw_matrix_vector_mpy_ah(int16_t *input_matrix, int16_t *input_vector, int32_t *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of 32-bit input matrix and 32-bit input vector
 *              and stores the result in the 32-bit output vector.
 * @param[in]   input_matrix    Input matrix of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output vector of 32-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_vector_mpy_aw(int32_t *input_matrix, int32_t *input_vector, int32_t *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 8-bit input matrices (GEMM) and stores
 *              the result in the 8-bit output matrix.
 * @param[in]   input_matrix1   Input matrix of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output matrix of 8-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_matrix_mpy_ab(int8_t *input_matrix1, int8_t *input_matrix2, int8_t *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 8-bit input matrices (GEMM) and stores
 *              the result in the 16-bit output matrix.
 * @param[in]   input_matrix1   Input matrix of 8-bit fixed-point values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 8-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output matrix of 16-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_ah_matrix_matrix_mpy_ab(int8_t *input_matrix1, int8_t *input_matrix2, int16_t *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 16-bit input matrices (GEMM) and stores
 *              the result in the 16-bit output matrix.
 * @param[in]   input_matrix1   Input matrix of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output matrix of 16-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_matrix_mpy_ah(int16_t *input_matrix1, int16_t *input_matrix2, int16_t *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 16-bit input matrices (GEMM) and stores
 *              the result in the 32-bit output matrix.
 * @param[in]   input_matrix1   Input matrix of 16-bit fixed-point values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 16-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output matrix of 32-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_aw_matrix_matrix_mpy_ah(int16_t *input_matrix1, int16_t *input_matrix2, int32_t *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 32-bit input matrices (GEMM) and stores
 *              the result in the 32-bit output matrix.
 * @param[in]   input_matrix1   Input matrix of 32-bit fixed-point values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 32-bit fixed-point values. No alignment constraints.
 * @param[out]  output          Output matrix of 32-bit fixed-point values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_matrix_mpy_aw(int32_t *input_matrix1, int32_t *input_matrix2, int32_t *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates vector integrate of 32-bit input vector
 *              and stores the result in the 32-bit output vector.
 * @param[in]   input      Input vector of 32-bit fixed-point values.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_integrate_aw(int32_t *input, int32_t *output, uint32_t size);

/**
 * @brief      HVX function that calculates vector integrate of 16-bit input vector
 *             and stores the result in the 32-bit output vector.
 * @param[in]   input      Input vector of 16-bit fixed-point values.
 * @param[out]  output     Output vector of 32-bit fixed-point values where results will be stored.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_aw_vector_integrate_ah(int16_t *input, int32_t *output, uint32_t size);

/**
 * @brief      HVX function that calculates vector integrate of 8-bit input vector
 *             and stores the result in the 16-bit output vector.
 * @param[in]   input      Input vector of 8-bit fixed-point values.
 * @param[out]  output     Output vector of 16-bit fixed-point values where results will be stored.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_ah_vector_integrate_ab(int8_t *input, int16_t *output, uint32_t size);

/**
 * @brief      HVX function that calculates matrix integrate of input 8-bit input matrix
 *                                       and stores the result in the 16-bit output matrix.
 * @param[in]   input      Input matrix of 8-bit values.
 * @param[out]  output     Output matrix of 16-bit values where results will be stored.
 * @param[in]   m       Number of columns in input/output matrix.
 * @param[in]   n       Number of rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_ah_matrix_integrate_ab(int8_t* input, int16_t* output, uint32_t m, uint32_t n);

/**
 * @brief      HVX function that calculates matrix integrate of input 16-bit input matrix
 *                                       and stores the result in the 32-bit output matrix.
 * @param[in]   input      Input matrix of 16-bit values.
 * @param[out]  output     Output matrix of 32-bit values where results will be stored.
 * @param[in]   m       Number of columns in input/output matrix.
 * @param[in]   n       Number of rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_aw_matrix_integrate_ah(int16_t* input, int32_t* output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates matrix integrate of 32-bit input matrix
 *              and stores the result in the output matrix. All matrixes are m x n.
 * @param[in]   input      Input matrix of 32-bit fixed-point values.
 * @param[out]  output     Output matrix of 32-bit fixed-point values where results will be stored.
 * @param[in]   m       Number of columns in input/output matrix.
 * @param[in]   n       Number of rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_integrate_aw(int32_t* input, int32_t* output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates cholesky decomposition of 16-bit input matrix
 *              and stores the result in the 16-bit output matrix.
 * @param[in]   input_matrix    Input matrix of 16-bit values.
 * @param[out]  output          Output matrix of 16-bit values where results will be stored.
 * @param[in]   m               Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_cholesky_decomposition_ah(int16_t *restrict input_matrix, int16_t *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates cholesky decomposition of 32-bit input matrix
 *              and stores the result in the 32-bit output matrix.
 * @param[in]   input_matrix    Input matrix of 32-bit values.
 * @param[out]  output          Output matrix of 32-bit values where results will be stored.
 * @param[in]   m               Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_cholesky_decomposition_aw(int32_t *restrict input_matrix, int32_t *restrict output, uint32_t m);

/**
 * @}
 */

/** @defgroup qhblas_hvx_floating_point_functions QHBLAS_HVX floating-point functions
 *  @brief QHBLAS_HVX functions operating on vector(s) of floating-point values
 *  @{
 */

/**
 * @brief       HVX function that calculates element-wise sum of two 16-bit float input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_add_ahf(__fp16 *input_1, __fp16 *input_2, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise difference of two 16-bit float input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_sub_ahf(__fp16 *input_1, __fp16 *input_2, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise sum of two 32-bit float input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_add_af(float *input_1, float *input_2, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise difference of two 32-bit float input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_sub_af(float *input_1, float *input_2, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise sum of two 32-bit qfloat input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit qfloat values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_sub_aqf32(qf32_t *input_1, qf32_t *input_2, qf32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise difference of two 32-bit qfloat input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit qfloat values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_add_aqf32(qf32_t *input_1, qf32_t *input_2, qf32_t *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise product of two 16-bit float input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_hadamard_ahf(__fp16 *input_1, __fp16 *input_2, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise product of two 32-bit float input vectors
 *              and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_hadamard_af(float *input_1, float *input_2, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates element-wise division of two 32-bit float input vectors
 *              (output[i] = input_1[i] / input_2[i]) and stores the result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit float dividends. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float divisors (must be non-zero). No alignment constraints.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_div_af(float *restrict input_1, float *restrict input_2, float *restrict output, uint32_t size);

/**
 * @brief       HVX function that calculates dot product of two input 16-bit float vectors.
 * @param[in]   input_1    Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     16-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_hf_vector_dot_ahf(__fp16 *input_1, __fp16 *input_2, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates dot product of two input 32-bit float vectors.
 * @param[in]   input_1    Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     32-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_f_vector_dot_af(float *input_1, float *input_2, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates dot product of two input 32-bit qfloat vectors.
 * @param[in]   input_1    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[out]  output     32-bit qfloat output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_qf32_vector_dot_aqf32(qf32_t *input_1, qf32_t *input_2, qf32_t *output, uint32_t size);


/**
 * @brief       HVX function that calculates maximum element of 16-bit float input vector.
 * @param[in]   input      Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  maximum    Maximum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_hf_vector_self_max_ahf(__fp16 *input, __fp16 *maximum, uint32_t size);

/**
 * @brief       HVX function that calculates maximum element of 32-bit float input vector.
 * @param[in]   input      Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  maximum    Maximum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_f_vector_self_max_af(float *input, float *maximum, uint32_t size);

/**
 * @brief       HVX function that calculates minimum element of 16-bit float input vector.
 * @param[in]   input      Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  minimum    Minimum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_hf_vector_self_min_ahf(__fp16 *input, __fp16 *minimum, uint32_t size);

/**
 * @brief       HVX function that calculates minimum element of 32-bit float input vector.
 * @param[in]   input      Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  minimum    Minimum value of input vector.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_f_vector_self_min_af(float *input, float *minimum, uint32_t size);

/**
 * @brief       HVX function that calculates maximum of two 16-bit float input vectors
 *              and stores the 16-bit float result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_max_ahf(__fp16 *input_1, __fp16 *input_2, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates maximum of two 32-bit float input vectors
 *              and stores the 32-bit float result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_max_af(float *input_1, float *input_2, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates minimum of two 16-bit float input vectors
 *              and stores the 16-bit float result in the output vector.
 * @param[in]   input_1    Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 16-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_min_ahf(__fp16 *input_1, __fp16 *input_2, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates minimum of two 32-bit float input vectors
 *              and stores the 32-bit float result in the output vector.
 * @param[in]   input_1    Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   input_2    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 *                         No alignment constraints.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_min_af(float *input_1, float *input_2, float *output, uint32_t size);

/**
 * @brief       HVX function that scales 16-bit float input vector with scaling factor
 *              and stores the result in the 16-bit float output vector.
 * @param[in]   input           Input vector of 16-bit float values. No alignment constraints.
 * @param[in]   scale_factor    Scaling factor (16-bit float value).
 * @param[out]  output          Output vector of 16-bit float values where results will be stored.
 *                              No alignment constraints.
 * @param[in]   size            Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_vector_scaling_ahf(__fp16 *input, __fp16 *scale_factor, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that scales 32-bit float input vector with scaling factor
 *              and stores the result in the 32-bit float output vector.
 * @param[in]   input           Input vector of 32-bit float values. No alignment constraints.
 * @param[in]   scale_factor    Scaling factor (32-bit float value).
 * @param[out]  output          Output vector of 32-bit float values where results will be stored.
 *                              No alignment constraints.
 * @param[in]   size            Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_vector_scaling_af(float *input, float scale_factor, float *output, uint32_t size);

/**
 * @brief       HVX function that scales 32-bit qfloat input vector with scaling factor
 *              and stores the result in the 32-bit qfloat output vector.
 * @param[in]   input           Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[in]   scale_factor    Scaling factor (32-bit qfloat value).
 * @param[out]  output          Output vector of 32-bit qfloat values where results will be stored.
 *                              No alignment constraints.
 * @param[in]   size            Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_vector_scaling_aqf32(qf32_t *input, qf32_t scale_factor, qf32_t *output, uint32_t size);


/**
 * @brief       HVX function that calculates norm of 32-bit float input vector.
 * @param[in]   input      Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output     32-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_f_vector_norm_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates norm of 16-bit float input vector.
 * @param[in]   input      Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output     16-bit output where result will be stored.
 * @param[in]   size       Number of elements in input vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_hf_vector_norm_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates product of 16-bit float input matrix and 16-bit float input vector
 *              and stores the result in the 16-bit float output vector.
 * @param[in]   input_matrix    Input matrix of 16-bit float values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output vector of 16-bit float values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_vector_mpy_ahf(__fp16 *input_matrix, __fp16 *input_vector, __fp16 *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of 32-bit float input matrix and 32-bit float input vector
 *              and stores the result in the 32-bit float output vector.
 * @param[in]   input_matrix    Input matrix of 32-bit float values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output vector of 32-bit float values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_vector_mpy_af(float *input_matrix, float *input_vector, float *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of 32-bit qfloat input matrix and 32-bit qfloat input vector
 *              and stores the result in the 32-bit qfloat output vector.
 * @param[in]   input_matrix    Input matrix of 32-bit qfloat values. No alignment constraints.
 * @param[in]   input_vector    Input vector of 32-bit qfloat values. No alignment constraints.
 * @param[out]  output          Output vector of 32-bit qfloat values where results will be stored.
 * @param[in]   m               Number of columns in input matrix and number of input vector elements.
 * @param[in]   n               Number of rows in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_vector_mpy_aqf32(qf32_t *input_matrix, qf32_t *input_vector, qf32_t *output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 16-bit float input matrices (GEMM) and stores
 *              the result in the 16-bit float output matrix.
 * @param[in]   input_matrix1   Input matrix of 16-bit float values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 16-bit float values. No alignment constraints.
 * @param[out]  output          Output matrix of 16-bit float values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_matrix_mpy_ahf(__fp16 *input_matrix1, __fp16 *input_matrix2, __fp16 *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 32-bit float input matrices (GEMM) and stores
 *              the result in the 32-bit float output matrix.
 * @param[in]   input_matrix1   Input matrix of 32-bit float values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 32-bit float values. No alignment constraints.
 * @param[out]  output          Output matrix of 32-bit float values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_matrix_mpy_af(float *input_matrix1, float *input_matrix2, float *output, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates product of two 32-bit qfloat input matrices (GEMM) and stores
 *              the result in the 32-bit qfloat output matrix.
 * @param[in]   input_matrix1   Input matrix of 32-bit qfloat values. No alignment constraints.
 * @param[in]   input_matrix2   Input matrix of 32-bit qfloat values. No alignment constraints.
 * @param[out]  output          Output matrix of 32-bit qfloat values where results will be stored.
 * @param[in]   m               Number of rows in input_matrix1.
 * @param[in]   k               Number of columns in input_matrix1 and number of rows in input_matrix2.
 * @param[in]   n               Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_matrix_mpy_aqf32(qf32_t *input_matrix1, qf32_t *input_matrix2, qf32_t *output, uint32_t m, uint32_t k, uint32_t n);


/**
 * @brief       HVX function that calculates vector integrate of 16-bit float input vector
 *              and stores the result in the 16-bit float output vector.
 * @param[in]   input      Input vector of 16-bit IEEE float values.
 * @param[out]  output     Output vector of 16-bit IEEE float values where results will be stored.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_integrate_ahf(__fp16 *input, __fp16 *output, uint32_t size);

/**
 * @brief       HVX function that calculates vector integrate of 32-bit float input vector
 *              and stores the result in the 32-bit float output vector.
 * @param[in]   input      Input vector of 32-bit float values.
 * @param[out]  output     Output vector of 32-bit float values where results will be stored.
 * @param[in]   size       Number of elements in input/output vector.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */

int32_t qhblas_hvx_vector_integrate_af(float *input, float *output, uint32_t size);

/**
 * @brief       HVX function that calculates matrix integrate of input 16-bit float input matrix
 *                                       and stores the result in the 16-bit float output matrix.
 * @param[in]   input      Input matrix of 16-bit float values.
 * @param[out]  output     Output matrix of 16-bit float values where results will be stored.
 * @param[in]   m       Number of columns in input/output matrix.
 * @param[in]   n       Number of rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_integrate_ahf(__fp16* input, __fp16* output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates matrix integrate of input 32-bit float input matrix
 *                                       and stores the result in the 32-bit float output matrix.
 * @param[in]   input      Input matrix of 32-bit float values.
 * @param[out]  output     Output matrix of 32-bit float values where results will be stored.
 * @param[in]   m       Number of columns in input/output matrix.
 * @param[in]   n       Number of rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_integrate_af(float* input, float* output, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates cholesky decomposition of 16-bit float input matrix
 *              and stores the result in the 16-bit float output matrix.
 * @param[in]   input_matrix    Input matrix of 16-bit float values.
 * @param[out]  output          Output matrix of 16-bit float values where results will be stored.
 * @param[in]   m               Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_cholesky_decomposition_ahf(__fp16 *restrict input_matrix, __fp16 *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates cholesky decomposition of 32-bit float input matrix
 *              and stores the result in the 32-bit float output matrix.
 * @param[in]   input_matrix    Input matrix of 32-bit float values.
 * @param[out]  output          Output matrix of 32-bit float values where results will be stored.
 * @param[in]   m               Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_cholesky_decomposition_af(float *restrict input_matrix, float *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates cholesky decomposition of 32-bit qfloat input matrix
 *              and stores the result in the 32-bit qfloat output matrix.
 * @param[in]   input_matrix    Input matrix of 32-bit qfloat values.
 * @param[out]  output          Output matrix of 32-bit qfloat values where results will be stored.
 * @param[in]   m               Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_cholesky_decomposition_aqf32(qf32_t *restrict input_matrix, qf32_t *restrict output, uint32_t m);
/*
 * @brief       HVX function that calculates transpose of 32-bit qfloat input matrix
 *              and stores the result in the 32-bit qfloat output matrix.
 * @param[in]   input_matrix    Input matrix of 32-bit qfloat values.
 * @param[out]  output_matrix   Output matrix of 32-bit qfloat values where results will be stored.
 * @param[in]   m               Number of rows in input matrix.
 * @param[in]   n               Number of columns in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_transpose_aqf32(qf32_t *restrict input_matrix, qf32_t *restrict output_matrix, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates the transpose of a 32-bit integer input matrix
 *              and stores the result in the 32-bit integer output matrix.
 * @param[in]   input_matrix    Input matrix of 32-bit integer values.
 * @param[out]  output_matrix   Output matrix of 32-bit integer values where results will be stored.
 * @param[in]   m               Number of rows in input matrix.
 * @param[in]   n               Number of columns in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_transpose_int32_outofplace(int32_t *restrict input_matrix, int32_t *restrict output_matrix, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates the in-place transpose of a square 32-bit integer input matrix.
 * @param[in,out] matrix        Input/output matrix of 32-bit integer values.
 * @param[in]   n               Number of rows and columns in the matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_transpose_int32_inplace(int32_t *restrict matrix, uint32_t n);

/**
 * @brief       HVX function that calculates forward substitution of 32-bit float lower triangular input matrix
 *              and stores the result in the 32-bit float output matrix.
 * @param[in]   input_matrix1    mXm Input matrix of 32-bit float values.
 * @param[in]   input_matrix2    1Xm Input matrix of 32-bit float values.
 * @param[out]  output           1Xm Output matrix of 32-bit float values where results will be stored.
 * @param[in]   m                Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_forward_substitution_af(float *restrict input_matrix1, float *restrict input_matrix2, float *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates forward substitution of 32-bit qfloat32 lower triangular input matrix
 *              and stores the result in the 32-bit qfloat32 output matrix.
 * @param[in]   input_matrix1    mXm Input matrix of 32-bit qfloat32 values.
 * @param[in]   input_matrix2    1Xm Input matrix of 32-bit qfloat32 values.
 * @param[out]  output           1Xm Output matrix of 32-bit qfloat32 values where results will be stored.
 * @param[in]   m                Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_forward_substitution_aqf32(qf32_t *restrict input1, qf32_t *restrict input2, qf32_t *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates back substitution of 32-bit float upper triangular input matrix
 *              and stores the result in the 32-bit float output matrix.
 * @param[in]   input_matrix1    mXm Input matrix of 32-bit float values.
 * @param[in]   input_matrix2    1Xm Input matrix of 32-bit float values.
 * @param[out]  output           1Xm Output matrix of 32-bit float values where results will be stored.
 * @param[in]   m                Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_back_substitution_af(float *restrict input_matrix1, float *restrict input_matrix2, float *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates back substitution of 32-bit qfloat32 upper triangular input matrix
 *              and stores the result in the 32-bit qfloat32 output matrix.
 * @param[in]   input_matrix1    mXm Input matrix of 32-bit qfloat32 values.
 * @param[in]   input_matrix2    1Xm Input matrix of 32-bit qfloat32 values.
 * @param[out]  output           1Xm Output matrix of 32-bit qfloat32 values where results will be stored.
 * @param[in]   m                Number of columns and rows in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_back_substitution_aqf32(qf32_t *restrict input_matrix1, qf32_t *restrict input_matrix2, qf32_t *restrict output, uint32_t m);

/**
 * @brief       HVX function that calculates SSYRK of BLAS for float32.
 * @param[in]   input_matrix1    nXn Input matrix of 32-bit float values.
 * @param[in]   input_matrix2    nXm Input matrix of 32-bit float values.
 * @param[out]  output           nXn Output matrix of 32-bit float values where results will be stored.
 * @param[in]   n                Number of columns and rows in input_matrix1/output matrix and rows in input_matrix2.
 * @param[in]   m                Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_sym_rank_k_update_af(float *restrict input_matrix1, float *restrict input_matrix2, float *restrict output, uint32_t n, uint32_t m);


/**
 * @brief       HVX function that calculates SSYRK of BLAS for qfloat32.
 * @param[in]   input_matrix1    nXn Input matrix of 32-bit qfloat values.
 * @param[in]   input_matrix2    nXm Input matrix of 32-bit qfloat values.
 * @param[out]  output           nXn Output matrix of 32-bit qfloat values where results will be stored.
 * @param[in]   n                Number of columns and rows in input_matrix1/output matrix and rows in input_matrix2.
 * @param[in]   m                Number of columns in input_matrix2.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_sym_rank_k_update_aqf32(qf32_t *restrict input_matrix1, qf32_t *restrict input_matrix2, qf32_t *restrict output, uint32_t n, uint32_t m);

/**
 * @brief       HVX function that calculates product of a 32-bit float input matrix and the
 *              transpose of a second 32-bit float input matrix (C = A * B^T), and stores the
 *              result in the 32-bit float output matrix.
 * @param[in]   input_matrix1    mXn Input matrix of 32-bit float values.
 * @param[in]   input_matrix2    pXn Input matrix of 32-bit float values.
 * @param[out]  output           mXp Output matrix of 32-bit float values where results will be stored.
 * @param[in]   m                Number of rows in input_matrix1/output.
 * @param[in]   n                Number of columns in input_matrix1/input_matrix2.
 * @param[in]   p                Number of rows in input_matrix2 and columns in output.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matmul_transpose_af(float *input_matrix1, float *input_matrix2, float *output, uint32_t m, uint32_t n, uint32_t p);

/**
 * @brief       HVX function that calculates the inverse of a square 32-bit float input matrix
 *              via Gauss-Jordan elimination, and stores the result in the 32-bit float output matrix.
 * @param[in]   input_matrix    nXn Input matrix of 32-bit float values.
 * @param[out]  output_matrix   nXn Output matrix of 32-bit float values where the inverse will be stored.
 * @param[in]   scratch         Caller-allocated, VLEN-byte aligned scratch buffer of n*(2*n) floats.
 * @param[in]   n                Number of rows and columns in input/output matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1 (NULL input or singular matrix).
 */
int32_t qhblas_hvx_matrix_inverse_nxn_af(float *restrict input_matrix, float *restrict output_matrix, float *restrict scratch, uint32_t n);

/**
 * @brief       HVX function that solves the linear system Ax = b for a square 32-bit float
 *              input matrix and right-hand-side vector, via LU decomposition with partial
 *              pivoting, and stores the solution in the 32-bit float output vector.
 * @param[in]   input_matrix    nXn Input matrix of 32-bit float values.
 * @param[in]   input_vector    1Xn Input vector of 32-bit float values.
 * @param[out]  output_vector   1Xn Output vector of 32-bit float values where the solution will be stored.
 * @param[in]   lu_scratch      Caller-allocated, VLEN-byte aligned scratch buffer of n*n floats.
 * @param[in]   piv_scratch     Caller-allocated scratch buffer of n int32_t values.
 * @param[in]   n                Number of rows and columns in input_matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1 (NULL input or singular matrix).
 */
int32_t qhblas_hvx_lu_solve_af(float *restrict input_matrix, float *restrict input_vector, float *restrict output_vector, float *restrict lu_scratch, int32_t *restrict piv_scratch, uint32_t n);

/**
 * @brief       HVX function that solves xB = A for x (right matrix division) of two 32-bit
 *              float input matrices, computed as x = A * B^-1, and stores the result in the
 *              32-bit float output matrix.
 * @param[in]   input_matrix_a  mXn Input matrix of 32-bit float values.
 * @param[in]   input_matrix_b  nXn Input matrix of 32-bit float values.
 * @param[out]  output_matrix   mXn Output matrix of 32-bit float values where results will be stored.
 * @param[in]   scratch         Caller-allocated, VLEN-byte aligned scratch buffer of 2*n*n + 4*n floats.
 * @param[in]   piv_scratch     Caller-allocated scratch buffer of n int32_t values.
 * @param[in]   m                Number of rows in input_matrix_a/output_matrix.
 * @param[in]   n                Number of columns in input_matrix_a/output_matrix and rows/columns in input_matrix_b.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_matrix_rdiv_af(float *restrict input_matrix_a, float *restrict input_matrix_b, float *restrict output_matrix, float *restrict scratch, int32_t *restrict piv_scratch, uint32_t m, uint32_t n);

/**
 * @brief       HVX function that calculates the product of a Hermitian complex input matrix
 *              and a general complex input matrix (C = H * B), and stores the result in the
 *              complex output matrix.
 * @param[in]   H    mXk Input Hermitian matrix of float complex values.
 * @param[in]   B    kXn Input matrix of float complex values.
 * @param[out]  C    mXn Output matrix of float complex values where results will be stored.
 * @param[in]   m    Number of rows in H/C.
 * @param[in]   k    Number of columns in H and rows in B.
 * @param[in]   n    Number of columns in B/C.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_hermitian_matmul_acf(_Complex float *restrict H, _Complex float *restrict B, _Complex float *restrict C, uint32_t m, uint32_t k, uint32_t n);

/**
 * @brief       HVX function that calculates the conjugate (Hermitian) transpose of a complex
 *              input matrix, and stores the result in the complex output matrix.
 * @param[in]   input    mXn Input matrix of float complex values.
 * @param[out]  output   nXm Output matrix of float complex values where results will be stored.
 * @param[in]   m        Number of rows in input matrix.
 * @param[in]   n        Number of columns in input matrix.
 * @return      Function status: returns 0 on successful execution, otherwise -1.
 */
int32_t qhblas_hvx_hermitian_transpose_acf(_Complex float *restrict input, _Complex float *restrict output, uint32_t m, uint32_t n);

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* _QHBLAS_HVX_H */
