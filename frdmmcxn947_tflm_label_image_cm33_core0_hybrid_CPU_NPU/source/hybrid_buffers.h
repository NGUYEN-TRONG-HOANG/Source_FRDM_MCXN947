#ifndef HYBRID_BUFFERS_H_
#define HYBRID_BUFFERS_H_

#include <stdint.h>
#include "hybrid_config.h"

#ifdef __cplusplus
extern "C" {
#endif

extern int8_t g_s21[S21_BYTES];

extern int8_t g_buf72_a[TENSOR_16x20x72_BYTES];
extern int8_t g_buf72_b[TENSOR_16x20x72_BYTES];
extern int8_t g_buf72_c[TENSOR_16x20x72_BYTES];
extern int8_t g_buf72_d[TENSOR_16x20x72_BYTES];

extern int8_t g_buf96_a[TENSOR_16x20x96_BYTES];
extern int8_t g_buf96_b[TENSOR_16x20x96_BYTES];

extern int8_t g_output_det[DET_OUT_BYTES];

#ifdef __cplusplus
}
#endif

#endif