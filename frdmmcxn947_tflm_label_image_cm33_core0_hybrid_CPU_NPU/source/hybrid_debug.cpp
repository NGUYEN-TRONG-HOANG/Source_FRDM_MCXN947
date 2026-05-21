#include "hybrid_debug.h"
#include <stdio.h>

#ifndef PRINTF
#define PRINTF printf
#endif

uint32_t crc32_i8(const int8_t *x, size_t n)
{
    uint32_t crc = 0xFFFFFFFFu;

    for (size_t i = 0; i < n; ++i)
    {
        crc ^= (uint8_t)x[i];
        for (int b = 0; b < 8; ++b)
        {
            uint32_t mask = -(crc & 1u);
            crc = (crc >> 1) ^ (0xEDB88320u & mask);
        }
    }

    return ~crc;
}

void print_i8_stats(const char *name, const int8_t *x, size_t n)
{
    if (!x || n == 0)
    {
        PRINTF("[STAT] %s null/empty\r\n", name);
        return;
    }

    int mn = 127;
    int mx = -128;
    long sum = 0;

    for (size_t i = 0; i < n; ++i)
    {
        int v = x[i];
        if (v < mn) mn = v;
        if (v > mx) mx = v;
        sum += v;
    }

    PRINTF("[STAT] %-20s n=%u min=%d max=%d mean=%d crc=0x%08X\r\n",
           name,
           (unsigned)n,
           mn,
           mx,
           (int)(sum / (long)n),
           (unsigned)crc32_i8(x, n));
}
