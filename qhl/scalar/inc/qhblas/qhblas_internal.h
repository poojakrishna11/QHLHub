/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#ifndef _QHBLAS_INTERNAL_H
#define _QHBLAS_INTERNAL_H

#ifdef __cplusplus
extern "C" {
#endif

int32_t __qhblas_matrix_inverse2x2_af(float_a8_t *input_matrix, float_a8_t *output_matrix);
int32_t __qhblas_matrix_inverse3x3_af(float_a8_t *input_matrix, float_a8_t *output_matrix);
int32_t __qhblas_matrix_inverse4x4_af(float_a8_t *input_matrix, float_a8_t *output_matrix);
int32_t __qhblas_matrix_inverse2x2_ah(int16_t *input_matrix, int32_t *output_matrix);
int32_t __qhblas_matrix_inverse3x3_ah(int16_t *input_matrix, int32_t *output_matrix);
int32_t __qhblas_matrix_inverse4x4_ah(int16_t *input_matrix, int32_t *output_matrix);
int32_t __qhblas_matrix_inverse2x2_acf(complex float *input_matrix, complex float *output_matrix);
int32_t __qhblas_matrix_inverse3x3_acf(complex float *input_matrix, complex float *output_matrix);
int32_t __qhblas_matrix_inverse4x4_acf(complex float *input_matrix, complex float *output_matrix);

#ifdef __cplusplus
}
#endif

#endif
