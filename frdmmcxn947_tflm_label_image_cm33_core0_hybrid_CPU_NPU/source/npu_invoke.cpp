#include "npu_invoke.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "hybrid_config.h"
#include "hybrid_debug.h"
#include "hybrid_profiler.h"

#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"
#include "tensorflow/lite/core/c/common.h"
#include "tensorflow/lite/micro/kernels/neutron/neutron.h"

#ifndef PRINTF
#define PRINTF printf
#endif

#if defined(__GNUC__)
#define ALIGN_16 __attribute__((aligned(16)))
#else
#define ALIGN_16
#endif

/*
 * Benchmark/deploy:
 *   NPU_INVOKE_VERBOSE = 0
 *   NPU_TIME_VERBOSE   = 0
 *
 * Nếu bật = 1, UART print sẽ làm total_us tăng rất lớn và FPS sai.
 */
#ifndef NPU_INVOKE_VERBOSE
#define NPU_INVOKE_VERBOSE 0
#endif

#ifndef NPU_TIME_VERBOSE
#define NPU_TIME_VERBOSE 0
#endif

#ifndef NPU_CLEAR_ARENA_EACH_INVOKE
#define NPU_CLEAR_ARENA_EACH_INVOKE 0
#endif

static uint8_t g_npu_arena[NPU_SHARED_ARENA_SAFE_SIZE_BYTES] ALIGN_16;

static bool g_inited = false;

static tflite::MicroMutableOpResolver<16> g_resolver;

/*
 * Runtime high-water of TensorArena.
 */
static unsigned int g_npu_arena_max_used = 0;
static const char *g_npu_arena_max_model = "none";

static void npu_update_arena_highwater(const char *model_name, unsigned int used)
{
    if (used > g_npu_arena_max_used)
    {
        g_npu_arena_max_used = used;
        g_npu_arena_max_model = model_name;
    }
}

const void *npu_get_arena_addr(void)
{
    return (const void *)g_npu_arena;
}

unsigned int npu_get_arena_size(void)
{
    return (unsigned int)NPU_SHARED_ARENA_SAFE_SIZE_BYTES;
}

unsigned int npu_get_arena_max_used(void)
{
    return g_npu_arena_max_used;
}

const char *npu_get_arena_max_model(void)
{
    return g_npu_arena_max_model;
}

void npu_reset_arena_max_used(void)
{
    g_npu_arena_max_used = 0;
    g_npu_arena_max_model = "none";
}

void npu_print_arena_report(void)
{
    const unsigned int arena_size = npu_get_arena_size();
    const unsigned int max_used = npu_get_arena_max_used();

    unsigned int free_bytes = 0;
    if (arena_size > max_used)
    {
        free_bytes = arena_size - max_used;
    }

    PRINTF("\r\n================ NPU ARENA REPORT ================\r\n");
    PRINTF("[ARENA] size bytes      : %u\r\n", arena_size);
    PRINTF("[ARENA] max used bytes  : %u\r\n", max_used);
    PRINTF("[ARENA] free headroom   : %u\r\n", free_bytes);
    PRINTF("[ARENA] max model       : %s\r\n", g_npu_arena_max_model);

    if (arena_size > 0)
    {
        unsigned int used_x100 = (unsigned int)(((uint64_t)max_used * 10000ull) /
                                                (uint64_t)arena_size);

        PRINTF("[ARENA] used percent    : %u.%02u%%\r\n",
               used_x100 / 100,
               used_x100 % 100);
    }

    PRINTF("==================================================\r\n");
}

static void build_resolver_once(void)
{
    static bool built = false;

    if (built)
    {
        return;
    }

    g_resolver.AddCustom(tflite::GetString_NEUTRON_GRAPH(),
                         tflite::Register_NEUTRON_GRAPH());

    /*
     * Fallback ops. Giữ lại để an toàn khi bring-up.
     */
    g_resolver.AddQuantize();
    g_resolver.AddDequantize();
    g_resolver.AddReshape();
    g_resolver.AddSlice();
    g_resolver.AddStridedSlice();
    g_resolver.AddConcatenation();
    g_resolver.AddAdd();
    g_resolver.AddConv2D();
    g_resolver.AddDepthwiseConv2D();
    g_resolver.AddAveragePool2D();
    g_resolver.AddMaxPool2D();
    g_resolver.AddLogistic();
    g_resolver.AddPad();

    built = true;
}

#if NPU_INVOKE_VERBOSE
static void print_tensor_info(const char *tag, const TfLiteTensor *t)
{
    if (t == NULL || t->dims == NULL)
    {
        PRINTF("[%s] null tensor\r\n", tag);
        return;
    }

    PRINTF("[%s] type=%d bytes=%u dims=[",
           tag,
           (int)t->type,
           (unsigned)t->bytes);

    for (int i = 0; i < t->dims->size; ++i)
    {
        PRINTF("%d", t->dims->data[i]);

        if (i + 1 < t->dims->size)
        {
            PRINTF(",");
        }
    }

    PRINTF("]\r\n");
}
#endif

int npu_invoke_init(void)
{
    build_resolver_once();

    g_inited = true;

    /*
     * Keep final report clean.
     * Uncomment only when debugging arena address.
     */
#if 0
    PRINTF("[NPU] shared arena addr = %p\r\n", g_npu_arena);
    PRINTF("[NPU] shared arena size = %u bytes\r\n",
           (unsigned)NPU_SHARED_ARENA_SAFE_SIZE_BYTES);
#endif

    return 0;
}

int invoke_npu_model(const npu_model_t *model_info,
                     const int8_t *input_data,
                     int8_t *output_data,
                     unsigned int output_capacity_bytes)
{
    if (!g_inited)
    {
        PRINTF("[NPU][ERR] npu_invoke_init() was not called\r\n");
        return -1;
    }

    if (model_info == NULL ||
        model_info->model_data == NULL ||
        input_data == NULL ||
        output_data == NULL)
    {
        PRINTF("[NPU][ERR] null pointer\r\n");
        return -2;
    }

    uint32_t total_t0 = profiler_now_cycles();

#if NPU_CLEAR_ARENA_EACH_INVOKE
    memset(g_npu_arena, 0, sizeof(g_npu_arena));
#endif

    const tflite::Model *model = tflite::GetModel(model_info->model_data);

    if (model->version() != TFLITE_SCHEMA_VERSION)
    {
        PRINTF("[NPU][ERR] schema mismatch: %s model=%lu tflm=%d\r\n",
               model_info->name,
               (unsigned long)model->version(),
               TFLITE_SCHEMA_VERSION);
        return -3;
    }

    tflite::MicroInterpreter interpreter(model,
                                         g_resolver,
                                         g_npu_arena,
                                         NPU_SHARED_ARENA_SAFE_SIZE_BYTES);

    uint32_t alloc_t0 = profiler_now_cycles();
    TfLiteStatus alloc_status = interpreter.AllocateTensors();
    uint32_t alloc_t1 = profiler_now_cycles();

    uint32_t alloc_us = profiler_cycles_to_us(alloc_t1 - alloc_t0);
    profiler_add_npu_allocate(alloc_us);

    if (alloc_status != kTfLiteOk)
    {
        PRINTF("[NPU][ERR] AllocateTensors failed: %s\r\n",
               model_info->name);
        return -4;
    }

    npu_update_arena_highwater(model_info->name,
                               (unsigned int)interpreter.arena_used_bytes());

    TfLiteTensor *input = interpreter.input(0);
    TfLiteTensor *output = interpreter.output(0);

    if (input == NULL || output == NULL)
    {
        PRINTF("[NPU][ERR] null input/output tensor: %s\r\n",
               model_info->name);
        return -5;
    }

#if NPU_INVOKE_VERBOSE
    PRINTF("\r\n[NPU] model=%s model_size=%u\r\n",
           model_info->name,
           model_info->model_size);

    print_tensor_info("NPU_INPUT", input);
    print_tensor_info("NPU_OUTPUT", output);
#endif

    if (model_info->expected_input_bytes != 0 &&
        input->bytes != model_info->expected_input_bytes)
    {
        PRINTF("[NPU][ERR] input bytes mismatch: %s tensor=%u expected=%u\r\n",
               model_info->name,
               (unsigned)input->bytes,
               (unsigned)model_info->expected_input_bytes);
        return -6;
    }

    if (model_info->expected_output_bytes != 0 &&
        output->bytes != model_info->expected_output_bytes)
    {
        PRINTF("[NPU][ERR] output bytes mismatch: %s tensor=%u expected=%u\r\n",
               model_info->name,
               (unsigned)output->bytes,
               (unsigned)model_info->expected_output_bytes);
        return -7;
    }

    if (output->bytes > output_capacity_bytes)
    {
        PRINTF("[NPU][ERR] output buffer too small: %s tensor=%u capacity=%u\r\n",
               model_info->name,
               (unsigned)output->bytes,
               (unsigned)output_capacity_bytes);
        return -8;
    }

    if (input->type != kTfLiteInt8 || output->type != kTfLiteInt8)
    {
        PRINTF("[NPU][ERR] only int8 tensors supported: %s input_type=%d output_type=%d\r\n",
               model_info->name,
               (int)input->type,
               (int)output->type);
        return -9;
    }

#if NPU_INVOKE_VERBOSE
    print_i8_stats("input_before", input_data, input->bytes);
#endif

    memcpy(input->data.int8, input_data, input->bytes);

    uint32_t invoke_t0 = profiler_now_cycles();
    TfLiteStatus invoke_status = interpreter.Invoke();
    uint32_t invoke_t1 = profiler_now_cycles();

    uint32_t invoke_us = profiler_cycles_to_us(invoke_t1 - invoke_t0);
    profiler_add_npu_invoke(invoke_us);

    if (invoke_status != kTfLiteOk)
    {
        PRINTF("[NPU][ERR] Invoke failed: %s\r\n",
               model_info->name);
        return -10;
    }

    memcpy(output_data, output->data.int8, output->bytes);

#if NPU_INVOKE_VERBOSE
    print_i8_stats("output_after", output_data, output->bytes);
#endif

    uint32_t total_t1 = profiler_now_cycles();
    uint32_t total_us = profiler_cycles_to_us(total_t1 - total_t0);

    profiler_add_npu_total(total_us);
    profiler_inc_npu_count();

#if NPU_TIME_VERBOSE
    PRINTF("[TIME][NPU] %-28s total_us=%u alloc_us=%u invoke_us=%u arena_used=%u\r\n",
           model_info->name,
           (unsigned)total_us,
           (unsigned)alloc_us,
           (unsigned)invoke_us,
           (unsigned)interpreter.arena_used_bytes());
#endif

    return 0;
}

int invoke_npu_model_direct_io(const npu_model_t *model_info,
                               npu_fill_input_cb_t fill_input,
                               npu_consume_output_cb_t consume_output,
                               void *user)
{
    if (!g_inited)
    {
        PRINTF("[NPU][ERR] npu_invoke_init() was not called\r\n");
        return -1;
    }

    if (model_info == NULL ||
        model_info->model_data == NULL ||
        fill_input == NULL ||
        consume_output == NULL)
    {
        PRINTF("[NPU][ERR] direct_io null pointer\r\n");
        return -2;
    }

    uint32_t total_t0 = profiler_now_cycles();

#if NPU_CLEAR_ARENA_EACH_INVOKE
    memset(g_npu_arena, 0, sizeof(g_npu_arena));
#endif

    const tflite::Model *model = tflite::GetModel(model_info->model_data);

    if (model->version() != TFLITE_SCHEMA_VERSION)
    {
        PRINTF("[NPU][ERR] schema mismatch: %s model=%lu tflm=%d\r\n",
               model_info->name,
               (unsigned long)model->version(),
               TFLITE_SCHEMA_VERSION);
        return -3;
    }

    tflite::MicroInterpreter interpreter(model,
                                         g_resolver,
                                         g_npu_arena,
                                         NPU_SHARED_ARENA_SAFE_SIZE_BYTES);

    uint32_t alloc_t0 = profiler_now_cycles();
    TfLiteStatus alloc_status = interpreter.AllocateTensors();
    uint32_t alloc_t1 = profiler_now_cycles();

    uint32_t alloc_us = profiler_cycles_to_us(alloc_t1 - alloc_t0);
    profiler_add_npu_allocate(alloc_us);

    if (alloc_status != kTfLiteOk)
    {
        PRINTF("[NPU][ERR] AllocateTensors failed: %s\r\n",
               model_info->name);
        return -4;
    }

    npu_update_arena_highwater(model_info->name,
                               (unsigned int)interpreter.arena_used_bytes());

    TfLiteTensor *input = interpreter.input(0);
    TfLiteTensor *output = interpreter.output(0);

    if (input == NULL || output == NULL)
    {
        PRINTF("[NPU][ERR] null input/output tensor: %s\r\n",
               model_info->name);
        return -5;
    }

#if NPU_INVOKE_VERBOSE
    PRINTF("\r\n[NPU_DIRECT] model=%s model_size=%u\r\n",
           model_info->name,
           model_info->model_size);

    print_tensor_info("NPU_DIRECT_INPUT", input);
    print_tensor_info("NPU_DIRECT_OUTPUT", output);
#endif

    if (model_info->expected_input_bytes != 0 &&
        input->bytes != model_info->expected_input_bytes)
    {
        PRINTF("[NPU][ERR] direct_io input bytes mismatch: %s tensor=%u expected=%u\r\n",
               model_info->name,
               (unsigned)input->bytes,
               (unsigned)model_info->expected_input_bytes);
        return -6;
    }

    if (model_info->expected_output_bytes != 0 &&
        output->bytes != model_info->expected_output_bytes)
    {
        PRINTF("[NPU][ERR] direct_io output bytes mismatch: %s tensor=%u expected=%u\r\n",
               model_info->name,
               (unsigned)output->bytes,
               (unsigned)model_info->expected_output_bytes);
        return -7;
    }

    if (input->type != kTfLiteInt8 || output->type != kTfLiteInt8)
    {
        PRINTF("[NPU][ERR] direct_io only int8 supported: %s input_type=%d output_type=%d\r\n",
               model_info->name,
               (int)input->type,
               (int)output->type);
        return -8;
    }

    fill_input(input, user);

    uint32_t invoke_t0 = profiler_now_cycles();
    TfLiteStatus invoke_status = interpreter.Invoke();
    uint32_t invoke_t1 = profiler_now_cycles();

    uint32_t invoke_us = profiler_cycles_to_us(invoke_t1 - invoke_t0);
    profiler_add_npu_invoke(invoke_us);

    if (invoke_status != kTfLiteOk)
    {
        PRINTF("[NPU][ERR] Invoke failed: %s\r\n",
               model_info->name);
        return -9;
    }

    consume_output(output, user);

    uint32_t total_t1 = profiler_now_cycles();
    uint32_t total_us = profiler_cycles_to_us(total_t1 - total_t0);

    profiler_add_npu_total(total_us);
    profiler_inc_npu_count();

#if NPU_TIME_VERBOSE
    PRINTF("[TIME][NPU_DIRECT] %-28s total_us=%u alloc_us=%u invoke_us=%u arena_used=%u\r\n",
           model_info->name,
           (unsigned)total_us,
           (unsigned)alloc_us,
           (unsigned)invoke_us,
           (unsigned)interpreter.arena_used_bytes());
#endif

    return 0;
}