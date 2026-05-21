#include "hybrid_suffix.h"

#include <stdio.h>
#include <stdint.h>

#include "hybrid_config.h"
#include "hybrid_debug.h"
#include "npu_invoke.h"
#include "npu_models.h"
#include "cpu_add_requant_i8.h"
#include "hybrid_profiler.h"

#ifndef PRINTF
#define PRINTF printf
#endif

#if defined(__GNUC__)
#define ALIGN_16 __attribute__((aligned(16)))
#else
#define ALIGN_16
#endif

#ifndef HYBRID_SUFFIX_VERBOSE
#define HYBRID_SUFFIX_VERBOSE 0
#endif

#ifndef CPU_ADD_TIME_VERBOSE
#define CPU_ADD_TIME_VERBOSE 0
#endif

#if S21_BYTES < (2 * TENSOR_16x20x72_BYTES)
#error "S21_BYTES must be >= 2 * TENSOR_16x20x72_BYTES"
#endif

#if S21_BYTES < TENSOR_16x20x96_BYTES
#error "S21_BYTES must be >= TENSOR_16x20x96_BYTES"
#endif

/*
 * Only one internal tensor buffer remains.
 *
 * External workspace:
 *   s21_workspace = 46080 B
 *
 * Views:
 *   W0  = s21_workspace[0:23040]
 *   W1  = s21_workspace[23040:46080]
 *   W96 = s21_workspace[0:30720]
 *
 * Internal:
 *   g_tmp72 = 23040 B
 */
static int8_t g_tmp72[TENSOR_16x20x72_BYTES] ALIGN_16;

static int run_npu_checked(const npu_model_t *model,
                           const int8_t *input,
                           int8_t *output,
                           unsigned int output_capacity,
                           const char *fail_name)
{
    int ret = invoke_npu_model(model, input, output, output_capacity);

    if (ret != 0)
    {
        PRINTF("[HYBRID_SUFFIX][ERR] %s failed ret=%d\r\n",
               fail_name,
               ret);
        return ret;
    }

    return 0;
}

static void cpu_add_profiled(const char *name,
                             const int8_t *a,
                             const int8_t *b,
                             int8_t *y,
                             unsigned int n,
                             const cpu_add_qparams_t *q)
{
    uint32_t t0 = profiler_now_cycles();

    /*
     * In-place is required and allowed:
     *   y == a or y == b
     *
     * Do not use restrict pointers in cpu_add_requant_i8.c.
     */
    cpu_add_requant_i8(a, b, y, n, q);

    uint32_t t1 = profiler_now_cycles();
    uint32_t us = profiler_cycles_to_us(t1 - t0);

    profiler_add_cpu_add(us);
    profiler_inc_cpu_add_count();

#if CPU_ADD_TIME_VERBOSE
    PRINTF("[TIME][ADD] %-28s us=%u n=%u\r\n",
           name,
           (unsigned)us,
           (unsigned)n);
#else
    (void)name;
#endif
}

int hybrid_suffix_init(void)
{
    return npu_invoke_init();
}

int hybrid_suffix_run(const int8_t *s21, int8_t *output_det)
{
    (void)s21;
    (void)output_det;

    PRINTF("[HYBRID_SUFFIX][ERR] hybrid_suffix_run() disabled in RAM-optimized build.\r\n");
    PRINTF("[HYBRID_SUFFIX][ERR] Use hybrid_suffix_run_inplace().\r\n");

    return -101;
}

int hybrid_suffix_run_inplace(int8_t *s21_workspace, int8_t *output_det)
{
    if (s21_workspace == NULL || output_det == NULL)
    {
        PRINTF("[HYBRID_SUFFIX][ERR] null input/output\r\n");
        return -100;
    }

    int ret = 0;

    int8_t *W0  = s21_workspace;
    int8_t *W1  = s21_workspace + TENSOR_16x20x72_BYTES;
    int8_t *W96 = s21_workspace;

    int8_t *T = g_tmp72;

#if HYBRID_SUFFIX_VERBOSE
    print_i8_stats("s21_input", s21_workspace, S21_BYTES);
#endif

    /*
     * 1. G00:
     * s21 -> p1
     *
     * T = p1
     */
    ret = run_npu_checked(&NPU_G00,
                          s21_workspace,
                          T,
                          TENSOR_16x20x72_BYTES,
                          "G00");
    if (ret) return ret;

    /*
     * 2. Stage3:
     * s21 -> s32
     *
     * W0 = s32
     * Original s21 is destroyed after this point.
     */
    ret = run_npu_checked(&NPU_SEG01,
                          s21_workspace,
                          W0,
                          TENSOR_16x20x72_BYTES,
                          "SEG01");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG02, W0, W0, TENSOR_16x20x72_BYTES, "SEG02");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG03, W0, W0, TENSOR_16x20x72_BYTES, "SEG03");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG04, W0, W0, TENSOR_16x20x72_BYTES, "SEG04");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG05, W0, W0, TENSOR_16x20x72_BYTES, "SEG05");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG06, W0, W0, TENSOR_16x20x72_BYTES, "SEG06");
    if (ret) return ret;

    /*
     * 3. G02:
     * s32 -> p2
     *
     * W1 = p2
     */
    ret = run_npu_checked(&NPU_G02,
                          W0,
                          W1,
                          TENSOR_16x20x72_BYTES,
                          "G02");
    if (ret) return ret;

    /*
     * 4. ADD12:
     * p1 + p2 -> add12
     *
     * T = add12
     */
    cpu_add_profiled("ADD12",
                     T,
                     W1,
                     T,
                     TENSOR_16x20x72_BYTES,
                     &QPARAMS_ADD12);

    /*
     * 5. Stage4:
     * s32 -> s41
     *
     * seg08: W0 72 -> W0 72
     * seg09: W0 72 -> W96 96
     * seg10: W96 -> W96
     * seg11: W96 -> W96
     */
    ret = run_npu_checked(&NPU_SEG08,
                          W0,
                          W0,
                          TENSOR_16x20x72_BYTES,
                          "SEG08");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG09,
                          W0,
                          W96,
                          TENSOR_16x20x96_BYTES,
                          "SEG09");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG10,
                          W96,
                          W96,
                          TENSOR_16x20x96_BYTES,
                          "SEG10");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG11,
                          W96,
                          W96,
                          TENSOR_16x20x96_BYTES,
                          "SEG11");
    if (ret) return ret;

    /*
     * 6. G04:
     * s41 -> p3
     *
     * W0 = p3
     */
    ret = run_npu_checked(&NPU_G04,
                          W96,
                          W0,
                          TENSOR_16x20x72_BYTES,
                          "G04");
    if (ret) return ret;

    /*
     * 7. ADD123:
     * add12 + p3 -> add123
     *
     * T = add123
     */
    cpu_add_profiled("ADD123",
                     T,
                     W0,
                     T,
                     TENSOR_16x20x72_BYTES,
                     &QPARAMS_ADD123);

    /*
     * 8. G05:
     * add123 -> red
     *
     * T = red
     */
    ret = run_npu_checked(&NPU_G05,
                          T,
                          T,
                          TENSOR_16x20x72_BYTES,
                          "G05");
    if (ret) return ret;

    /*
     * 9. Branch 1:
     * red -> o1
     *
     * W0 = o1
     */
    ret = run_npu_checked(&NPU_SEG16,
                          T,
                          W0,
                          TENSOR_16x20x72_BYTES,
                          "SEG16");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG17, W0, W0, TENSOR_16x20x72_BYTES, "SEG17");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG18, W0, W0, TENSOR_16x20x72_BYTES, "SEG18");
    if (ret) return ret;

    /*
     * 10. Branch 2:
     * red -> o2
     *
     * W1 = o2
     * W0 = o1 preserved.
     */
    ret = run_npu_checked(&NPU_SEG19,
                          T,
                          W1,
                          TENSOR_16x20x72_BYTES,
                          "SEG19");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG20, W1, W1, TENSOR_16x20x72_BYTES, "SEG20");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG21, W1, W1, TENSOR_16x20x72_BYTES, "SEG21");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG22, W1, W1, TENSOR_16x20x72_BYTES, "SEG22");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG23, W1, W1, TENSOR_16x20x72_BYTES, "SEG23");
    if (ret) return ret;

    /*
     * 11. SUM12:
     * o1 + o2 -> sum12
     *
     * W1 = sum12
     */
    cpu_add_profiled("SUM12",
                     W0,
                     W1,
                     W1,
                     TENSOR_16x20x72_BYTES,
                     &QPARAMS_SUM12);

    /*
     * 12. Branch 3:
     * red -> o3
     *
     * W0 = o3
     * W1 = sum12 preserved.
     */
    ret = run_npu_checked(&NPU_SEG24,
                          T,
                          W0,
                          TENSOR_16x20x72_BYTES,
                          "SEG24");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG25, W0, W0, TENSOR_16x20x72_BYTES, "SEG25");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG26, W0, W0, TENSOR_16x20x72_BYTES, "SEG26");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG27, W0, W0, TENSOR_16x20x72_BYTES, "SEG27");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG28, W0, W0, TENSOR_16x20x72_BYTES, "SEG28");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG29, W0, W0, TENSOR_16x20x72_BYTES, "SEG29");
    if (ret) return ret;

    ret = run_npu_checked(&NPU_SEG30, W0, W0, TENSOR_16x20x72_BYTES, "SEG30");
    if (ret) return ret;

    /*
     * 13. SUM123:
     * sum12 + o3 -> sum123
     *
     * W1 = sum123
     */
    cpu_add_profiled("SUM123",
                     W1,
                     W0,
                     W1,
                     TENSOR_16x20x72_BYTES,
                     &QPARAMS_SUM123);

    /*
     * 14. SPPADD:
     * red + sum123 -> sppadd
     *
     * T = sppadd
     */
    cpu_add_profiled("SPPADD",
                     T,
                     W1,
                     T,
                     TENSOR_16x20x72_BYTES,
                     &QPARAMS_SPPADD);

    /*
     * 15. G09:
     * sppadd -> output_det
     */
    ret = run_npu_checked(&NPU_G09,
                          T,
                          output_det,
                          DET_OUT_BYTES,
                          "G09");
    if (ret) return ret;

#if HYBRID_SUFFIX_VERBOSE
    print_i8_stats("output_det", output_det, DET_OUT_BYTES);
#endif

    return 0;
}

const void *hybrid_suffix_get_tmp72_addr(void)
{
    return (const void *)g_tmp72;
}

unsigned int hybrid_suffix_get_tmp72_size(void)
{
    return (unsigned int)TENSOR_16x20x72_BYTES;
}