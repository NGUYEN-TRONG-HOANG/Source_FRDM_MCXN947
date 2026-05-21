#include "memory_probe.h"

#include <stdint.h>
#include <stdio.h>

#ifndef PRINTF
#define PRINTF printf
#endif

#ifndef MEMORY_PROBE_STACK_ENABLE
#define MEMORY_PROBE_STACK_ENABLE 0
#endif

#if MEMORY_PROBE_STACK_ENABLE

#define STACK_PATTERN 0xA5u
#define STACK_GUARD_BYTES 512u

extern "C" uint32_t __StackLimit __attribute__((weak));
extern "C" uint32_t __StackTop __attribute__((weak));

static uintptr_t g_fill_start = 0;
static uintptr_t g_fill_end = 0;
static uintptr_t g_stack_top = 0;

static inline uintptr_t get_sp(void)
{
    uintptr_t sp;
    __asm volatile ("mov %0, sp" : "=r" (sp));
    return sp;
}

void memory_probe_stack_init(void)
{
    uintptr_t stack_limit = (uintptr_t)&__StackLimit;
    uintptr_t stack_top = (uintptr_t)&__StackTop;
    uintptr_t sp = get_sp();

    if (stack_limit == 0 || stack_top == 0 || stack_top <= stack_limit)
    {
        PRINTF("[MEM][WARN] stack symbols invalid. Check linker symbols.\r\n");
        PRINTF("[MEM][WARN] __StackLimit=0x%08x __StackTop=0x%08x\r\n",
               (unsigned)stack_limit,
               (unsigned)stack_top);
        return;
    }

    g_stack_top = stack_top;

    uintptr_t fill_start = stack_limit;
    uintptr_t fill_end = stack_limit;

    if (sp > (stack_limit + STACK_GUARD_BYTES))
    {
        fill_end = sp - STACK_GUARD_BYTES;
    }

    if (fill_end <= fill_start)
    {
        PRINTF("[MEM][WARN] stack fill region empty.\r\n");
        return;
    }

    g_fill_start = fill_start;
    g_fill_end = fill_end;

    uint8_t *p = (uint8_t *)g_fill_start;

    while ((uintptr_t)p < g_fill_end)
    {
        *p++ = STACK_PATTERN;
    }

    PRINTF("[MEM] stack probe init\r\n");
    PRINTF("[MEM] stack_limit = 0x%08x\r\n", (unsigned)stack_limit);
    PRINTF("[MEM] stack_top   = 0x%08x\r\n", (unsigned)stack_top);
    PRINTF("[MEM] init_sp     = 0x%08x\r\n", (unsigned)sp);
    PRINTF("[MEM] fill_start  = 0x%08x\r\n", (unsigned)g_fill_start);
    PRINTF("[MEM] fill_end    = 0x%08x\r\n", (unsigned)g_fill_end);
}

void memory_probe_stack_report(void)
{
    if (g_fill_start == 0 || g_fill_end == 0 || g_fill_end <= g_fill_start)
    {
        PRINTF("\r\n================ STACK REPORT =====================\r\n");
        PRINTF("[STACK][WARN] stack probe was not initialized.\r\n");
        PRINTF("==================================================\r\n");
        return;
    }

    uint8_t *p = (uint8_t *)g_fill_start;

    while ((uintptr_t)p < g_fill_end && *p == STACK_PATTERN)
    {
        p++;
    }

    uintptr_t first_overwritten = (uintptr_t)p;

    unsigned int extra_stack_used = 0;

    if (first_overwritten < g_fill_end)
    {
        extra_stack_used = (unsigned int)(g_fill_end - first_overwritten);
    }

    unsigned int active_at_init = 0;

    if (g_stack_top > g_fill_end)
    {
        active_at_init = (unsigned int)(g_stack_top - g_fill_end);
    }

    unsigned int estimated_stack_highwater = active_at_init + extra_stack_used;

    PRINTF("\r\n================ STACK REPORT =====================\r\n");
    PRINTF("[STACK] fill bytes               : %u\r\n",
           (unsigned)(g_fill_end - g_fill_start));
    PRINTF("[STACK] active_at_init bytes      : %u\r\n", active_at_init);
    PRINTF("[STACK] extra_used_after_init     : %u\r\n", extra_stack_used);
    PRINTF("[STACK] estimated highwater bytes : %u\r\n", estimated_stack_highwater);
    PRINTF("==================================================\r\n");
}

#else

void memory_probe_stack_init(void)
{
    /*
     * Disabled by default for clean final report log.
     */
}

void memory_probe_stack_report(void)
{
    /*
     * Disabled by default for clean final report log.
     */
}

#endif