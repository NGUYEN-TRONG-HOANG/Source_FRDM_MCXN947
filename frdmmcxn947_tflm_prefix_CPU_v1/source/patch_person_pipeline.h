#pragma once

#include <stdint.h>
#include "model_runner.h"

typedef struct
{
    uint32_t prefix_total_us;
    uint32_t stitch_total_us;
    uint32_t suffix_us;
    uint32_t decode_us;
    uint32_t total_us;

    int detections_before_nms;
    int detections_after_nms;
} PatchPersonTiming;

bool RunPatchPersonPipelineOnce(ModelContext *prefix_ctx,
                                ModelContext *suffix_ctx,
                                PatchPersonTiming *timing);