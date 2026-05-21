#include "board_init.h"
#include "fsl_debug_console.h"

#include "model_runner.h"
#include "patch_model_config.h"
#include "patch_person_config.h"

#include "prefix_model_data.h"
#include "suffix_model_data.h"

#include "test_image_128x160_bgr.h"
#include "patch_plan.h"
#include "patch_image.h"

#include "detection_decode.h"
#include "patch_person_pipeline.h"

#include "timer.h"

static uint32_t g_prefix_total_us = 0;
static uint32_t g_stitch_total_us = 0;
static uint32_t g_suffix_us = 0;
static uint32_t g_decode_us = 0;
static int g_detections_before_nms = 0;
static int g_detections_after_nms = 0;

extern tflite::MicroOpResolver &GetPrefixCpuOpsResolver();
extern tflite::MicroOpResolver &GetSuffixNpuOpsResolver();

static uint8_t s_prefix_arena[PREFIX_ARENA_BYTES]
    __attribute__((section(".bss.$SRAMX"), aligned(16)));

static uint8_t s_suffix_arena[SUFFIX_ARENA_BYTES]
    __attribute__((aligned(16)));

static ModelContext s_prefix_ctx;
static ModelContext s_suffix_ctx;


static bool CheckAllTensorShapes(void)
{
    bool ok = true;

    ok &= ModelContext_CheckTensorShape(s_prefix_ctx.input,
                                        1,
                                        PREFIX_INPUT_H,
                                        PREFIX_INPUT_W,
                                        PREFIX_INPUT_C,
                                        "prefix input");

    ok &= ModelContext_CheckTensorShape(s_prefix_ctx.output,
                                        1,
                                        PREFIX_OUTPUT_H,
                                        PREFIX_OUTPUT_W,
                                        PREFIX_OUTPUT_C,
                                        "prefix output");

    ok &= ModelContext_CheckTensorShape(s_suffix_ctx.input,
                                        1,
                                        STEM_H,
                                        STEM_W,
                                        STEM_C,
                                        "suffix input");

    ok &= ModelContext_CheckTensorShape(s_suffix_ctx.output,
                                        1,
                                        DET_GRID_H,
                                        DET_GRID_W,
                                        DET_OUT_CH,
                                        "suffix output");

    if (s_prefix_ctx.input->type != kTfLiteInt8)
    {
        PRINTF("ERROR: prefix input is not int8\r\n");
        ok = false;
    }

    if (s_prefix_ctx.output->type != kTfLiteInt8)
    {
        PRINTF("ERROR: prefix output is not int8\r\n");
        ok = false;
    }

    if (s_suffix_ctx.input->type != kTfLiteInt8)
    {
        PRINTF("ERROR: suffix input is not int8\r\n");
        ok = false;
    }

    if (s_suffix_ctx.output->type != kTfLiteInt8)
    {
        PRINTF("ERROR: suffix output is not int8\r\n");
        ok = false;
    }

    return ok;
}

static void Step3_TestImageAndPatchCopy(void)
{
    PRINTF("\r\nStep 3: test image BGR uint8 and patch copy\r\n");

    PrintU8MinMax("test_image_bgr_u8",
                  g_test_image_bgr_u8,
                  MODEL_IMAGE_H * MODEL_IMAGE_W * MODEL_IMAGE_C);

    int8_t *prefix_input = s_prefix_ctx.input->data.int8;

    for (int p = 0; p < 4; ++p)
    {
        CopyPatchBgrU8ToPrefixInput(g_test_image_bgr_u8,
                                    prefix_input,
                                    &kPatchPlan[p]);

        PRINTF("patch %d image crop y[%d:%d] x[%d:%d] -> prefix input\r\n",
               p,
               kPatchPlan[p].iy0,
               kPatchPlan[p].iy1,
               kPatchPlan[p].ix0,
               kPatchPlan[p].ix1);

        PrintInt8MinMax("prefix_input_patch",
                        prefix_input,
                        PREFIX_INPUT_H * PREFIX_INPUT_W * PREFIX_INPUT_C);
    }

    PRINTF("Step 3 OK: image preprocessing and patch copy verified\r\n");
}


static void Step4_RunPrefixCpuOnly(void)
{
    PRINTF("\r\nStep 4: run prefix CPU model for 4 patches\r\n");

    int8_t *prefix_input  = s_prefix_ctx.input->data.int8;
    int8_t *prefix_output = s_prefix_ctx.output->data.int8;

    uint32_t total_prefix_us = 0;

    for (int p = 0; p < 4; ++p)
    {
        CopyPatchBgrU8ToPrefixInput(g_test_image_bgr_u8,
                                    prefix_input,
                                    &kPatchPlan[p]);

        PRINTF("patch %d input crop y[%d:%d] x[%d:%d]\r\n",
               p,
               kPatchPlan[p].iy0,
               kPatchPlan[p].iy1,
               kPatchPlan[p].ix0,
               kPatchPlan[p].ix1);

        PrintInt8MinMax("prefix_input",
                        prefix_input,
                        PREFIX_INPUT_H * PREFIX_INPUT_W * PREFIX_INPUT_C);

        uint32_t t0 = TIMER_GetTimeInUS();

        bool ok = ModelContext_Invoke(&s_prefix_ctx);

        uint32_t t1 = TIMER_GetTimeInUS();

        if (!ok)
        {
            PRINTF("ERROR: prefix invoke failed at patch %d\r\n", p);
            return;
        }

        uint32_t prefix_us = t1 - t0;
        total_prefix_us += prefix_us;

        PRINTF("patch %d prefix invoke time = %u us\r\n",
               p,
               (unsigned)prefix_us);

        PrintInt8MinMax("prefix_output",
                        prefix_output,
                        PREFIX_OUTPUT_H * PREFIX_OUTPUT_W * PREFIX_OUTPUT_C);
    }

    PRINTF("Step 4 OK: all prefix patches invoked successfully\r\n");
    PRINTF("prefix total time = %u us\r\n", (unsigned)total_prefix_us);
}

static void Step5_RunPrefixAndStitchToSuffixInput(void)
{
    PRINTF("\r\nStep 5: run prefix CPU and stitch into suffix input tensor\r\n");

    int8_t *prefix_input  = s_prefix_ctx.input->data.int8;
    int8_t *prefix_output = s_prefix_ctx.output->data.int8;

    int8_t *suffix_input  = s_suffix_ctx.input->data.int8;

    // suffix_input chính là stitched stem.
    // Không cấp stitched_stem riêng.
    memset(suffix_input,
           SUFFIX_INPUT_ZP,
           STEM_H * STEM_W * STEM_C);

    uint32_t total_prefix_us = 0;
    uint32_t total_stitch_us = 0;

    int total_copied_bytes = 0;

    for (int p = 0; p < 4; ++p)
    {
        const patch_region_t *r = &kPatchPlan[p];

        CopyPatchBgrU8ToPrefixInput(g_test_image_bgr_u8,
                                    prefix_input,
                                    r);

        uint32_t t0 = TIMER_GetTimeInUS();

        bool ok = ModelContext_Invoke(&s_prefix_ctx);

        uint32_t t1 = TIMER_GetTimeInUS();

        if (!ok)
        {
            PRINTF("ERROR: prefix invoke failed at patch %d\r\n", p);
            return;
        }

        StitchPrefixToSuffixInput(prefix_output,
                                  suffix_input,
                                  r);

        uint32_t t2 = TIMER_GetTimeInUS();

        const uint32_t prefix_us = t1 - t0;
        const uint32_t stitch_us = t2 - t1;

        total_prefix_us += prefix_us;
        total_stitch_us += stitch_us;

        const int valid_h = r->ly1 - r->ly0;
        const int valid_w = r->lx1 - r->lx0;
        const int copied_bytes = valid_h * valid_w * STEM_C;
        total_copied_bytes += copied_bytes;

        PRINTF("patch %d: prefix=%u us stitch=%u us copied=%d bytes\r\n",
               p,
               (unsigned)prefix_us,
               (unsigned)stitch_us,
               copied_bytes);

        PRINTF("  prefix valid local y[%d:%d] x[%d:%d] -> suffix y[%d:%d] x[%d:%d]\r\n",
               r->ly0,
               r->ly1,
               r->lx0,
               r->lx1,
               r->oy0,
               r->oy1,
               r->ox0,
               r->ox1);
    }

    PRINTF("total copied into suffix input = %d bytes, expected = %d bytes\r\n",
           total_copied_bytes,
           STEM_H * STEM_W * STEM_C);

    PrintInt8MinMax("stitched_suffix_input",
                    suffix_input,
                    STEM_H * STEM_W * STEM_C);

    PRINTF("Step 5 OK: suffix input tensor stitched\r\n");
    PRINTF("prefix total time = %u us\r\n", (unsigned)total_prefix_us);
    PRINTF("stitch total time = %u us\r\n", (unsigned)total_stitch_us);

    g_prefix_total_us = total_prefix_us;
    g_stitch_total_us = total_stitch_us;
}

static void Step6_RunSuffixNpuOnly(void)
{
    PRINTF("\r\nStep 6: run suffix NPU model\r\n");

    int8_t *suffix_input  = s_suffix_ctx.input->data.int8;
    int8_t *suffix_output = s_suffix_ctx.output->data.int8;

    // Kiểm tra lại input trước khi invoke.
    // Không memset suffix_input ở đây, vì nó đã được stitch ở Step 5.
    PrintInt8MinMax("suffix_input_before_invoke",
                    suffix_input,
                    STEM_H * STEM_W * STEM_C);

    uint32_t t0 = TIMER_GetTimeInUS();

    bool ok = ModelContext_Invoke(&s_suffix_ctx);

    uint32_t t1 = TIMER_GetTimeInUS();

    if (!ok)
    {
        PRINTF("ERROR: suffix NPU invoke failed\r\n");
        return;
    }

    const uint32_t suffix_us = t1 - t0;

    g_suffix_us = suffix_us;

    PRINTF("suffix invoke time = %u us\r\n", (unsigned)suffix_us);

    PrintInt8MinMax("suffix_output",
                    suffix_output,
                    DET_GRID_H * DET_GRID_W * DET_OUT_CH);

    PRINTF("suffix output count = %d, expected = %d\r\n",
           DET_GRID_H * DET_GRID_W * DET_OUT_CH,
           16 * 20 * 6);

    PRINTF("Step 6 OK: suffix NPU invoked successfully\r\n");
}

static void Step7_DecodeDetections(void)
{
    PRINTF("\r\nStep 7: decode suffix output detections\r\n");

    int8_t *suffix_output = s_suffix_ctx.output->data.int8;

    static Detection detections[MAX_DETECTIONS];

    uint32_t t0 = TIMER_GetTimeInUS();

    int num_before_nms = DecodeDetections(suffix_output,
                                          detections,
                                          MAX_DETECTIONS);

    int num_after_nms = ApplyNms(detections,
                                 num_before_nms,
                                 DET_NMS_IOU);

    uint32_t t1 = TIMER_GetTimeInUS();

    g_decode_us = t1 - t0;
    g_detections_before_nms = num_before_nms;
    g_detections_after_nms = num_after_nms;

    PRINTF("decode+nms time = %u us\r\n", (unsigned)g_decode_us);
    PRINTF("detections before NMS = %d\r\n", g_detections_before_nms);
    PRINTF("detections after  NMS = %d\r\n", g_detections_after_nms);

    PrintDetections(detections, num_after_nms);

    PRINTF("Step 7 OK: decode finished\r\n");
}

static void Step8_PrintPipelineSummary(void)
{
    PRINTF("\r\nStep 8: pipeline summary\r\n");

    uint32_t total_us =
        g_prefix_total_us +
        g_stitch_total_us +
        g_suffix_us +
        g_decode_us;

    PRINTF("prefix total = %u us\r\n", (unsigned)g_prefix_total_us);
    PRINTF("stitch total = %u us\r\n", (unsigned)g_stitch_total_us);
    PRINTF("suffix NPU   = %u us\r\n", (unsigned)g_suffix_us);
    PRINTF("decode+NMS   = %u us\r\n", (unsigned)g_decode_us);
    PRINTF("end-to-end   = %u us\r\n", (unsigned)total_us);

    if (total_us > 0)
    {
        uint32_t fps_x100 = 100000000U / total_us;

        PRINTF("approx FPS   = %u.%02u\r\n",
               (unsigned)(fps_x100 / 100U),
               (unsigned)(fps_x100 % 100U));
    }

    PRINTF("detections before NMS = %d\r\n", g_detections_before_nms);
    PRINTF("detections after  NMS = %d\r\n", g_detections_after_nms);

    PRINTF("Step 8 OK: summary printed\r\n");
}

static void PrintPipelineTimingSummary(const PatchPersonTiming *t)
{
    PRINTF("\r\nPipeline summary\r\n");

    PRINTF("prefix total = %u us\r\n", (unsigned)t->prefix_total_us);
    PRINTF("stitch total = %u us\r\n", (unsigned)t->stitch_total_us);
    PRINTF("suffix NPU   = %u us\r\n", (unsigned)t->suffix_us);
    PRINTF("decode+NMS   = %u us\r\n", (unsigned)t->decode_us);
    PRINTF("end-to-end   = %u us\r\n", (unsigned)t->total_us);

    if (t->total_us > 0)
    {
        uint32_t fps_x100 = 100000000U / t->total_us;

        PRINTF("approx FPS   = %u.%02u\r\n",
               (unsigned)(fps_x100 / 100U),
               (unsigned)(fps_x100 % 100U));
    }

    PRINTF("detections before NMS = %d\r\n", t->detections_before_nms);
    PRINTF("detections after  NMS = %d\r\n", t->detections_after_nms);
}

int main(void)
{
    BOARD_Init();
    TIMER_Init();

    PRINTF("\r\nPatch-based person detector bring-up\r\n");
    PRINTF("Step 2: init prefix CPU model and suffix NPU model\r\n");

    bool ok = true;

    ok &= ModelContext_Init(&s_prefix_ctx,
                            "prefix_cpu",
                            g_prefix_model_data,
                            g_prefix_model_data_len,
                            GetPrefixCpuOpsResolver(),
                            s_prefix_arena,
                            sizeof(s_prefix_arena));

    ok &= ModelContext_Init(&s_suffix_ctx,
                            "suffix_npu",
                            g_suffix_model_data,
                            g_suffix_model_data_len,
                            GetSuffixNpuOpsResolver(),
                            s_suffix_arena,
                            sizeof(s_suffix_arena));

    if (!ok)
    {
        PRINTF("ERROR: model init failed\r\n");
        while (1)
        {
        }
    }

    if (!CheckAllTensorShapes())
    {
        PRINTF("ERROR: tensor shape/type check failed\r\n");
        while (1)
        {
        }
    }

PRINTF("\r\nStep 2 OK: both models initialized successfully\r\n");

PatchPersonTiming timing;

PRINTF("\r\nRun patch-based person detector once\r\n");

if (!RunPatchPersonPipelineOnce(&s_prefix_ctx,
                                &s_suffix_ctx,
                                &timing))
{
    PRINTF("ERROR: pipeline failed\r\n");
    while (1)
    {
    }
}

PrintPipelineTimingSummary(&timing);

PRINTF("\r\nPipeline run completed\r\n");

while (1)
{
}

    while (1)
    {
    }
}