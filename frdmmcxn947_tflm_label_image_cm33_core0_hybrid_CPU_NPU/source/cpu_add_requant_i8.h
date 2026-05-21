#ifndef CPU_ADD_REQUANT_I8_H_
#define CPU_ADD_REQUANT_I8_H_

#include <stdint.h>
#include <stddef.h>

#include "cpu_add_qparams.h"

#ifdef __cplusplus
extern "C" {
#endif

void cpu_add_requant_i8(const int8_t *a,
                        const int8_t *b,
                        int8_t *y,
                        size_t n,
                        const cpu_add_qparams_t *q);

#ifdef __cplusplus
}
#endif

#endif
