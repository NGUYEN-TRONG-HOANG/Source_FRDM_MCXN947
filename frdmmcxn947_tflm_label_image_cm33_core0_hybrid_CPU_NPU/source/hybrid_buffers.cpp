#include "hybrid_buffers.h"

#if defined(__GNUC__)
#define ALIGN_16 __attribute__((aligned(16)))
#else
#define ALIGN_16
#endif

int8_t g_s21[S21_BYTES] ALIGN_16;

int8_t g_buf72_a[TENSOR_16x20x72_BYTES] ALIGN_16;
int8_t g_buf72_b[TENSOR_16x20x72_BYTES] ALIGN_16;
int8_t g_buf72_c[TENSOR_16x20x72_BYTES] ALIGN_16;
int8_t g_buf72_d[TENSOR_16x20x72_BYTES] ALIGN_16;

int8_t g_buf96_a[TENSOR_16x20x96_BYTES] ALIGN_16;
int8_t g_buf96_b[TENSOR_16x20x96_BYTES] ALIGN_16;

int8_t g_output_det[DET_OUT_BYTES] ALIGN_16;