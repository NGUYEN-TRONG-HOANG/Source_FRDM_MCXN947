#include <stdio.h>
#include <stdint.h>

#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"

#include "hybrid_config.h"
#include "hybrid_prefix.h"
#include "hybrid_suffix.h"
#include "hybrid_profiler.h"
#include "npu_invoke.h"

#include "test_image_rgb888.h"

#ifndef PRINTF
#define PRINTF printf
#endif

#if defined(__GNUC__)
#define ALIGN_16 __attribute__((aligned(16)))
#else
#define ALIGN_16
#endif

#ifndef BENCH_WARMUP_RUNS
#define BENCH_WARMUP_RUNS 1
#endif

#ifndef BENCH_RUNS
#define BENCH_RUNS 100
#endif

#ifndef TEST_IMAGE_RGB888_SIZE
#define TEST_IMAGE_RGB888_SIZE (128 * 160 * 3)
#endif

#define REPORT_INPUT_H       128
#define REPORT_INPUT_W       160
#define REPORT_INPUT_C       3

#define REPORT_PREFIX_IN_H   52
#define REPORT_PREFIX_IN_W   60
#define REPORT_PREFIX_IN_C   3

#define REPORT_PREFIX_OUT_H  13
#define REPORT_PREFIX_OUT_W  15
#define REPORT_PREFIX_OUT_C  36

#define REPORT_S21_H         32
#define REPORT_S21_W         40
#define REPORT_S21_C         36

#define REPORT_OUT_H         16
#define REPORT_OUT_W         20
#define REPORT_OUT_C         8

static int8_t g_s21[S21_BYTES] ALIGN_16;
static int8_t g_output_det[DET_OUT_BYTES] ALIGN_16;

static int run_full_pipeline_once(void)
{
    int ret = hybrid_prefix_run_image_to_s21(test_image_rgb888, g_s21);
    if (ret != 0)
    {
        PRINTF("[MAIN][ERR] prefix failed ret=%d\r\n", ret);
        return ret;
    }

    ret = hybrid_suffix_run_inplace(g_s21, g_output_det);
    if (ret != 0)
    {
        PRINTF("[MAIN][ERR] suffix failed ret=%d\r\n", ret);
        return ret;
    }

    return 0;
}

static uint32_t fps_x100_from_us(uint32_t avg_us)
{
    if (avg_us == 0)
    {
        return 0;
    }

    return (uint32_t)(100000000ull / (uint64_t)avg_us);
}

static void print_time_ms(const char *name, uint32_t us)
{
    PRINTF("[REPORT][PERF] %-28s : %u us = %u.%03u ms\r\n",
           name,
           (unsigned)us,
           (unsigned)(us / 1000),
           (unsigned)(us % 1000));
}

static void print_fps(const char *name, uint32_t avg_us)
{
    uint32_t fps_x100 = fps_x100_from_us(avg_us);

    PRINTF("[REPORT][PERF] %-28s : %u.%02u\r\n",
           name,
           (unsigned)(fps_x100 / 100),
           (unsigned)(fps_x100 % 100));
}

static void print_final_report(uint32_t full_total_us,
                               uint32_t full_min_us,
                               uint32_t full_max_us,
                               uint32_t runs)
{
    const uint32_t full_avg_us = full_total_us / runs;

    const uint32_t npu_invoke_avg_us =
        profiler_get_npu_invoke_us() / runs;

    const uint32_t cpu_add_avg_us =
        profiler_get_cpu_add_us() / runs;

    /*
     * CPU total = all non-NPU-invoke time.
     * Includes CPU ADD + TFLM wrapper + AllocateTensors + memcpy +
     * prefix fill/stitch + loop overhead.
     */
    uint32_t cpu_total_avg_us = 0;
    if (full_avg_us > npu_invoke_avg_us)
    {
        cpu_total_avg_us = full_avg_us - npu_invoke_avg_us;
    }

    /*
     * CPU/TFLM overhead excludes CPU ADD to avoid double counting.
     */
    uint32_t cpu_tflm_overhead_avg_us = 0;
    if (cpu_total_avg_us > cpu_add_avg_us)
    {
        cpu_tflm_overhead_avg_us = cpu_total_avg_us - cpu_add_avg_us;
    }

    const uint32_t npu_arena_size = npu_get_arena_size();
    const uint32_t npu_arena_max_used = npu_get_arena_max_used();
    const uint32_t tmp_buffer_bytes = hybrid_suffix_get_tmp72_size();

    const uint32_t external_buffer_total =
        S21_BYTES + tmp_buffer_bytes + DET_OUT_BYTES;

    const uint32_t work_arena_bytes =
        npu_arena_size + external_buffer_total;

    PRINTF("\r\n");
    PRINTF("====================================================\r\n");
    PRINTF("FINAL PERFORMANCE REPORT - IMAGE BENCHMARK\r\n");
    PRINTF("====================================================\r\n");

    PRINTF("[REPORT][CONFIG] Board                  : FRDM-MCXN947\r\n");
    PRINTF("[REPORT][CONFIG] Core/NPU clock          : %u Hz\r\n",
           (unsigned)profiler_get_clock_hz());
    PRINTF("[REPORT][CONFIG] Input image             : test_image_rgb888.h\r\n");
    PRINTF("[REPORT][CONFIG] Input shape             : [%d,%d,%d], RGB888\r\n",
           REPORT_INPUT_H, REPORT_INPUT_W, REPORT_INPUT_C);
    PRINTF("[REPORT][CONFIG] Prefix input            : [%d,%d,%d]\r\n",
           REPORT_PREFIX_IN_H, REPORT_PREFIX_IN_W, REPORT_PREFIX_IN_C);
    PRINTF("[REPORT][CONFIG] Prefix output           : [%d,%d,%d]\r\n",
           REPORT_PREFIX_OUT_H, REPORT_PREFIX_OUT_W, REPORT_PREFIX_OUT_C);
    PRINTF("[REPORT][CONFIG] S21                     : [%d,%d,%d], %u B\r\n",
           REPORT_S21_H, REPORT_S21_W, REPORT_S21_C,
           (unsigned)S21_BYTES);
    PRINTF("[REPORT][CONFIG] Output det              : [%d,%d,%d], %u B\r\n",
           REPORT_OUT_H, REPORT_OUT_W, REPORT_OUT_C,
           (unsigned)DET_OUT_BYTES);

    PRINTF("[REPORT][RAM] WORK_ARENA_BYTES           : %u B\r\n",
           (unsigned)work_arena_bytes);
    PRINTF("[REPORT][RAM] G00_SLICE_BYTES            : %u B\r\n",
           (unsigned)npu_arena_size);
    PRINTF("[REPORT][RAM] PREFIX_SLICE_BYTES         : %u B\r\n",
           (unsigned)TEST_IMAGE_RGB888_SIZE);
    PRINTF("[REPORT][RAM] TMP_BUFFER_BYTES           : %u B\r\n",
           (unsigned)tmp_buffer_bytes);
    PRINTF("[REPORT][RAM] NPU_ARENA_MAX_USED          : %u B\r\n",
           (unsigned)npu_arena_max_used);
    PRINTF("[REPORT][RAM] EXTERNAL_BUFFER_TOTAL       : %u B\r\n",
           (unsigned)external_buffer_total);

    PRINTF("[REPORT][RUN] Warmup runs                : %u\r\n",
           (unsigned)BENCH_WARMUP_RUNS);
    PRINTF("[REPORT][RUN] Measured runs              : %u\r\n",
           (unsigned)runs);

    PRINTF("---------------- PERFORMANCE ----------------\r\n");

    print_time_ms("Full pipeline avg", full_avg_us);
    PRINTF("[REPORT][PERF] Full pipeline min          : %u us\r\n",
           (unsigned)full_min_us);
    PRINTF("[REPORT][PERF] Full pipeline max          : %u us\r\n",
           (unsigned)full_max_us);
    print_fps("Full pipeline FPS", full_avg_us);

    print_time_ms("NPU invoke-only avg", npu_invoke_avg_us);
    print_fps("NPU invoke-only FPS", npu_invoke_avg_us);

    print_time_ms("CPU total avg", cpu_total_avg_us);
    print_fps("CPU total FPS", cpu_total_avg_us);

    print_time_ms("CPU ADD avg", cpu_add_avg_us);
    print_fps("CPU ADD FPS", cpu_add_avg_us);

    print_time_ms("CPU/TFLM overhead avg", cpu_tflm_overhead_avg_us);
    print_fps("CPU/TFLM overhead FPS", cpu_tflm_overhead_avg_us);

    PRINTF("---------------- EXECUTION ----------------\r\n");
    PRINTF("[REPORT][RUN] NPU calls/frame             : %u\r\n",
           (unsigned)(profiler_get_npu_count() / runs));
    PRINTF("[REPORT][RUN] CPU ADD/frame               : %u\r\n",
           (unsigned)(profiler_get_cpu_add_count() / runs));
    PRINTF("[REPORT][RUN] NPU max arena model         : %s\r\n",
           npu_get_arena_max_model());

    PRINTF("====================================================\r\n");
}

int main(void)
{
    BOARD_InitBootPins();
    BOARD_InitBootClocks();
    BOARD_InitDebugConsole();

    profiler_init();

    int ret = hybrid_suffix_init();
    if (ret != 0)
    {
        PRINTF("[MAIN][ERR] hybrid_suffix_init failed ret=%d\r\n", ret);
        while (1) {}
    }

    for (int i = 0; i < BENCH_WARMUP_RUNS; ++i)
    {
        ret = run_full_pipeline_once();
        if (ret != 0)
        {
            PRINTF("[MAIN][ERR] warmup failed ret=%d run=%d\r\n", ret, i);
            while (1) {}
        }
    }

    profiler_reset();
    npu_reset_arena_max_used();

    uint32_t full_total_us = 0;
    uint32_t full_min_us = 0xFFFFFFFFu;
    uint32_t full_max_us = 0;

    for (int i = 0; i < BENCH_RUNS; ++i)
    {
        uint32_t t0 = profiler_now_cycles();

        ret = run_full_pipeline_once();

        uint32_t t1 = profiler_now_cycles();

        if (ret != 0)
        {
            PRINTF("[MAIN][ERR] run failed ret=%d run=%d\r\n", ret, i);
            while (1) {}
        }

        uint32_t frame_us = profiler_cycles_to_us(t1 - t0);

        full_total_us += frame_us;

        if (frame_us < full_min_us)
        {
            full_min_us = frame_us;
        }

        if (frame_us > full_max_us)
        {
            full_max_us = frame_us;
        }
    }

    print_final_report(full_total_us,
                       full_min_us,
                       full_max_us,
                       BENCH_RUNS);

    PRINTF("[MAIN][OK] IMAGE BENCHMARK DONE\r\n");

    while (1) {}
}
