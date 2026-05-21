#include "hybrid_debug.h"

#include "fsl_debug_console.h"

uint32_t crc32_compute_i8(const int8_t *data, int32_t n)
{
    uint32_t crc = 0xFFFFFFFFu;

    for (int32_t i = 0; i < n; ++i)
    {
        crc ^= (uint8_t)data[i];

        for (int bit = 0; bit < 8; ++bit)
        {
            uint32_t mask = -(crc & 1u);
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }

    return ~crc;
}

void tensor_qmin_qmax_i8(
    const int8_t *data,
    int32_t n,
    int32_t *qmin,
    int32_t *qmax)
{
    int32_t mn = 127;
    int32_t mx = -128;

    for (int32_t i = 0; i < n; ++i)
    {
        int32_t v = data[i];

        if (v < mn)
        {
            mn = v;
        }

        if (v > mx)
        {
            mx = v;
        }
    }

    *qmin = mn;
    *qmax = mx;
}

/*
 * Tạm thời trả về 0 để build được.
 * Sau này nếu muốn đo thời gian chính xác thì nối với timer.c của project.
 */
uint32_t hybrid_time_us(void)
{
    return 0;
}