#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct
{
    uintptr_t start;
    uintptr_t end;
} MemRange;

static inline uintptr_t AlignUpUintPtr(uintptr_t x, uintptr_t align)
{
    return (x + align - 1U) & ~(align - 1U);
}

static inline uintptr_t AlignDownUintPtr(uintptr_t x, uintptr_t align)
{
    return x & ~(align - 1U);
}

static inline bool RangesOverlap(MemRange a, MemRange b)
{
    return (a.start < b.end) && (b.start < a.end);
}

static inline MemRange MakeRange(const void *ptr, size_t size)
{
    MemRange r;
    r.start = (uintptr_t)ptr;
    r.end = r.start + size;
    return r;
}