#include <stdint.h>
#include <stddef.h>

#include "board_init.h"
#include "fsl_debug_console.h"
#include "timer.h"

#include "model_runner.h"
#include "patch_model_config.h"
#include "patch_person_config.h"
#include "patch_person_pipeline.h"
#include "memory_overlay_utils.h"

#include "suffix_model_data.h"

extern tflite::MicroOpResolver &GetSuffixNpuOpsResolver();

#define PREFIX_OVERLAY_ARENA_BYTES   (64 * 1024)
#define PREFIX_OVERLAY_OFFSET        (0x1000u)

static uint8_t s_suffix_arena[SUFFIX_ARENA_BYTES]
    __attribute__((aligned(16)));

static ModelContext s_suffix_ctx;

static void PrintTwoDigits(uint32_t v)
{
    v %= 100U;

    PRINTF("%u", (unsigned)(v / 10U));
    PRINTF("%u", (unsigned)(v % 10U));
}

static void PrintPipelineTimingSummary(const PatchPersonTiming *t)
{
    PRINTF("\r\nPipeline summary\r\n");

    PRINTF("prefix alloc = %u us\r\n", (unsigned)t->prefix_allocate_us);
    PRINTF("prefix total = %u us\r\n", (unsigned)t->prefix_total_us);
    PRINTF("stitch total = %u us\r\n", (unsigned)t->stitch_total_us);
    PRINTF("suffix NPU   = %u us\r\n", (unsigned)t->suffix_us);
    PRINTF("decode+NMS   = %u us\r\n", (unsigned)t->decode_us);
    PRINTF("end-to-end   = %u us\r\n", (unsigned)t->total_us);

    if (t->total_us > 0U)
    {
        uint32_t fps_x100 = 100000000U / t->total_us;

        PRINTF("approx FPS   = %u.",
               (unsigned)(fps_x100 / 100U));

        PrintTwoDigits(fps_x100 % 100U);

        PRINTF("\r\n");
    }

    PRINTF("detections before NMS = %d\r\n",
           t->detections_before_nms);

    PRINTF("detections after  NMS = %d\r\n",
           t->detections_after_nms);
}

static bool CheckSuffixTensorShapes(void)
{
    bool ok = true;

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

static void DumpSuffixArenaLayout(void)
{
    uint8_t *arena_base = s_suffix_arena;
    uint8_t *arena_end  = s_suffix_arena + sizeof(s_suffix_arena);

    uint8_t *b_input =
        (uint8_t *)s_suffix_ctx.input->data.int8;

    uint8_t *b_output =
        (uint8_t *)s_suffix_ctx.output->data.int8;

    PRINTF("\r\nSuffix arena layout:\r\n");

    PRINTF("B arena base = 0x%08X\r\n",
           (unsigned)(uintptr_t)arena_base);

    PRINTF("B arena end  = 0x%08X\r\n",
           (unsigned)(uintptr_t)arena_end);

    PRINTF("B arena size = %u\r\n",
           (unsigned)sizeof(s_suffix_arena));

    PRINTF("B arena used = %u\r\n",
           (unsigned)s_suffix_ctx.arena_used);

    PRINTF("B input ptr  = 0x%08X bytes=%u offset=%u\r\n",
           (unsigned)(uintptr_t)b_input,
           (unsigned)s_suffix_ctx.input->bytes,
           (unsigned)((uintptr_t)b_input - (uintptr_t)arena_base));

    PRINTF("B output ptr = 0x%08X bytes=%u offset=%u\r\n",
           (unsigned)(uintptr_t)b_output,
           (unsigned)s_suffix_ctx.output->bytes,
           (unsigned)((uintptr_t)b_output - (uintptr_t)arena_base));
}

static bool CheckOverlayCandidate(const char *name,
                                  uint8_t *candidate,
                                  size_t candidate_size)
{
    MemRange overlay = MakeRange(candidate, candidate_size);

    MemRange b_arena = MakeRange(s_suffix_arena,
                                 sizeof(s_suffix_arena));

    MemRange b_input = MakeRange(s_suffix_ctx.input->data.int8,
                                 s_suffix_ctx.input->bytes);

    MemRange b_output = MakeRange(s_suffix_ctx.output->data.int8,
                                  s_suffix_ctx.output->bytes);

    PRINTF("\r\nCheck overlay candidate: %s\r\n", name);

    PRINTF("overlay start = 0x%08X\r\n",
           (unsigned)overlay.start);

    PRINTF("overlay end   = 0x%08X\r\n",
           (unsigned)overlay.end);

    PRINTF("overlay size  = %u\r\n",
           (unsigned)candidate_size);

    if (overlay.start < b_arena.start || overlay.end > b_arena.end)
    {
        PRINTF("ERROR: overlay is not fully inside B arena\r\n");
        return false;
    }

    if (RangesOverlap(overlay, b_input))
    {
        PRINTF("ERROR: overlay overlaps B input tensor\r\n");
        return false;
    }

    if (RangesOverlap(overlay, b_output))
    {
        PRINTF("ERROR: overlay overlaps B output tensor\r\n");
        return false;
    }

    if (((uintptr_t)candidate & 0x0FU) != 0U)
    {
        PRINTF("ERROR: overlay is not 16-byte aligned\r\n");
        return false;
    }

    PRINTF("Overlay candidate basic check OK\r\n");

    return true;
}

static uint8_t *GetPrefixOverlayArenaCandidate(void)
{
    uintptr_t arena_base = (uintptr_t)s_suffix_arena;

    uintptr_t candidate =
        AlignUpUintPtr(arena_base + PREFIX_OVERLAY_OFFSET, 16U);

    return (uint8_t *)candidate;
}

int main(void)
{
    BOARD_Init();
    TIMER_Init();

    PRINTF("\r\nPatch-based person detector bring-up\r\n");
    PRINTF("Step 2: init suffix NPU model only, prefix NPU uses overlay\r\n");

    bool ok = true;

    ok &= ModelContext_Init(&s_suffix_ctx,
                            "suffix_npu",
                            g_suffix_model_data,
                            g_suffix_model_data_len,
                            GetSuffixNpuOpsResolver(),
                            s_suffix_arena,
                            sizeof(s_suffix_arena));

    if (!ok)
    {
        PRINTF("ERROR: suffix model init failed\r\n");

        while (1)
        {
        }
    }

    if (!CheckSuffixTensorShapes())
    {
        PRINTF("ERROR: suffix tensor shape/type check failed\r\n");

        while (1)
        {
        }
    }

    PRINTF("\r\nStep 2 OK: suffix model initialized successfully\r\n");

    DumpSuffixArenaLayout();

    uint8_t *prefix_overlay_arena =
        GetPrefixOverlayArenaCandidate();

    if (!CheckOverlayCandidate("prefix_overlay_in_B_gap_output_input",
                               prefix_overlay_arena,
                               PREFIX_OVERLAY_ARENA_BYTES))
    {
        PRINTF("ERROR: bad prefix overlay candidate\r\n");

        while (1)
        {
        }
    }


PRINTF("\r\nRun multi-frame overlay test\r\n");

const int kNumFrames = 1000;

uint64_t sum_prefix_alloc_us = 0;
uint64_t sum_prefix_total_us = 0;
uint64_t sum_stitch_total_us = 0;
uint64_t sum_suffix_us = 0;
uint64_t sum_decode_us = 0;
uint64_t sum_total_us = 0;

uint32_t min_total_us = 0xFFFFFFFFu;
uint32_t max_total_us = 0;

int bad_detection_count = 0;

uint32_t test_t0 = TIMER_GetTimeInUS();

for (int frame = 0; frame < kNumFrames; ++frame)
{
    PatchPersonTiming timing;

    if (!RunPatchPersonPipelineOnce_OverlayPrefix(&s_suffix_ctx,
                                                  prefix_overlay_arena,
                                                  PREFIX_OVERLAY_ARENA_BYTES,
                                                  &timing))
    {
        PRINTF("ERROR: overlay pipeline failed at frame %d\r\n", frame);

        while (1)
        {
        }
    }

    if (timing.stitch_total_us > 10000U)
    {
        PRINTF("WARNING: frame %d abnormal stitch_total_us=%u\r\n",
                frame,
                (unsigned)timing.stitch_total_us);
    }

    sum_prefix_alloc_us += timing.prefix_allocate_us;
    sum_prefix_total_us += timing.prefix_total_us;
    sum_stitch_total_us += timing.stitch_total_us;
    sum_suffix_us += timing.suffix_us;
    sum_decode_us += timing.decode_us;
    sum_total_us += timing.total_us;

    if (timing.total_us < min_total_us)
    {
        min_total_us = timing.total_us;
    }

    if (timing.total_us > max_total_us)
    {
        max_total_us = timing.total_us;
    }

    if (timing.detections_after_nms != 4)
    {
        bad_detection_count++;
        PRINTF("WARNING: frame %d detections_after_nms=%d\r\n",
               frame,
               timing.detections_after_nms);
    }

    if ((frame % 100) == 0)
    {
        PRINTF("Frame %d OK, total_us=%u, det_after_nms=%d\r\n",
               frame,
               (unsigned)timing.total_us,
               timing.detections_after_nms);
    }
}

uint32_t test_t1 = TIMER_GetTimeInUS();

uint64_t measured_wall_us = (uint32_t)(test_t1 - test_t0);

uint32_t avg_prefix_alloc_us =
    (uint32_t)(sum_prefix_alloc_us / (uint64_t)kNumFrames);

uint32_t avg_prefix_total_us =
    (uint32_t)(sum_prefix_total_us / (uint64_t)kNumFrames);

uint32_t avg_stitch_total_us =
    (uint32_t)(sum_stitch_total_us / (uint64_t)kNumFrames);

uint32_t avg_suffix_us =
    (uint32_t)(sum_suffix_us / (uint64_t)kNumFrames);

uint32_t avg_decode_us =
    (uint32_t)(sum_decode_us / (uint64_t)kNumFrames);

uint32_t avg_total_us =
    (uint32_t)(sum_total_us / (uint64_t)kNumFrames);

uint32_t avg_total_check =
    avg_prefix_alloc_us +
    avg_prefix_total_us +
    avg_stitch_total_us +
    avg_suffix_us +
    avg_decode_us;

PRINTF("\r\nMulti-frame overlay test finished: %d frames OK\r\n", kNumFrames);

PRINTF("\r\nAverage timing over %d frames:\r\n", kNumFrames);
PRINTF("avg prefix alloc = %u us\r\n", (unsigned)avg_prefix_alloc_us);
PRINTF("avg prefix total = %u us\r\n", (unsigned)avg_prefix_total_us);
PRINTF("avg stitch total = %u us\r\n", (unsigned)avg_stitch_total_us);
PRINTF("avg suffix NPU   = %u us\r\n", (unsigned)avg_suffix_us);
PRINTF("avg decode+NMS   = %u us\r\n", (unsigned)avg_decode_us);
PRINTF("avg end-to-end   = %u us\r\n", (unsigned)avg_total_us);
PRINTF("avg total check  = %u us\r\n", (unsigned)avg_total_check);

PRINTF("min end-to-end   = %u us\r\n", (unsigned)min_total_us);
PRINTF("max end-to-end   = %u us\r\n", (unsigned)max_total_us);

if (avg_total_us > 0)
{
    uint32_t fps_x100 = 100000000U / avg_total_us;

    PRINTF("avg FPS by timing = %u.",
           (unsigned)(fps_x100 / 100U));
    PrintTwoDigits(fps_x100 % 100U);
    PRINTF("\r\n");
}

PRINTF("bad detection frames = %d / %d\r\n",
       bad_detection_count,
       kNumFrames);

PRINTF("wall time measured around loop = %u us\r\n",
       (unsigned)measured_wall_us);

while (1)
{
}

}
