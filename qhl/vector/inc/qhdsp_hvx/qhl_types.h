/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#ifndef _QHL_TYPES_H
#define _QHL_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Complex 16-bit floating-point type
 */
typedef struct
{
    __fp16 r; /**< real part */
    __fp16 i; /**< imaginary part */
}qhl_cfloat16_t;

#ifdef __cplusplus
}
#endif

#endif /* _QHL_TYPES_H */
