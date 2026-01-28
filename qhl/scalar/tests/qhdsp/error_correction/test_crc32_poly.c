/**=============================================================================
  @file
     test_crc32_poly.c

  @brief
     Accuracy test for qhdsp_crc23_poly function

  Copyright (c) 2022 Qualcomm Technologies Incorporated.
  All Rights Reserved. Qualcomm Proprietary and Confidential.
  =============================================================================**/

#include "qhdsp.h"
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define POLY32 0x1EDC6F41

void generate_crc32_table(uint32_t GenPoly, uint32_t *crctab)
{
   uint32_t crc;
   int i, j;

   for (i = 0; i < 256; i++) {
       crc = i<<24;                                                                                                                                                                                                                                 for (j = 0; j <8; j++) {
           crc = (crc << 1) ^ (crc & 0x80000000 ? GenPoly : 0);
       }
       crctab[i] = crc;
   }
}

uint32_t crc32_ref(uint8_t *data, int length, uint32_t *table)
{
    uint32_t crc_val = 0;

    while(length--) {
        crc_val = (crc_val<<8) ^ table[(crc_val>>24) ^ *data++];
    }

    return crc_val;
}






int main(void)
{
    uint8_t str[] __attribute__((aligned(8))) = "Hello World";
    uint32_t length = strlen((const char*) str);

    uint32_t crc32_poly_qhl = 0;
    crc32_poly_qhl = qhdsp_crc32_poly(str, length);

    uint32_t crc32_table[256];
    generate_crc32_table(POLY32, crc32_table);

    uint32_t ref_val = crc32_ref(str, length, crc32_table);

    if(crc32_poly_qhl==ref_val)
        printf("PASSED\n");
    else
        printf("FAILED\n");


    return 0;
}
