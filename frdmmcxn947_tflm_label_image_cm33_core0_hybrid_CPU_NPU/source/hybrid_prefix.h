#ifndef HYBRID_PREFIX_H_
#define HYBRID_PREFIX_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Run prefix from RGB888 image in Flash/camera source to s21.
 *
 * image_rgb888:
 *   RGB888 image [128,160,3] stored in Flash or read-only memory.
 *
 * s21_out:
 *   output feature [1,32,40,36], size S21_BYTES.
 */
int hybrid_prefix_run_image_to_s21(const uint8_t *image_rgb888,
                                   int8_t *s21_out);

#ifdef __cplusplus
}
#endif

#endif