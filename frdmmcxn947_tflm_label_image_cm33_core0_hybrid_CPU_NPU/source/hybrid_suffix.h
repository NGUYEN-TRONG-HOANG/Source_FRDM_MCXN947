#ifndef HYBRID_SUFFIX_H_
#define HYBRID_SUFFIX_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int hybrid_suffix_init(void);

/*
 * RAM-optimized in-place suffix.
 *
 * Input/workspace:
 *   s21_workspace initially contains:
 *      s21 [1,32,40,36] int8 = S21_BYTES = 46080 bytes
 *
 * During inference:
 *   s21_workspace will be overwritten and reused.
 *
 * Output:
 *   output_det [1,16,20,8] int8 = DET_OUT_BYTES = 2560 bytes
 */
int hybrid_suffix_run_inplace(int8_t *s21_workspace, int8_t *output_det);

/*
 * Compatibility API.
 * Disabled in RAM-optimized build because const input would require
 * another 46080-byte workspace.
 */
int hybrid_suffix_run(const int8_t *s21, int8_t *output_det);

/*
 * Buffer report helpers.
 */
const void *hybrid_suffix_get_tmp72_addr(void);
unsigned int hybrid_suffix_get_tmp72_size(void);

#ifdef __cplusplus
}
#endif

#endif /* HYBRID_SUFFIX_H_ */