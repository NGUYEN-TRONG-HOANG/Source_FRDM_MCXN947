#include "cpu_add_requant_i8.h"

#include <stdint.h>
#include <stddef.h>

/*
 * Fixed-point requantization:
 *
 * y = round(((a - za) * scale_a + (b - zb) * scale_b) / scale_y) + zy
 *
 * Let:
 *   ma = scale_a / scale_y
 *   mb = scale_b / scale_y
 *
 * Then:
 *   y = round((a - za) * ma + (b - zb) * mb) + zy
 *
 * Use Q20 fixed-point for ma and mb.
 */
#define CPU_ADD_Q_SHIFT 20
#define CPU_ADD_Q_ONE   (1 << CPU_ADD_Q_SHIFT)
#define CPU_ADD_Q_HALF  (1 << (CPU_ADD_Q_SHIFT - 1))

static inline int8_t clamp_i8(int32_t v)
{
    if (v > 127)
        return 127;
    if (v < -128)
        return -128;
    return (int8_t)v;
}

static inline int32_t round_shift_q20(int32_t acc_q20)
{
    if (acc_q20 >= 0)
    {
        return (acc_q20 + CPU_ADD_Q_HALF) >> CPU_ADD_Q_SHIFT;
    }
    else
    {
        return -(((-acc_q20) + CPU_ADD_Q_HALF) >> CPU_ADD_Q_SHIFT);
    }
}

void cpu_add_requant_i8(const int8_t *a,
                        const int8_t *b,
                        int8_t *y,
                        size_t n,
                        const cpu_add_qparams_t *q)
{
    /*
     * Precompute multiplier once per ADD call.
     * This still uses float, but only 2 divisions per tensor,
     * not per element.
     */
    const float ma_f = q->scale_a / q->scale_y;
    const float mb_f = q->scale_b / q->scale_y;

    const int32_t ma_q20 = (int32_t)(ma_f * (float)CPU_ADD_Q_ONE + (ma_f >= 0.0f ? 0.5f : -0.5f));
    const int32_t mb_q20 = (int32_t)(mb_f * (float)CPU_ADD_Q_ONE + (mb_f >= 0.0f ? 0.5f : -0.5f));

    const int32_t za = q->zero_a;
    const int32_t zb = q->zero_b;
    const int32_t zy = q->zero_y;

    for (size_t i = 0; i < n; ++i)
    {
        const int32_t ai = (int32_t)a[i] - za;
        const int32_t bi = (int32_t)b[i] - zb;

        /*
         * Q20 accumulation.
         *
         * Worst case is safe for int32:
         * ai/bi roughly within [-255, 255],
         * multiplier usually around 0.5–2.5 in Q20.
         */
        const int32_t acc_q20 = ai * ma_q20 + bi * mb_q20;

        const int32_t qy = round_shift_q20(acc_q20) + zy;

        y[i] = clamp_i8(qy);
    }
}