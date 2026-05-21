#pragma once

#include <stdint.h>
#include <stddef.h>

#include "model_runner.h"

typedef struct
{
    uint32_t prefix_allocate_us;
    uint32_t prefix_total_us;
    uint32_t stitch_total_us;
    uint32_t suffix_us;
    uint32_t decode_us;
    uint32_t total_us;

    int detections_before_nms;
    int detections_after_nms;
} PatchPersonTiming;

// Bản cũ: dùng prefix_ctx riêng, arena riêng.
// Có thể giữ lại để so sánh baseline.
bool RunPatchPersonPipelineOnce(ModelContext *prefix_ctx,
                                ModelContext *suffix_ctx,
                                PatchPersonTiming *timing);

// Bản mới: semi-overlay.
// Prefix model A được AllocateTensors lại mỗi frame
// trên vùng overlay nằm trong B/suffix arena.
bool RunPatchPersonPipelineOnce_OverlayPrefix(ModelContext *suffix_ctx,
                                              uint8_t *prefix_overlay_arena,
                                              size_t prefix_overlay_arena_size,
                                              PatchPersonTiming *timing,
                                              bool verbose_prefix_init,
                                              bool print_detections);