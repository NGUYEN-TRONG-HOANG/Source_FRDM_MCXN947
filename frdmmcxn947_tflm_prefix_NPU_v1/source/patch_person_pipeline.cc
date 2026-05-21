#include "patch_person_pipeline.h"

#include <string.h>

#include "fsl_debug_console.h"
#include "timer.h"

#include "patch_person_config.h"
#include "patch_plan.h"
#include "patch_image.h"
#include "test_image_128x160_bgr.h"
#include "detection_decode.h"

static Detection s_detections[MAX_DETECTIONS];

bool RunPatchPersonPipelineOnce(ModelContext *prefix_ctx,
                                ModelContext *suffix_ctx,
                                PatchPersonTiming *timing)
{
    int8_t *prefix_input  = prefix_ctx->input->data.int8;
    int8_t *prefix_output = prefix_ctx->output->data.int8;

    int8_t *suffix_input  = suffix_ctx->input->data.int8;
    int8_t *suffix_output = suffix_ctx->output->data.int8;

    memset(timing, 0, sizeof(PatchPersonTiming));

    // suffix_input chính là stitched stem.
    // Không cấp stitched_stem riêng.
    memset(suffix_input,
           SUFFIX_INPUT_ZP,
           STEM_H * STEM_W * STEM_C);

    int total_copied_bytes = 0;

    for (int p = 0; p < 4; ++p)
    {
        const patch_region_t *r = &kPatchPlan[p];

        // Không cấp patch_buf riêng.
        // prefix_input tensor chính là patch buffer.
        CopyPatchBgrU8ToPrefixInput(g_test_image_bgr_u8,
                                    prefix_input,
                                    r);

        uint32_t t0 = TIMER_GetTimeInUS();

        if (!ModelContext_Invoke(prefix_ctx))
        {
            PRINTF("ERROR: prefix invoke failed at patch %d\r\n", p);
            return false;
        }

        uint32_t t1 = TIMER_GetTimeInUS();

        StitchPrefixToSuffixInput(prefix_output,
                                  suffix_input,
                                  r);

        uint32_t t2 = TIMER_GetTimeInUS();

        timing->prefix_total_us += (t1 - t0);
        timing->stitch_total_us += (t2 - t1);

        const int valid_h = r->ly1 - r->ly0;
        const int valid_w = r->lx1 - r->lx0;
        total_copied_bytes += valid_h * valid_w * STEM_C;
    }

    if (total_copied_bytes != STEM_H * STEM_W * STEM_C)
    {
        PRINTF("ERROR: stitched bytes mismatch. got=%d expected=%d\r\n",
               total_copied_bytes,
               STEM_H * STEM_W * STEM_C);
        return false;
    }

    uint32_t t3 = TIMER_GetTimeInUS();

    if (!ModelContext_Invoke(suffix_ctx))
    {
        PRINTF("ERROR: suffix invoke failed\r\n");
        return false;
    }

    uint32_t t4 = TIMER_GetTimeInUS();

    timing->suffix_us = t4 - t3;

    uint32_t t5 = TIMER_GetTimeInUS();

    int before_nms = DecodeDetections(suffix_output,
                                      s_detections,
                                      MAX_DETECTIONS);

    int after_nms = ApplyNms(s_detections,
                             before_nms,
                             DET_NMS_IOU);

    uint32_t t6 = TIMER_GetTimeInUS();

    timing->decode_us = t6 - t5;

    timing->detections_before_nms = before_nms;
    timing->detections_after_nms = after_nms;

    timing->total_us =
        timing->prefix_total_us +
        timing->stitch_total_us +
        timing->suffix_us +
        timing->decode_us;

    PrintDetections(s_detections, after_nms);

    return true;
}