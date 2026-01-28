/**=============================================================================
@file
   qhdsp_fft_common.c

@brief
   Common routines for complex and real implementations of FFT and IFFT.

Copyright (c) 2019 Qualcomm Technologies Incorporated.
All Rights Reserved. Qualcomm Proprietary and Confidential.
=============================================================================**/

#include "qhdsp.h"
void qhdsp_acf_r1dfft_af_opt(float *x_asm, int32_t nPoints, float *w_asm, float *Wk, float complex *y_asm, float complex *my)
{
		fft2x2_asm(x_asm, y_asm, w_asm, nPoints/2);
		fft_cx2r_asm(y_asm, Wk, my, nPoints/2);
}