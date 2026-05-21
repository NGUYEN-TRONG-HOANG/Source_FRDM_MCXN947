#ifndef HYBRID_CONFIG_H_
#define HYBRID_CONFIG_H_

#include <stdint.h>
#include <stddef.h>

#define INPUT_H 128
#define INPUT_W 160
#define INPUT_C 3

#define S21_H 32
#define S21_W 40
#define S21_C 36
#define S21_BYTES (S21_H * S21_W * S21_C)   // 46080

#define TENSOR_16x20x36_BYTES (16 * 20 * 36)  // 11520
#define TENSOR_16x20x72_BYTES (16 * 20 * 72)  // 23040
#define TENSOR_16x20x96_BYTES (16 * 20 * 96)  // 30720

#define DET_OUT_H 16
#define DET_OUT_W 20
#define DET_OUT_C 8
#define DET_OUT_BYTES (DET_OUT_H * DET_OUT_W * DET_OUT_C) // 2560

#define NPU_SHARED_ARENA_SAFE_SIZE_BYTES (74 * 1024)

#define HYBRID_CONF_THRESH 0.35f
#define HYBRID_NMS_THRESH  0.45f
#define HYBRID_MAX_DET     32

#endif
