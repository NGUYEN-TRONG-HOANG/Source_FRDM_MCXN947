#ifndef HYBRID_SHAPES_H_
#define HYBRID_SHAPES_H_

#include <stdint.h>

#define INPUT_H 128
#define INPUT_W 160
#define INPUT_C 3

#define S21_H 32
#define S21_W 40
#define S21_C 36
#define S21_SIZE (S21_H * S21_W * S21_C)

#define F16_H 16
#define F16_W 20
#define C72 72
#define C96 96

#define TENSOR_16X20X72_SIZE (F16_H * F16_W * C72)
#define TENSOR_16X20X96_SIZE (F16_H * F16_W * C96)

#define OUT_H 16
#define OUT_W 20
#define OUT_C 8
#define OUT_SIZE (OUT_H * OUT_W * OUT_C)

#define NPU_SHARED_ARENA_SIZE_BYTES 81920
#define NPU_SHARED_ARENA_SAFE_SIZE_BYTES 98304

#endif // HYBRID_SHAPES_H_
