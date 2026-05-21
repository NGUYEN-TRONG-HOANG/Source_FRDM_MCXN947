#ifndef HYBRID_DEBUG_H_
#define HYBRID_DEBUG_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint32_t crc32_compute_i8(const int8_t *data, int32_t n);

void tensor_qmin_qmax_i8(
    const int8_t *data,
    int32_t n,
    int32_t *qmin,
    int32_t *qmax);

uint32_t hybrid_time_us(void);

#ifdef __cplusplus
}
#endif

#endif /* HYBRID_DEBUG_H_ */