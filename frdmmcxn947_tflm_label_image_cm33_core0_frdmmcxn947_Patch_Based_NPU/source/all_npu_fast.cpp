#include "all_npu_fast.h"

#include <stdint.h>
#include <string.h>
#include <new>

#include "fsl_debug_console.h"
#include "fsl_common.h"
#include "cmsis_compiler.h"
#include "core_cm33.h"

#include "hybrid_config.h"
#include "npu_model_registry.h"
#include "test_image_rgb888.h"

#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/micro/kernels/neutron/neutron.h"

/*
 * Keep this 0 for benchmark.
 * If set to 1, UART log will reduce measured FPS.
 */
#undef FAST_LOG_EACH_MODEL
#define FAST_LOG_EACH_MODEL 0

/*
 * 0 = fastest benchmark.
 * 1 = safer debug if AllocateTensors/Invoke behaves unexpectedly.
 */
#define CLEAR_ARENA_BEFORE_ALLOC 0

__ALIGNED(16) static uint8_t g_work_arena[WORK_ARENA_BYTES];
__ALIGNED(16) static int8_t g_tmp[TMP_BUFFER_BYTES];

typedef struct
{
    int8_t *data;
    int32_t n;
    int32_t capacity;
} tensor_fast_t;

typedef struct
{
    int img_y0;
    int img_x0;

    int crop_y0;
    int crop_x0;

    int valid_h;
    int valid_w;

    int dst_y0;
    int dst_x0;
} patch_tile_t;

static const patch_tile_t kPatchTable[16] = {
    { -10, -10, 2, 2, 8, 10,  0,  0 },
    { -10,  30, 2, 2, 8, 10,  0, 10 },
    { -10,  70, 2, 2, 8, 10,  0, 20 },
    { -10, 110, 2, 2, 8, 10,  0, 30 },

    {  22, -10, 2, 2, 8, 10,  8,  0 },
    {  22,  30, 2, 2, 8, 10,  8, 10 },
    {  22,  70, 2, 2, 8, 10,  8, 20 },
    {  22, 110, 2, 2, 8, 10,  8, 30 },

    {  54, -10, 2, 2, 8, 10, 16,  0 },
    {  54,  30, 2, 2, 8, 10, 16, 10 },
    {  54,  70, 2, 2, 8, 10, 16, 20 },
    {  54, 110, 2, 2, 8, 10, 16, 30 },

    {  86, -10, 2, 2, 8, 10, 24,  0 },
    {  86,  30, 2, 2, 8, 10, 24, 10 },
    {  86,  70, 2, 2, 8, 10, 24, 20 },
    {  86, 110, 2, 2, 8, 10, 24, 30 },
};

/* ============================================================
 * Benchmark structs
 * ============================================================ */

typedef enum
{
    PERF_NONE = 0,
    PERF_MODEL01 = 1,
    PERF_SUFFIX = 2
} perf_bucket_t;

typedef struct
{
    uint32_t total_cycles;

    uint32_t prefix_g00_cycles;
    uint32_t prefix_alloc_cycles;
    uint32_t prefix_extract_cycles;
    uint32_t prefix_invoke_cycles;
    uint32_t prefix_stitch_cycles;

    uint32_t g00_alloc_cycles;
    uint32_t g00_invoke_cycles;
    uint32_t g00_copy_cycles;

    uint32_t model01_total_cycles;
    uint32_t model01_alloc_cycles;
    uint32_t model01_invoke_cycles;
    uint32_t model01_copy_cycles;

    uint32_t suffix_total_cycles;
    uint32_t suffix_alloc_cycles;
    uint32_t suffix_invoke_cycles;
    uint32_t suffix_copy_cycles;
} bench_run_t;

typedef struct
{
    uint32_t runs;

    uint64_t total_cycles;

    uint64_t prefix_g00_cycles;
    uint64_t prefix_alloc_cycles;
    uint64_t prefix_extract_cycles;
    uint64_t prefix_invoke_cycles;
    uint64_t prefix_stitch_cycles;

    uint64_t g00_alloc_cycles;
    uint64_t g00_invoke_cycles;
    uint64_t g00_copy_cycles;

    uint64_t model01_total_cycles;
    uint64_t model01_alloc_cycles;
    uint64_t model01_invoke_cycles;
    uint64_t model01_copy_cycles;

    uint64_t suffix_total_cycles;
    uint64_t suffix_alloc_cycles;
    uint64_t suffix_invoke_cycles;
    uint64_t suffix_copy_cycles;

    uint32_t total_min_cycles;
    uint32_t total_max_cycles;
} bench_acc_t;

static bench_run_t g_run;
static bench_acc_t g_acc;

/* ============================================================
 * Benchmark timer helpers
 * ============================================================ */

static void bench_timer_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

#if defined(DWT_LAR)
    DWT->LAR = 0xC5ACCE55;
#endif

    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

static inline uint32_t bench_cycles_now(void)
{
    return DWT->CYCCNT;
}

static uint32_t cycles_to_us_u32(uint32_t cycles)
{
    uint32_t hz = SystemCoreClock;

    if (hz == 0)
    {
        hz = 150000000u;
    }

    uint32_t cycles_per_us = hz / 1000000u;

    if (cycles_per_us == 0)
    {
        cycles_per_us = 150u;
    }

    return cycles / cycles_per_us;
}

static uint32_t cycles_to_us_u64(uint64_t cycles)
{
    uint32_t hz = SystemCoreClock;

    if (hz == 0)
    {
        hz = 150000000u;
    }

    uint32_t cycles_per_us = hz / 1000000u;

    if (cycles_per_us == 0)
    {
        cycles_per_us = 150u;
    }

    return (uint32_t)(cycles / cycles_per_us);
}

static void bench_reset_run(void)
{
    memset(&g_run, 0, sizeof(g_run));
}

static void bench_reset_acc(void)
{
    memset(&g_acc, 0, sizeof(g_acc));
    g_acc.total_min_cycles = 0xFFFFFFFFu;
    g_acc.total_max_cycles = 0u;
}

static void bench_accumulate_run(void)
{
    g_acc.runs++;

    g_acc.total_cycles += g_run.total_cycles;

    g_acc.prefix_g00_cycles += g_run.prefix_g00_cycles;
    g_acc.prefix_alloc_cycles += g_run.prefix_alloc_cycles;
    g_acc.prefix_extract_cycles += g_run.prefix_extract_cycles;
    g_acc.prefix_invoke_cycles += g_run.prefix_invoke_cycles;
    g_acc.prefix_stitch_cycles += g_run.prefix_stitch_cycles;

    g_acc.g00_alloc_cycles += g_run.g00_alloc_cycles;
    g_acc.g00_invoke_cycles += g_run.g00_invoke_cycles;
    g_acc.g00_copy_cycles += g_run.g00_copy_cycles;

    g_acc.model01_total_cycles += g_run.model01_total_cycles;
    g_acc.model01_alloc_cycles += g_run.model01_alloc_cycles;
    g_acc.model01_invoke_cycles += g_run.model01_invoke_cycles;
    g_acc.model01_copy_cycles += g_run.model01_copy_cycles;

    g_acc.suffix_total_cycles += g_run.suffix_total_cycles;
    g_acc.suffix_alloc_cycles += g_run.suffix_alloc_cycles;
    g_acc.suffix_invoke_cycles += g_run.suffix_invoke_cycles;
    g_acc.suffix_copy_cycles += g_run.suffix_copy_cycles;

    if (g_run.total_cycles < g_acc.total_min_cycles)
    {
        g_acc.total_min_cycles = g_run.total_cycles;
    }

    if (g_run.total_cycles > g_acc.total_max_cycles)
    {
        g_acc.total_max_cycles = g_run.total_cycles;
    }
}

static void perf_add_alloc(perf_bucket_t bucket, uint32_t delta)
{
    if (bucket == PERF_MODEL01)
    {
        g_run.model01_alloc_cycles += delta;
    }
    else if (bucket == PERF_SUFFIX)
    {
        g_run.suffix_alloc_cycles += delta;
    }
}

static void perf_add_invoke(perf_bucket_t bucket, uint32_t delta)
{
    if (bucket == PERF_MODEL01)
    {
        g_run.model01_invoke_cycles += delta;
    }
    else if (bucket == PERF_SUFFIX)
    {
        g_run.suffix_invoke_cycles += delta;
    }
}

static void perf_add_copy(perf_bucket_t bucket, uint32_t delta)
{
    if (bucket == PERF_MODEL01)
    {
        g_run.model01_copy_cycles += delta;
    }
    else if (bucket == PERF_SUFFIX)
    {
        g_run.suffix_copy_cycles += delta;
    }
}

/* ============================================================
 * Final report
 * ============================================================ */

static void print_ms_from_us(uint32_t us)
{
    PRINTF("%u.%03u", (unsigned)(us / 1000u), (unsigned)(us % 1000u));
}

static void print_fps_x100(uint32_t fps_x100)
{
    PRINTF("%u.%02u", (unsigned)(fps_x100 / 100u), (unsigned)(fps_x100 % 100u));
}

static void bench_print_final_report(void)
{
    if (g_acc.runs == 0)
    {
        PRINTF("[REPORT][ERR] No benchmark runs\r\n");
        return;
    }

    uint64_t r = g_acc.runs;

    uint32_t avg_total_us = cycles_to_us_u64(g_acc.total_cycles / r);
    uint32_t min_total_us = cycles_to_us_u32(g_acc.total_min_cycles);
    uint32_t max_total_us = cycles_to_us_u32(g_acc.total_max_cycles);

    uint32_t avg_prefix_invoke_us = cycles_to_us_u64(g_acc.prefix_invoke_cycles / r);
    uint32_t avg_g00_invoke_us = cycles_to_us_u64(g_acc.g00_invoke_cycles / r);
    uint32_t avg_model01_invoke_us = cycles_to_us_u64(g_acc.model01_invoke_cycles / r);
    uint32_t avg_suffix_invoke_us = cycles_to_us_u64(g_acc.suffix_invoke_cycles / r);

    uint32_t avg_npu_us =
        avg_prefix_invoke_us +
        avg_g00_invoke_us +
        avg_model01_invoke_us +
        avg_suffix_invoke_us;

    uint32_t avg_cpu_overhead_us = 0;

    if (avg_total_us > avg_npu_us)
    {
        avg_cpu_overhead_us = avg_total_us - avg_npu_us;
    }

    uint32_t full_fps_x100 = 0;
    uint32_t npu_fps_x100 = 0;

    if (avg_total_us > 0)
    {
        full_fps_x100 = 100000000u / avg_total_us;
    }

    if (avg_npu_us > 0)
    {
        npu_fps_x100 = 100000000u / avg_npu_us;
    }

    PRINTF("\r\n");
    PRINTF("====================================================\r\n");
    PRINTF("FINAL PERFORMANCE REPORT - IMAGE BENCHMARK\r\n");
    PRINTF("====================================================\r\n");

    PRINTF("[REPORT][CONFIG] Board                  : FRDM-MCXN947\r\n");

    PRINTF("[REPORT][CONFIG] Core/NPU clock          : ");
    PRINTF("%u", (unsigned)SystemCoreClock);
    PRINTF(" Hz\r\n");

    PRINTF("[REPORT][CONFIG] Input image             : test_image_rgb888.h\r\n");
    PRINTF("[REPORT][CONFIG] Input shape             : [128,160,3], RGB888\r\n");
    PRINTF("[REPORT][CONFIG] Prefix input            : [52,60,3]\r\n");
    PRINTF("[REPORT][CONFIG] Prefix output           : [13,15,36]\r\n");
    PRINTF("[REPORT][CONFIG] S21                     : [32,40,36], 46080 B\r\n");
    PRINTF("[REPORT][CONFIG] Output det              : [16,20,8], 2560 B\r\n");

    PRINTF("[REPORT][RAM] WORK_ARENA_BYTES           : ");
    PRINTF("%u", (unsigned)WORK_ARENA_BYTES);
    PRINTF(" B\r\n");

    PRINTF("[REPORT][RAM] G00_SLICE_BYTES            : ");
    PRINTF("%u", (unsigned)G00_SLICE_BYTES);
    PRINTF(" B\r\n");

    PRINTF("[REPORT][RAM] PREFIX_SLICE_BYTES         : ");
    PRINTF("%u", (unsigned)PREFIX_SLICE_BYTES);
    PRINTF(" B\r\n");

    PRINTF("[REPORT][RAM] TMP_BUFFER_BYTES           : ");
    PRINTF("%u", (unsigned)TMP_BUFFER_BYTES);
    PRINTF(" B\r\n");

    PRINTF("[REPORT][RUN] Warmup runs                : ");
    PRINTF("%d\r\n", BENCH_WARMUP_RUNS);

    PRINTF("[REPORT][RUN] Measured runs              : ");
    PRINTF("%u\r\n", (unsigned)g_acc.runs);

    PRINTF("---------------- PERFORMANCE ----------------\r\n");

    PRINTF("[REPORT][PERF] Full pipeline avg          : ");
    PRINTF("%u us = ", (unsigned)avg_total_us);
    print_ms_from_us(avg_total_us);
    PRINTF(" ms\r\n");

    PRINTF("[REPORT][PERF] Full pipeline min          : ");
    PRINTF("%u us\r\n", (unsigned)min_total_us);

    PRINTF("[REPORT][PERF] Full pipeline max          : ");
    PRINTF("%u us\r\n", (unsigned)max_total_us);

    PRINTF("[REPORT][PERF] Full pipeline FPS          : ");
    print_fps_x100(full_fps_x100);
    PRINTF("\r\n");

    PRINTF("[REPORT][PERF] NPU invoke-only avg        : ");
    PRINTF("%u us = ", (unsigned)avg_npu_us);
    print_ms_from_us(avg_npu_us);
    PRINTF(" ms\r\n");

    PRINTF("[REPORT][PERF] NPU invoke-only FPS        : ");
    print_fps_x100(npu_fps_x100);
    PRINTF("\r\n");

    PRINTF("[REPORT][PERF] CPU/TFLM overhead avg      : ");
    PRINTF("%u us = ", (unsigned)avg_cpu_overhead_us);
    print_ms_from_us(avg_cpu_overhead_us);
    PRINTF(" ms\r\n");

    PRINTF("====================================================\r\n");
}

/* ============================================================
 * Arena helpers
 * ============================================================ */

static uint8_t *get_g00_arena(void)
{
    return g_work_arena;
}

static int32_t get_g00_arena_size(void)
{
    return G00_SLICE_BYTES;
}

static uint8_t *get_prefix_arena(void)
{
    return g_work_arena + G00_SLICE_BYTES;
}

static int32_t get_prefix_arena_size(void)
{
    return WORK_ARENA_BYTES - G00_SLICE_BYTES;
}

static uint8_t *get_full_suffix_arena(void)
{
    return g_work_arena;
}

static int32_t get_full_suffix_arena_size(void)
{
    return WORK_ARENA_BYTES;
}

/* ============================================================
 * TFLM resolver
 * ============================================================ */

static tflite::MicroMutableOpResolver<1> *get_resolver(void)
{
    static tflite::MicroMutableOpResolver<1> resolver;
    static bool inited = false;

    if (!inited)
    {
        resolver.AddCustom(
            tflite::GetString_NEUTRON_GRAPH(),
            tflite::Register_NEUTRON_GRAPH());

        inited = true;
    }

    return &resolver;
}

/* ============================================================
 * Patch extraction / stitching
 * ============================================================ */

static void extract_patch_from_test_image(
    const patch_tile_t *tile,
    int8_t *patch_input)
{
    const int row_bytes = PREFIX_IN_W * PREFIX_IN_C;

    for (int py = 0; py < PREFIX_IN_H; ++py)
    {
        const int iy = tile->img_y0 + py;
        int8_t *dst_row = &patch_input[py * row_bytes];

        if ((iy < 0) || (iy >= TEST_IMAGE_H))
        {
            memset(dst_row, (int8_t)PREFIX_IN_ZP, row_bytes);
            continue;
        }

        int src_x0 = tile->img_x0;
        int dst_x0 = 0;
        int copy_w = PREFIX_IN_W;

        if (src_x0 < 0)
        {
            dst_x0 = -src_x0;
            copy_w -= dst_x0;
            src_x0 = 0;

            memset(dst_row, (int8_t)PREFIX_IN_ZP, dst_x0 * PREFIX_IN_C);
        }

        if ((src_x0 + copy_w) > TEST_IMAGE_W)
        {
            int valid_w = TEST_IMAGE_W - src_x0;

            if (valid_w < 0)
            {
                valid_w = 0;
            }

            int right_pad_x0 = dst_x0 + valid_w;
            copy_w = valid_w;

            if (right_pad_x0 < PREFIX_IN_W)
            {
                memset(&dst_row[right_pad_x0 * PREFIX_IN_C],
                       (int8_t)PREFIX_IN_ZP,
                       (PREFIX_IN_W - right_pad_x0) * PREFIX_IN_C);
            }
        }

        if (copy_w > 0)
        {
            const uint8_t *src =
                &test_image_rgb888[(iy * TEST_IMAGE_W + src_x0) * TEST_IMAGE_C];

            int8_t *dst =
                &dst_row[dst_x0 * PREFIX_IN_C];

            memcpy(dst, src, copy_w * PREFIX_IN_C);
        }
    }
}

static void stitch_prefix_output_to_s21(
    const patch_tile_t *tile,
    const int8_t *prefix_output,
    int8_t *s21_dst)
{
    const int src_row_bytes = PREFIX_OUT_W * PREFIX_OUT_C;
    const int dst_row_bytes = S21_W * S21_C;
    const int copy_bytes = tile->valid_w * S21_C;

    for (int vy = 0; vy < tile->valid_h; ++vy)
    {
        int src_y = tile->crop_y0 + vy;
        int dst_y = tile->dst_y0 + vy;

        const int8_t *src =
            &prefix_output[src_y * src_row_bytes +
                           tile->crop_x0 * PREFIX_OUT_C];

        int8_t *dst =
            &s21_dst[dst_y * dst_row_bytes +
                     tile->dst_x0 * S21_C];

        memcpy(dst, src, copy_bytes);
    }
}

/* ============================================================
 * Generic invoke helpers
 * ============================================================ */

static bool invoke_1_with_arena(
    const npu_model_desc_t *desc,
    tensor_fast_t *src,
    tensor_fast_t *dst,
    uint8_t *arena,
    int32_t arena_size,
    perf_bucket_t bucket)
{
#if FAST_LOG_EACH_MODEL
    PRINTF("[NPU1] ");
    PRINTF("%s", desc->name);
    PRINTF(" ... ");
#endif

#if CLEAR_ARENA_BEFORE_ALLOC
    memset(arena, 0, arena_size);
#endif

    const tflite::Model *model = tflite::GetModel(desc->data);
    tflite::MicroMutableOpResolver<1> *resolver = get_resolver();

    alignas(tflite::MicroInterpreter)
    static uint8_t interpreter_buf[sizeof(tflite::MicroInterpreter)];

    tflite::MicroInterpreter *interpreter =
        new (interpreter_buf) tflite::MicroInterpreter(
            model,
            *resolver,
            arena,
            arena_size);

    uint32_t t_alloc0 = bench_cycles_now();

    if (interpreter->AllocateTensors() != kTfLiteOk)
    {
        PRINTF("AllocateTensors FAIL at ");
        PRINTF("%s", desc->name);
        PRINTF(" arena=");
        PRINTF("%d\r\n", arena_size);
        return false;
    }

    uint32_t t_alloc1 = bench_cycles_now();
    perf_add_alloc(bucket, t_alloc1 - t_alloc0);

    TfLiteTensor *input = interpreter->input(0);
    TfLiteTensor *output = interpreter->output(0);

    if ((int32_t)input->bytes > src->n)
    {
        PRINTF("input too large at ");
        PRINTF("%s\r\n", desc->name);
        PRINTF(" input bytes=");
        PRINTF("%d", (int)input->bytes);
        PRINTF(" src n=");
        PRINTF("%d\r\n", (int)src->n);
        return false;
    }

    if ((int32_t)output->bytes > dst->capacity)
    {
        PRINTF("output too large at ");
        PRINTF("%s\r\n", desc->name);
        PRINTF(" output bytes=");
        PRINTF("%d", (int)output->bytes);
        PRINTF(" dst cap=");
        PRINTF("%d\r\n", (int)dst->capacity);
        return false;
    }

    uint32_t t_copy0 = bench_cycles_now();

    memcpy(input->data.int8, src->data, input->bytes);

    uint32_t t_copy1 = bench_cycles_now();
    perf_add_copy(bucket, t_copy1 - t_copy0);

    uint32_t t_invoke0 = bench_cycles_now();

    if (interpreter->Invoke() != kTfLiteOk)
    {
        PRINTF("Invoke FAIL at ");
        PRINTF("%s\r\n", desc->name);
        return false;
    }

    uint32_t t_invoke1 = bench_cycles_now();
    perf_add_invoke(bucket, t_invoke1 - t_invoke0);

    t_copy0 = bench_cycles_now();

    memcpy(dst->data, output->data.int8, output->bytes);

    t_copy1 = bench_cycles_now();
    perf_add_copy(bucket, t_copy1 - t_copy0);

    dst->n = dst->capacity;

#if FAST_LOG_EACH_MODEL
    PRINTF("OK out=");
    PRINTF("%d\r\n", (int)output->bytes);
#endif

    return true;
}

static bool invoke_2_with_arena(
    const npu_model_desc_t *desc,
    tensor_fast_t *src0,
    tensor_fast_t *src1,
    tensor_fast_t *dst,
    uint8_t *arena,
    int32_t arena_size,
    perf_bucket_t bucket)
{
#if FAST_LOG_EACH_MODEL
    PRINTF("[NPU2] ");
    PRINTF("%s", desc->name);
    PRINTF(" ... ");
#endif

#if CLEAR_ARENA_BEFORE_ALLOC
    memset(arena, 0, arena_size);
#endif

    const tflite::Model *model = tflite::GetModel(desc->data);
    tflite::MicroMutableOpResolver<1> *resolver = get_resolver();

    alignas(tflite::MicroInterpreter)
    static uint8_t interpreter_buf[sizeof(tflite::MicroInterpreter)];

    tflite::MicroInterpreter *interpreter =
        new (interpreter_buf) tflite::MicroInterpreter(
            model,
            *resolver,
            arena,
            arena_size);

    uint32_t t_alloc0 = bench_cycles_now();

    if (interpreter->AllocateTensors() != kTfLiteOk)
    {
        PRINTF("AllocateTensors FAIL at ");
        PRINTF("%s", desc->name);
        PRINTF(" arena=");
        PRINTF("%d\r\n", arena_size);
        return false;
    }

    uint32_t t_alloc1 = bench_cycles_now();
    perf_add_alloc(bucket, t_alloc1 - t_alloc0);

    TfLiteTensor *input0 = interpreter->input(0);
    TfLiteTensor *input1 = interpreter->input(1);
    TfLiteTensor *output = interpreter->output(0);

    if ((int32_t)input0->bytes > src0->n)
    {
        PRINTF("input0 too large at ");
        PRINTF("%s\r\n", desc->name);
        return false;
    }

    if ((int32_t)input1->bytes > src1->n)
    {
        PRINTF("input1 too large at ");
        PRINTF("%s\r\n", desc->name);
        return false;
    }

    if ((int32_t)output->bytes > dst->capacity)
    {
        PRINTF("output too large at ");
        PRINTF("%s\r\n", desc->name);
        return false;
    }

    uint32_t t_copy0 = bench_cycles_now();

    memcpy(input0->data.int8, src0->data, input0->bytes);
    memcpy(input1->data.int8, src1->data, input1->bytes);

    uint32_t t_copy1 = bench_cycles_now();
    perf_add_copy(bucket, t_copy1 - t_copy0);

    uint32_t t_invoke0 = bench_cycles_now();

    if (interpreter->Invoke() != kTfLiteOk)
    {
        PRINTF("Invoke FAIL at ");
        PRINTF("%s\r\n", desc->name);
        return false;
    }

    uint32_t t_invoke1 = bench_cycles_now();
    perf_add_invoke(bucket, t_invoke1 - t_invoke0);

    t_copy0 = bench_cycles_now();

    memcpy(dst->data, output->data.int8, output->bytes);

    t_copy1 = bench_cycles_now();
    perf_add_copy(bucket, t_copy1 - t_copy0);

    dst->n = dst->capacity;

#if FAST_LOG_EACH_MODEL
    PRINTF("OK out=");
    PRINTF("%d\r\n", (int)output->bytes);
#endif

    return true;
}

/* ============================================================
 * Prefix 4x4 directly into G00 input tensor
 * ============================================================ */

static bool run_prefix4x4_into_g00_then_invoke(
    tensor_fast_t *tmp_out,
    tensor_fast_t *s21_real_out)
{
    if (WORK_ARENA_BYTES <= G00_SLICE_BYTES)
    {
        PRINTF("[ERR] WORK_ARENA_BYTES must be larger than G00_SLICE_BYTES\r\n");
        return false;
    }

    uint8_t *g00_arena = get_g00_arena();
    int32_t g00_arena_size = get_g00_arena_size();

#if CLEAR_ARENA_BEFORE_ALLOC
    memset(g00_arena, 0, g00_arena_size);
#endif

    const npu_model_desc_t *g00_desc = &g_all_npu_suffix_models[0];
    const tflite::Model *g00_model = tflite::GetModel(g00_desc->data);
    tflite::MicroMutableOpResolver<1> *resolver = get_resolver();

    alignas(tflite::MicroInterpreter)
    static uint8_t g00_interpreter_buf[sizeof(tflite::MicroInterpreter)];

    tflite::MicroInterpreter *g00_interpreter =
        new (g00_interpreter_buf) tflite::MicroInterpreter(
            g00_model,
            *resolver,
            g00_arena,
            g00_arena_size);

    uint32_t t_g00_alloc0 = bench_cycles_now();

    if (g00_interpreter->AllocateTensors() != kTfLiteOk)
    {
        PRINTF("[G00] AllocateTensors FAIL. arena=");
        PRINTF("%d\r\n", g00_arena_size);
        return false;
    }

    uint32_t t_g00_alloc1 = bench_cycles_now();
    g_run.g00_alloc_cycles += (t_g00_alloc1 - t_g00_alloc0);

    TfLiteTensor *g00_input = g00_interpreter->input(0);
    TfLiteTensor *g00_output = g00_interpreter->output(0);

    if ((int32_t)g00_input->bytes != S21_BYTES)
    {
        PRINTF("[G00] input bytes mismatch. got=");
        PRINTF("%d", (int)g00_input->bytes);
        PRINTF(" expected=");
        PRINTF("%d\r\n", S21_BYTES);
        return false;
    }

    if ((int32_t)g00_output->bytes > tmp_out->capacity)
    {
        PRINTF("[G00] output too large for tmp. out=");
        PRINTF("%d", (int)g00_output->bytes);
        PRINTF(" tmp cap=");
        PRINTF("%d\r\n", (int)tmp_out->capacity);
        return false;
    }

    int8_t *s21_dst = g00_input->data.int8;

    if (s21_real_out != nullptr)
    {
        s21_real_out->data = s21_dst;
        s21_real_out->n = S21_BYTES;
        s21_real_out->capacity = S21_BYTES;
    }

    uint8_t *prefix_arena = get_prefix_arena();
    int32_t prefix_arena_size = get_prefix_arena_size();

#if CLEAR_ARENA_BEFORE_ALLOC
    memset(prefix_arena, 0, prefix_arena_size);
#endif

    const tflite::Model *prefix_model =
        tflite::GetModel(g_prefix_patch_model.data);

    alignas(tflite::MicroInterpreter)
    static uint8_t prefix_interpreter_buf[sizeof(tflite::MicroInterpreter)];

    tflite::MicroInterpreter *prefix_interpreter =
        new (prefix_interpreter_buf) tflite::MicroInterpreter(
            prefix_model,
            *resolver,
            prefix_arena,
            prefix_arena_size);

    uint32_t t_prefix_alloc0 = bench_cycles_now();

    if (prefix_interpreter->AllocateTensors() != kTfLiteOk)
    {
        PRINTF("[PREFIX] AllocateTensors FAIL arena=");
        PRINTF("%d\r\n", prefix_arena_size);
        return false;
    }

    uint32_t t_prefix_alloc1 = bench_cycles_now();
    g_run.prefix_alloc_cycles += (t_prefix_alloc1 - t_prefix_alloc0);

    TfLiteTensor *prefix_input = prefix_interpreter->input(0);
    TfLiteTensor *prefix_output = prefix_interpreter->output(0);

    if ((int32_t)prefix_input->bytes != PREFIX_IN_BYTES)
    {
        PRINTF("[PREFIX] input bytes mismatch. got=");
        PRINTF("%d", (int)prefix_input->bytes);
        PRINTF(" expected=");
        PRINTF("%d\r\n", PREFIX_IN_BYTES);
        return false;
    }

    if ((int32_t)prefix_output->bytes != PREFIX_OUT_BYTES)
    {
        PRINTF("[PREFIX] output bytes mismatch. got=");
        PRINTF("%d", (int)prefix_output->bytes);
        PRINTF(" expected=");
        PRINTF("%d\r\n", PREFIX_OUT_BYTES);
        return false;
    }

    for (int tile = 0; tile < 16; ++tile)
    {
        uint32_t t_extract0 = bench_cycles_now();

        extract_patch_from_test_image(
            &kPatchTable[tile],
            prefix_input->data.int8);

        uint32_t t_extract1 = bench_cycles_now();
        g_run.prefix_extract_cycles += (t_extract1 - t_extract0);

        uint32_t t_prefix_invoke0 = bench_cycles_now();

        if (prefix_interpreter->Invoke() != kTfLiteOk)
        {
            PRINTF("[PREFIX] Invoke FAIL tile=");
            PRINTF("%d\r\n", tile);
            return false;
        }

        uint32_t t_prefix_invoke1 = bench_cycles_now();
        g_run.prefix_invoke_cycles += (t_prefix_invoke1 - t_prefix_invoke0);

        uint32_t t_stitch0 = bench_cycles_now();

        stitch_prefix_output_to_s21(
            &kPatchTable[tile],
            prefix_output->data.int8,
            s21_dst);

        uint32_t t_stitch1 = bench_cycles_now();
        g_run.prefix_stitch_cycles += (t_stitch1 - t_stitch0);
    }

    uint32_t t_g00_invoke0 = bench_cycles_now();

    if (g00_interpreter->Invoke() != kTfLiteOk)
    {
        PRINTF("[G00] Invoke FAIL\r\n");
        return false;
    }

    uint32_t t_g00_invoke1 = bench_cycles_now();
    g_run.g00_invoke_cycles += (t_g00_invoke1 - t_g00_invoke0);

    uint32_t t_g00_copy0 = bench_cycles_now();

    memcpy(tmp_out->data, g00_output->data.int8, g00_output->bytes);
    tmp_out->n = tmp_out->capacity;

    uint32_t t_g00_copy1 = bench_cycles_now();
    g_run.g00_copy_cycles += (t_g00_copy1 - t_g00_copy0);

    return true;
}

/* ============================================================
 * Suffix: model01 real s21, model02..34 through tmp
 * ============================================================ */

static bool run_model01_real_s21(
    tensor_fast_t *s21_real,
    tensor_fast_t *tmp)
{
    const npu_model_desc_t *m1 = &g_all_npu_suffix_models[1];

    return invoke_1_with_arena(
        m1,
        s21_real,
        tmp,
        get_prefix_arena(),
        get_prefix_arena_size(),
        PERF_MODEL01);
}

static bool run_suffix_after_model01_tmp_only(tensor_fast_t *tmp)
{
    for (int i = 2; i < 35; ++i)
    {
        const npu_model_desc_t *m = &g_all_npu_suffix_models[i];

        if (m->input_count == 1)
        {
            if (!invoke_1_with_arena(
                    m,
                    tmp,
                    tmp,
                    get_full_suffix_arena(),
                    get_full_suffix_arena_size(),
                    PERF_SUFFIX))
            {
                PRINTF("[SUFFIX] FAIL at model ");
                PRINTF("%d\r\n", i);
                return false;
            }
        }
        else
        {
            if (!invoke_2_with_arena(
                    m,
                    tmp,
                    tmp,
                    tmp,
                    get_full_suffix_arena(),
                    get_full_suffix_arena_size(),
                    PERF_SUFFIX))
            {
                PRINTF("[SUFFIX] FAIL at model ");
                PRINTF("%d\r\n", i);
                return false;
            }
        }

        tmp->n = tmp->capacity;
    }

    return true;
}

/* ============================================================
 * Run one full pipeline, no UART log on success
 * ============================================================ */

static bool run_pipeline_once(void)
{
    tensor_fast_t tmp;
    tmp.data = g_tmp;
    tmp.n = TMP_BUFFER_BYTES;
    tmp.capacity = TMP_BUFFER_BYTES;

    tensor_fast_t s21_real;
    s21_real.data = nullptr;
    s21_real.n = 0;
    s21_real.capacity = 0;

    uint32_t t_total0 = bench_cycles_now();

    uint32_t t_pg0 = bench_cycles_now();

    if (!run_prefix4x4_into_g00_then_invoke(&tmp, &s21_real))
    {
        PRINTF("[FAST] FAIL at prefix+G00\r\n");
        return false;
    }

    uint32_t t_pg1 = bench_cycles_now();
    g_run.prefix_g00_cycles += (t_pg1 - t_pg0);

    if ((s21_real.data == nullptr) || (s21_real.n != S21_BYTES))
    {
        PRINTF("[FAST] invalid real s21 tensor\r\n");
        return false;
    }

    uint32_t t_model01_0 = bench_cycles_now();

    if (!run_model01_real_s21(&s21_real, &tmp))
    {
        PRINTF("[FAST] FAIL at model01 real s21\r\n");
        return false;
    }

    uint32_t t_model01_1 = bench_cycles_now();
    g_run.model01_total_cycles += (t_model01_1 - t_model01_0);

    uint32_t t_suffix0 = bench_cycles_now();

    if (!run_suffix_after_model01_tmp_only(&tmp))
    {
        PRINTF("[FAST] FAIL at suffix after model01\r\n");
        return false;
    }

    uint32_t t_suffix1 = bench_cycles_now();
    g_run.suffix_total_cycles += (t_suffix1 - t_suffix0);

    uint32_t t_total1 = bench_cycles_now();
    g_run.total_cycles += (t_total1 - t_total0);

    return true;
}

/* ============================================================
 * Public entry: only final report is printed
 * ============================================================ */

bool run_all_npu_fast_dummy(void)
{
    bench_timer_init();

    for (int i = 0; i < BENCH_WARMUP_RUNS; ++i)
    {
        bench_reset_run();

        if (!run_pipeline_once())
        {
            PRINTF("[FAST] warmup failed\r\n");
            return false;
        }
    }

    bench_reset_acc();

    for (int i = 0; i < BENCH_MEASURE_RUNS; ++i)
    {
        bench_reset_run();

        if (!run_pipeline_once())
        {
            PRINTF("[FAST] measured run failed at ");
            PRINTF("%d\r\n", i);
            return false;
        }

        bench_accumulate_run();
    }

    bench_print_final_report();

    return true;
}
