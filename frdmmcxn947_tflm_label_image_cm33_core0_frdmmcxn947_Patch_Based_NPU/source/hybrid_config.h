#ifndef HYBRID_CONFIG_H_
#define HYBRID_CONFIG_H_

#include <stdint.h>

/* ============================================================
 * Image / model shapes
 * ============================================================ */

#define IMG_H 128
#define IMG_W 160
#define IMG_C 3
#define IMG_BYTES (IMG_H * IMG_W * IMG_C)

#define PREFIX_IN_H 52
#define PREFIX_IN_W 60
#define PREFIX_IN_C 3
#define PREFIX_IN_BYTES (PREFIX_IN_H * PREFIX_IN_W * PREFIX_IN_C)

#define PREFIX_OUT_H 13
#define PREFIX_OUT_W 15
#define PREFIX_OUT_C 36
#define PREFIX_OUT_BYTES (PREFIX_OUT_H * PREFIX_OUT_W * PREFIX_OUT_C)

#define PREFIX_IN_SCALE  1.0f
#define PREFIX_IN_ZP     0

#define PREFIX_OUT_SCALE 0.0583019033074379f
#define PREFIX_OUT_ZP    (-122)

#define S21_H 32
#define S21_W 40
#define S21_C 36
#define S21_BYTES (S21_H * S21_W * S21_C)

#define S21_SCALE 0.0583019033074379f
#define S21_ZP    (-122)

#define OUT_H 16
#define OUT_W 20
#define OUT_C 8
#define OUT_BYTES (OUT_H * OUT_W * OUT_C)

#define OUT_SCALE 0.07179643958806992f
#define OUT_ZP    52

#define TENSOR_16_20_72_BYTES (16 * 20 * 72)
#define TENSOR_16_20_96_BYTES (16 * 20 * 96)

/* ============================================================
 * Real-data RAM layout
 * ============================================================
 *
 * Prefix + G00 + model01 phase:
 *
 *   g_work_arena[0 ... G00_SLICE_BYTES)
 *       = G00 arena
 *       = contains real s21 inside G00 input tensor
 *
 *   g_work_arena[G00_SLICE_BYTES ... WORK_ARENA_BYTES)
 *       = prefix arena first
 *       = then model01 arena
 *
 * After model01:
 *
 *   g_work_arena[0 ... WORK_ARENA_BYTES)
 *       = full arena for model02..34
 *
 * g_tmp:
 *   one external intermediate buffer.
 */

#define WORK_ARENA_BYTES       (136 * 1024)
#define G00_SLICE_BYTES        (76 * 1024)
#define PREFIX_SLICE_BYTES     (WORK_ARENA_BYTES - G00_SLICE_BYTES)

#define TMP_BUFFER_BYTES       TENSOR_16_20_96_BYTES

/* ============================================================
 * Benchmark config
 * ============================================================ */

#define BENCH_WARMUP_RUNS      1
#define BENCH_MEASURE_RUNS     100

#endif /* HYBRID_CONFIG_H_ */
