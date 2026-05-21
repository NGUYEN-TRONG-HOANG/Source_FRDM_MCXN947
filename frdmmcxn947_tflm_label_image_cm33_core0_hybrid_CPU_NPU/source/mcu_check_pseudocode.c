#include <stdio.h>
#include <stdint.h>

#include "s21_ref.h"
#include "output_det_ref.h"
#include "reference_crc.h"
#include "crc32_util.h"

// User must provide this function in the FRDM-MCXN947 project.
// It must run exactly the final safe hybrid suffix:
//   s21_ref_data -> output_det_mcu
void hybrid_suffix_run(const int8_t *s21_input, int8_t *output_det);

static int8_t output_det_mcu[OUTPUT_DET_REF_EXPECTED_LEN];

void test_suffix_crc_reference(void)
{
   uint32_t s21_crc = crc32_compute_i8(s21_ref_data, s21_ref_data_len);

   printf("[REF] s21 len=%u crc=0x%08lx expected=0x%08lx\r\n",
          s21_ref_data_len,
          (unsigned long)s21_crc,
          (unsigned long)S21_REF_EXPECTED_CRC32);

   if (s21_crc != S21_REF_EXPECTED_CRC32) {
       printf("[FAIL] s21_ref.h corrupted or CRC function mismatch\r\n");
       return;
   }

   hybrid_suffix_run(s21_ref_data, output_det_mcu);

   uint32_t out_crc = crc32_compute_i8(output_det_mcu, OUTPUT_DET_REF_EXPECTED_LEN);
   uint32_t ref_crc = crc32_compute_i8(output_det_ref_data, output_det_ref_data_len);

   printf("[MCU] output len=%u crc=0x%08lx\r\n",
          OUTPUT_DET_REF_EXPECTED_LEN,
          (unsigned long)out_crc);

   printf("[REF] output len=%u crc=0x%08lx expected_macro=0x%08lx\r\n",
          output_det_ref_data_len,
          (unsigned long)ref_crc,
          (unsigned long)OUTPUT_DET_REF_EXPECTED_CRC32);

   if (out_crc == OUTPUT_DET_REF_EXPECTED_CRC32) {
       printf("[PASS] output_det_mcu CRC matches Colab reference\r\n");
   } else {
       printf("[FAIL] output_det_mcu CRC mismatch\r\n");
   }
}
