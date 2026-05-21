//#include "hybrid_profiler.h"
//
//#include <stdio.h>
//#include <stdint.h>
//
//#include "fsl_common.h"
//
//#ifndef PRINTF
//#define PRINTF printf
//#endif
//
//static uint64_t g_npu_total_us = 0;
//static uint64_t g_npu_allocate_us = 0;
//static uint64_t g_npu_invoke_us = 0;
//static uint64_t g_cpu_add_us = 0;
//
//static uint32_t g_npu_count = 0;
//static uint32_t g_cpu_add_count = 0;
//
//void profiler_init(void)
//{
//    /*
//     * Enable DWT CYCCNT on Cortex-M33.
//     */
//    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
//    DWT->CYCCNT = 0;
//    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
//
//    profiler_reset();
//}
//
//void profiler_reset(void)
//{
//    g_npu_total_us = 0;
//    g_npu_allocate_us = 0;
//    g_npu_invoke_us = 0;
//    g_cpu_add_us = 0;
//
//    g_npu_count = 0;
//    g_cpu_add_count = 0;
//}
//
//uint32_t profiler_now_cycles(void)
//{
//    return DWT->CYCCNT;
//}
//
//uint32_t profiler_cycles_to_us(uint32_t cycles)
//{
//    uint32_t hz = SystemCoreClock;
//
//    if (hz == 0)
//    {
//        hz = 150000000u;
//    }
//
//    return (uint32_t)(((uint64_t)cycles * 1000000ull) / (uint64_t)hz);
//}
//
//void profiler_add_npu_total(uint32_t us)
//{
//    g_npu_total_us += (uint64_t)us;
//}
//
//void profiler_add_npu_allocate(uint32_t us)
//{
//    g_npu_allocate_us += (uint64_t)us;
//}
//
//void profiler_add_npu_invoke(uint32_t us)
//{
//    g_npu_invoke_us += (uint64_t)us;
//}
//
//void profiler_add_cpu_add(uint32_t us)
//{
//    g_cpu_add_us += (uint64_t)us;
//}
//
//void profiler_inc_npu_count(void)
//{
//    g_npu_count++;
//}
//
//void profiler_inc_cpu_add_count(void)
//{
//    g_cpu_add_count++;
//}
//
//static uint32_t div_u64_u32(uint64_t a, uint32_t b)
//{
//    if (b == 0)
//    {
//        return 0;
//    }
//
//    return (uint32_t)(a / (uint64_t)b);
//}
//
//void profiler_print_summary(uint32_t bench_runs, uint32_t bench_total_us)
//{
//    if (bench_runs == 0)
//    {
//        bench_runs = 1;
//    }
//
//    const uint64_t measured_total_us = g_npu_total_us + g_cpu_add_us;
//
//    const uint32_t avg_bench_us = bench_total_us / bench_runs;
//    const uint32_t avg_npu_total_us = div_u64_u32(g_npu_total_us, bench_runs);
//    const uint32_t avg_npu_invoke_us = div_u64_u32(g_npu_invoke_us, bench_runs);
//    const uint32_t avg_npu_alloc_us = div_u64_u32(g_npu_allocate_us, bench_runs);
//    const uint32_t avg_cpu_add_us = div_u64_u32(g_cpu_add_us, bench_runs);
//    const uint32_t avg_measured_us = div_u64_u32(measured_total_us, bench_runs);
//
//    uint32_t avg_other_us = 0;
//    if (avg_bench_us > avg_measured_us)
//    {
//        avg_other_us = avg_bench_us - avg_measured_us;
//    }
//
//    const uint32_t npu_calls_per_frame = g_npu_count / bench_runs;
//    const uint32_t cpu_add_per_frame = g_cpu_add_count / bench_runs;
//
//    PRINTF("\r\n================ BENCHMARK SUMMARY ================\r\n");
//
//    PRINTF("[BENCH] runs                 : %u\r\n", (unsigned)bench_runs);
//    PRINTF("[BENCH] total_us             : %u\r\n", (unsigned)bench_total_us);
//    PRINTF("[BENCH] avg_us_per_frame     : %u\r\n", (unsigned)avg_bench_us);
//
//    PRINTF("[BENCH] avg_ms_per_frame     : %u.%03u\r\n",
//           (unsigned)(avg_bench_us / 1000),
//           (unsigned)(avg_bench_us % 1000));
//
//    if (bench_total_us > 0)
//    {
//        uint32_t fps_x100 = (uint32_t)(((uint64_t)bench_runs * 100000000ull) /
//                                       (uint64_t)bench_total_us);
//
//        PRINTF("[BENCH] avg FPS              : %u.%02u\r\n",
//               (unsigned)(fps_x100 / 100),
//               (unsigned)(fps_x100 % 100));
//    }
//
//    PRINTF("\r\n");
//
//    PRINTF("[PROFILE] NPU calls/frame    : %u\r\n", (unsigned)npu_calls_per_frame);
//    PRINTF("[PROFILE] CPU ADD/frame      : %u\r\n", (unsigned)cpu_add_per_frame);
//
//    PRINTF("[PROFILE] NPU total/frame us : %u\r\n", (unsigned)avg_npu_total_us);
//    PRINTF("[PROFILE] NPU invoke/frame us: %u\r\n", (unsigned)avg_npu_invoke_us);
//    PRINTF("[PROFILE] NPU alloc/frame us : %u\r\n", (unsigned)avg_npu_alloc_us);
//    PRINTF("[PROFILE] CPU ADD/frame us   : %u\r\n", (unsigned)avg_cpu_add_us);
//
//    PRINTF("[PROFILE] measured/frame us  : %u\r\n", (unsigned)avg_measured_us);
//    PRINTF("[PROFILE] other/frame us     : %u\r\n", (unsigned)avg_other_us);
//
//    PRINTF("===================================================\r\n");
//}


#include "hybrid_profiler.h"

#include <stdint.h>
#include <stdio.h>

#include "fsl_common.h"

#ifndef PRINTF
#define PRINTF printf
#endif

#ifndef PROFILER_CLOCK_HZ
#define PROFILER_CLOCK_HZ 150000000UL
#endif

static uint32_t g_npu_total_us = 0;
static uint32_t g_npu_allocate_us = 0;
static uint32_t g_npu_invoke_us = 0;
static uint32_t g_npu_count = 0;

static uint32_t g_cpu_add_us = 0;
static uint32_t g_cpu_add_count = 0;

void profiler_init(void)
{
#if defined(DWT) && defined(CoreDebug)
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
#endif

    profiler_reset();
}

void profiler_reset(void)
{
    g_npu_total_us = 0;
    g_npu_allocate_us = 0;
    g_npu_invoke_us = 0;
    g_npu_count = 0;

    g_cpu_add_us = 0;
    g_cpu_add_count = 0;
}

uint32_t profiler_now_cycles(void)
{
#if defined(DWT)
    return DWT->CYCCNT;
#else
    return 0;
#endif
}

uint32_t profiler_cycles_to_us(uint32_t cycles)
{
    return (uint32_t)(((uint64_t)cycles * 1000000ull) /
                      (uint64_t)PROFILER_CLOCK_HZ);
}

uint32_t profiler_get_clock_hz(void)
{
    return (uint32_t)PROFILER_CLOCK_HZ;
}

void profiler_add_npu_total(uint32_t us)
{
    g_npu_total_us += us;
}

void profiler_add_npu_allocate(uint32_t us)
{
    g_npu_allocate_us += us;
}

void profiler_add_npu_invoke(uint32_t us)
{
    g_npu_invoke_us += us;
}

void profiler_inc_npu_count(void)
{
    g_npu_count++;
}

void profiler_add_cpu_add(uint32_t us)
{
    g_cpu_add_us += us;
}

void profiler_inc_cpu_add_count(void)
{
    g_cpu_add_count++;
}

uint32_t profiler_get_npu_total_us(void)
{
    return g_npu_total_us;
}

uint32_t profiler_get_npu_allocate_us(void)
{
    return g_npu_allocate_us;
}

uint32_t profiler_get_npu_invoke_us(void)
{
    return g_npu_invoke_us;
}

uint32_t profiler_get_npu_count(void)
{
    return g_npu_count;
}

uint32_t profiler_get_cpu_add_us(void)
{
    return g_cpu_add_us;
}

uint32_t profiler_get_cpu_add_count(void)
{
    return g_cpu_add_count;
}

void profiler_print_summary(uint32_t runs, uint32_t all_us)
{
    uint32_t avg_us = 0;
    uint32_t fps_x100 = 0;

    if (runs > 0)
    {
        avg_us = all_us / runs;
    }

    if (avg_us > 0)
    {
        fps_x100 = (uint32_t)(100000000ull / (uint64_t)avg_us);
    }

    uint32_t npu_calls_per_frame = 0;
    uint32_t cpu_add_per_frame = 0;

    uint32_t npu_total_per_frame = 0;
    uint32_t npu_invoke_per_frame = 0;
    uint32_t npu_alloc_per_frame = 0;
    uint32_t cpu_add_per_frame_us = 0;

    if (runs > 0)
    {
        npu_calls_per_frame = g_npu_count / runs;
        cpu_add_per_frame = g_cpu_add_count / runs;

        npu_total_per_frame = g_npu_total_us / runs;
        npu_invoke_per_frame = g_npu_invoke_us / runs;
        npu_alloc_per_frame = g_npu_allocate_us / runs;
        cpu_add_per_frame_us = g_cpu_add_us / runs;
    }

    uint32_t measured_per_frame = npu_total_per_frame + cpu_add_per_frame_us;
    uint32_t other_per_frame = 0;

    if (avg_us > measured_per_frame)
    {
        other_per_frame = avg_us - measured_per_frame;
    }

    PRINTF("\r\n================ BENCHMARK SUMMARY ================\r\n");
    PRINTF("[BENCH] runs                 : %u\r\n", (unsigned)runs);
    PRINTF("[BENCH] total_us             : %u\r\n", (unsigned)all_us);
    PRINTF("[BENCH] avg_us_per_frame     : %u\r\n", (unsigned)avg_us);
    PRINTF("[BENCH] avg_ms_per_frame     : %u.%03u\r\n",
           (unsigned)(avg_us / 1000),
           (unsigned)(avg_us % 1000));
    PRINTF("[BENCH] avg FPS              : %u.%02u\r\n",
           (unsigned)(fps_x100 / 100),
           (unsigned)(fps_x100 % 100));

    PRINTF("\r\n[PROFILE] NPU calls/frame    : %u\r\n", (unsigned)npu_calls_per_frame);
    PRINTF("[PROFILE] CPU ADD/frame      : %u\r\n", (unsigned)cpu_add_per_frame);
    PRINTF("[PROFILE] NPU total/frame us : %u\r\n", (unsigned)npu_total_per_frame);
    PRINTF("[PROFILE] NPU invoke/frame us: %u\r\n", (unsigned)npu_invoke_per_frame);
    PRINTF("[PROFILE] NPU alloc/frame us : %u\r\n", (unsigned)npu_alloc_per_frame);
    PRINTF("[PROFILE] CPU ADD/frame us   : %u\r\n", (unsigned)cpu_add_per_frame_us);
    PRINTF("[PROFILE] measured/frame us  : %u\r\n", (unsigned)measured_per_frame);
    PRINTF("[PROFILE] other/frame us     : %u\r\n", (unsigned)other_per_frame);
    PRINTF("===================================================\r\n");
}
