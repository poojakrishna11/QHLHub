/*
 Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 SPDX-License-Identifier: BSD-3-Clause-Clear
*/
#include <iostream>
#include <gtest/gtest.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>
#if RUN_ON_HVX == 1
#include "qhdsp_hvx.h"
#include "HAP_compute_res.h"

#pragma weak HAP_compute_res_acquire
#pragma weak HAP_compute_res_release

#define VLEN          128
#define IND_SZ        256
#define KERN_SZ       77
#define WIDTH         20
#define HEIGHT        20
#define LOOPS         3
#define SCRATCHPAD_SZ (512 * 4)

static uint16_t in_indices[IND_SZ * 2]    __attribute__((aligned(VLEN)));
static int16_t  in_values[IND_SZ]         __attribute__((aligned(VLEN)));
static int16_t  kernel[KERN_SZ * KERN_SZ] __attribute__((aligned(VLEN)));
static int32_t  out_vals[IND_SZ]          __attribute__((aligned(VLEN)));
static int32_t  ref_vals[IND_SZ];

/* Scatter/gather HVX ops require VTCM, so the scratchpad is acquired from VTCM in main() */
static uint8_t       *scratchpad = NULL;
static unsigned int   context_id = 0;

static void fill_random_input(uint16_t *in_indices, int16_t *in_values,
                               int16_t *kernel)
{
    for (uint32_t i = 0; i < IND_SZ * 2; i += 2) {
        in_indices[i]     = (uint16_t)(rand() % WIDTH);
        in_indices[i + 1] = (uint16_t)(rand() % HEIGHT);
    }
    for (uint32_t i = 0; i < IND_SZ; i++)
        in_values[i] = (int16_t)(rand() % 65534);
    for (uint32_t i = 0; i < KERN_SZ * KERN_SZ; i++)
        kernel[i] = (int16_t)(rand() % 65534);
}

static void generate_ref_output(const uint16_t *in_indices, const int16_t *in_values,
                                  const int16_t *kernel, int32_t *out_vals)
{
    const int half = KERN_SZ / 2;
    memset(out_vals, 0, IND_SZ * sizeof(int32_t));
    for (uint32_t i = 0; i < IND_SZ; i++) {
        int ox = in_indices[2 * i];
        int oy = in_indices[2 * i + 1];
        int32_t sum = 0;
        for (uint32_t j = 0; j < IND_SZ; j++) {
            int ix = in_indices[2 * j];
            int iy = in_indices[2 * j + 1];
            int n = ox - ix + half;
            int m = oy - iy + half;
            if (n >= 0 && n < KERN_SZ && m >= 0 && m < KERN_SZ)
                sum += (int32_t)in_values[j] * (int32_t)kernel[m * KERN_SZ + n];
        }
        out_vals[i] = sum;
    }
}

TEST(SparseConv_AH, InvalidInputs)
{
    memset(in_indices, 0, sizeof(in_indices));
    memset(in_values,  0, sizeof(in_values));
    memset(kernel,     0, sizeof(kernel));
    memset(out_vals,   0, sizeof(out_vals));
    memset(scratchpad, 0, SCRATCHPAD_SZ);

    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(NULL,       IND_SZ, in_values, WIDTH, HEIGHT, kernel, KERN_SZ, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, 0,      in_values, WIDTH, HEIGHT, kernel, KERN_SZ, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, NULL,      WIDTH, HEIGHT, kernel, KERN_SZ, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, in_values, 0,     HEIGHT, kernel, KERN_SZ, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, in_values, WIDTH, 0,      kernel, KERN_SZ, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, in_values, WIDTH, HEIGHT, NULL,   KERN_SZ, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, in_values, WIDTH, HEIGHT, kernel, 0,       scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, in_values, WIDTH, HEIGHT, kernel, KERN_SZ, NULL,       SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_scatter_ah(in_indices, IND_SZ, in_values, WIDTH, HEIGHT, kernel, KERN_SZ, scratchpad, 0),             -1);

    EXPECT_EQ(qhdsp_hvx_sparse_conv_gather_ah(NULL,       IND_SZ, WIDTH, KERN_SZ, out_vals, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_gather_ah(in_indices, 0,      WIDTH, KERN_SZ, out_vals, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_gather_ah(in_indices, IND_SZ, 0,     KERN_SZ, out_vals, scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_gather_ah(in_indices, IND_SZ, WIDTH, KERN_SZ, NULL,     scratchpad, SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_gather_ah(in_indices, IND_SZ, WIDTH, KERN_SZ, out_vals, NULL,       SCRATCHPAD_SZ), -1);
    EXPECT_EQ(qhdsp_hvx_sparse_conv_gather_ah(in_indices, IND_SZ, WIDTH, KERN_SZ, out_vals, scratchpad, 0),             -1);
}

TEST(SparseConv_AH, ValidInputs)
{
    for (int loop = 0; loop < LOOPS; loop++) {
        memset(scratchpad, 0, SCRATCHPAD_SZ);

        fill_random_input(in_indices, in_values, kernel);
        generate_ref_output(in_indices, in_values, kernel, ref_vals);

        int32_t ret = qhdsp_hvx_sparse_conv_ah(in_indices, IND_SZ, in_values,
                                                WIDTH, HEIGHT, kernel, KERN_SZ,
                                                out_vals, scratchpad, SCRATCHPAD_SZ);
        ASSERT_EQ(ret, 0);

        for (uint32_t j = 0; j < IND_SZ; j++) {
            EXPECT_EQ(ref_vals[j], out_vals[j])
                << "mismatch at j=" << j << " loop=" << loop;
            if (ref_vals[j] != out_vals[j]) break;
        }
    }
}

static void acquire_vtcm_scratchpad()
{
    if (compute_resource_attr_init)
    {
        compute_res_attr_t compute_res;
        unsigned char b_serialize = 1;

        HAP_compute_res_attr_init(&compute_res);
        HAP_compute_res_attr_set_serialize(&compute_res, b_serialize);
        HAP_compute_res_attr_set_vtcm_param(&compute_res, SCRATCHPAD_SZ, 1);

        unsigned int timeout_us = 10000;

        context_id = HAP_compute_res_acquire(&compute_res, timeout_us);
        if (context_id == 0)
        {
            std::cerr << "Could not acquire VTCM\n";
        }
        scratchpad = (uint8_t *)HAP_compute_res_attr_get_vtcm_ptr(&compute_res);
    }
}

static void release_vtcm_scratchpad()
{
    if (compute_resource_attr_init && context_id != 0)
    {
        HAP_compute_res_release(context_id);
        context_id = 0;
    }
}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    acquire_vtcm_scratchpad();
    int ret = RUN_ALL_TESTS();
    release_vtcm_scratchpad();
    return ret;
}
#else
int main() {
    std::cout<<"No scalar kernel supported for qhl_sparse_conv_ah\n";
    return 0; }
#endif // RUN_ON_HVX == 1
