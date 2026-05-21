#include "hybrid_prefix.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "hybrid_config.h"
#include "hybrid_debug.h"
#include "npu_invoke.h"
#include "npu_models.h"

#ifndef PRINTF
#define PRINTF printf
#endif

#ifndef PREFIX_PRINT_S21_STATS
#define PREFIX_PRINT_S21_STATS 0
#endif

#ifndef PREFIX_CLEAR_S21_BEFORE_STITCH
#define PREFIX_CLEAR_S21_BEFORE_STITCH 0
#endif

#define IMAGE_W 160
#define IMAGE_H 128
#define IMAGE_C 3

#define PREFIX_IN_H 52
#define PREFIX_IN_W 60
#define PREFIX_IN_C 3

#define PREFIX_OUT_H 13
#define PREFIX_OUT_W 15
#define PREFIX_OUT_C 36

#define PATCH_ROWS 4
#define PATCH_COLS 4
#define NUM_PATCHES (PATCH_ROWS * PATCH_COLS)

#define VALID_IMG_H (IMAGE_H / PATCH_ROWS)
#define VALID_IMG_W (IMAGE_W / PATCH_COLS)

#define HALO_Y ((PREFIX_IN_H - VALID_IMG_H) / 2)
#define HALO_X ((PREFIX_IN_W - VALID_IMG_W) / 2)

#define S21_H 32
#define S21_W 40
#define S21_C 36

#define VALID_OUT_H (S21_H / PATCH_ROWS)
#define VALID_OUT_W (S21_W / PATCH_COLS)

#define SRC_CROP_Y 2
#define SRC_CROP_X 2

typedef struct
{
    const uint8_t *image_rgb888;
    int8_t *s21_out;
    int patch_id;
} prefix_ctx_t;

static void fill_prefix_input_from_flash_rgb888(TfLiteTensor *input, void *user)
{
    prefix_ctx_t *ctx = (prefix_ctx_t *)user;

    if (ctx == NULL || input == NULL || input->data.int8 == NULL)
    {
        return;
    }

    int8_t *dst = input->data.int8;

    const int patch_r = ctx->patch_id / PATCH_COLS;
    const int patch_c = ctx->patch_id % PATCH_COLS;

    const int base_y = patch_r * VALID_IMG_H - HALO_Y;
    const int base_x = patch_c * VALID_IMG_W - HALO_X;

    int16_t y_map[PREFIX_IN_H];
    int16_t x_map[PREFIX_IN_W];

    for (int y = 0; y < PREFIX_IN_H; ++y)
    {
        int sy = base_y + y;

        if (sy < 0)
        {
            sy = 0;
        }

        if (sy >= IMAGE_H)
        {
            sy = IMAGE_H - 1;
        }

        y_map[y] = (int16_t)sy;
    }

    for (int x = 0; x < PREFIX_IN_W; ++x)
    {
        int sx = base_x + x;

        if (sx < 0)
        {
            sx = 0;
        }

        if (sx >= IMAGE_W)
        {
            sx = IMAGE_W - 1;
        }

        x_map[x] = (int16_t)sx;
    }

    for (int y = 0; y < PREFIX_IN_H; ++y)
    {
        const uint8_t *row = ctx->image_rgb888 + ((int)y_map[y] * IMAGE_W * IMAGE_C);

        for (int x = 0; x < PREFIX_IN_W; ++x)
        {
            const uint8_t *src = row + ((int)x_map[x] * IMAGE_C);
            const int dst_base = ((y * PREFIX_IN_W + x) * PREFIX_IN_C);

            dst[dst_base + 0] = (int8_t)((int32_t)src[0] - 128);
            dst[dst_base + 1] = (int8_t)((int32_t)src[1] - 128);
            dst[dst_base + 2] = (int8_t)((int32_t)src[2] - 128);
        }
    }
}

static void stitch_prefix_output_to_s21(const TfLiteTensor *output, void *user)
{
    prefix_ctx_t *ctx = (prefix_ctx_t *)user;

    if (ctx == NULL || output == NULL || output->data.int8 == NULL)
    {
        return;
    }

    if (output->dims == NULL || output->dims->size != 4)
    {
        PRINTF("[PREFIX][ERR] output dims invalid\r\n");
        return;
    }

    const int out_n = output->dims->data[0];
    const int out_h = output->dims->data[1];
    const int out_w = output->dims->data[2];
    const int out_c = output->dims->data[3];

    if (out_n != 1 ||
        out_h != PREFIX_OUT_H ||
        out_w != PREFIX_OUT_W ||
        out_c != PREFIX_OUT_C)
    {
        PRINTF("[PREFIX][ERR] output shape mismatch: got [%d,%d,%d,%d], expected [1,%d,%d,%d]\r\n",
               out_n,
               out_h,
               out_w,
               out_c,
               PREFIX_OUT_H,
               PREFIX_OUT_W,
               PREFIX_OUT_C);
        return;
    }

    const int patch_r = ctx->patch_id / PATCH_COLS;
    const int patch_c = ctx->patch_id % PATCH_COLS;

    const int dst_y0 = patch_r * VALID_OUT_H;
    const int dst_x0 = patch_c * VALID_OUT_W;

    const int8_t *src = output->data.int8;
    int8_t *dst = ctx->s21_out;

    const int row_bytes = VALID_OUT_W * S21_C;

    for (int y = 0; y < VALID_OUT_H; ++y)
    {
        const int sy = SRC_CROP_Y + y;
        const int dy = dst_y0 + y;

        const int src_base = ((sy * out_w + SRC_CROP_X) * out_c);
        const int dst_base = ((dy * S21_W + dst_x0) * S21_C);

        memcpy(dst + dst_base, src + src_base, row_bytes);
    }
}

int hybrid_prefix_run_image_to_s21(const uint8_t *image_rgb888,
                                   int8_t *s21_out)
{
    if (image_rgb888 == NULL || s21_out == NULL)
    {
        PRINTF("[PREFIX][ERR] null input/output\r\n");
        return -1;
    }

#if PREFIX_CLEAR_S21_BEFORE_STITCH
    memset(s21_out, 0, S21_BYTES);
#endif

    prefix_ctx_t ctx;
    ctx.image_rgb888 = image_rgb888;
    ctx.s21_out = s21_out;
    ctx.patch_id = 0;

    for (int p = 0; p < NUM_PATCHES; ++p)
    {
        ctx.patch_id = p;

        int ret = invoke_npu_model_direct_io(&NPU_PREFIX,
                                             fill_prefix_input_from_flash_rgb888,
                                             stitch_prefix_output_to_s21,
                                             &ctx);
        if (ret != 0)
        {
            PRINTF("[PREFIX][ERR] patch=%d failed ret=%d\r\n", p, ret);
            return ret;
        }
    }

#if PREFIX_PRINT_S21_STATS
    print_i8_stats("s21_from_prefix", s21_out, S21_BYTES);
#endif

    return 0;
}
