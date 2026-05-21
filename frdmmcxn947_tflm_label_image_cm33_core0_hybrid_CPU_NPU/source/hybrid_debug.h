#ifndef HYBRID_DEBUG_H_
#define HYBRID_DEBUG_H_

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void print_i8_stats(const char *name, const int8_t *x, size_t n);
uint32_t crc32_i8(const int8_t *x, size_t n);

#ifdef __cplusplus
}
#endif

#endif