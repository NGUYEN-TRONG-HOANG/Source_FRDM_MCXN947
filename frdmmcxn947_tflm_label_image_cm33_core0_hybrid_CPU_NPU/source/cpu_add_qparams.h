#ifndef CPU_ADD_QPARAMS_H_
#define CPU_ADD_QPARAMS_H_

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    float scale_a;
    int32_t zero_a;

    float scale_b;
    int32_t zero_b;

    float scale_y;
    int32_t zero_y;

    uint32_t n;
} cpu_add_qparams_t;

// p1 + p2 -> add12
static const cpu_add_qparams_t QPARAMS_ADD12 = {
    0.056103117764f, 7,
    0.0480141192675f, 18,
    0.0642813369632f, 12,
    23040
};

// add12 + p3 -> add123
static const cpu_add_qparams_t QPARAMS_ADD123 = {
    0.0642813369632f, 12,
    0.0532393492758f, -5,
    0.0784653574228f, 4,
    23040
};

// o1 + o2 -> sum12
static const cpu_add_qparams_t QPARAMS_SUM12 = {
    0.0499093644321f, 4,
    0.0387382470071f, 1,
    0.0551832690835f, 1,
    23040
};

// sum12 + o3 -> sum123
static const cpu_add_qparams_t QPARAMS_SUM123 = {
    0.0551832690835f, 1,
    0.0409584864974f, 7,
    0.060178861022f, -1,
    23040
};

// red + sum123 -> sppadd
static const cpu_add_qparams_t QPARAMS_SPPADD = {
    0.0241778548807f, -128,
    0.060178861022f, -1,
    0.0630835220218f, -12,
    23040
};

#ifdef __cplusplus
}
#endif

#endif // CPU_ADD_QPARAMS_H_
