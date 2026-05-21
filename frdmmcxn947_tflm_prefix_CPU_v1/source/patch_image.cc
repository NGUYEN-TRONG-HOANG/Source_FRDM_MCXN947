#include "patch_image.h"

#include <string.h>
#include "fsl_debug_console.h"
#include "patch_person_config.h"

void CopyPatchBgrU8ToPrefixInput(const uint8_t *image_bgr_u8,
                                 int8_t *prefix_input,
                                 const patch_region_t *r)
{
    const int patch_h = r->iy1 - r->iy0;
    const int patch_w = r->ix1 - r->ix0;

    // Với patch plan hiện tại, mọi patch đều đúng 66x82.
    // memset này để an toàn nếu sau này patch nhỏ hơn.
    memset(prefix_input,
           PREFIX_INPUT_ZP,
           PREFIX_INPUT_H * PREFIX_INPUT_W * PREFIX_INPUT_C);

    for (int y = 0; y < patch_h; ++y)
    {
        const int src_y = r->iy0 + y;

        const uint8_t *src = image_bgr_u8 +
            ((src_y * MODEL_IMAGE_W + r->ix0) * MODEL_IMAGE_C);

        int8_t *dst = prefix_input +
            ((y * PREFIX_INPUT_W) * PREFIX_INPUT_C);

        const int row_bytes = patch_w * MODEL_IMAGE_C;

        for (int i = 0; i < row_bytes; ++i)
        {
            int v = (int)src[i] - 128;
            dst[i] = (int8_t)v;
        }
    }
}

void PrintU8MinMax(const char *name,
                   const uint8_t *data,
                   int count)
{
    uint8_t mn = data[0];
    uint8_t mx = data[0];

    for (int i = 1; i < count; ++i)
    {
        if (data[i] < mn)
        {
            mn = data[i];
        }

        if (data[i] > mx)
        {
            mx = data[i];
        }
    }

    PRINTF("%s min=%u max=%u count=%d\r\n",
           name,
           (unsigned)mn,
           (unsigned)mx,
           count);
}

void PrintInt8MinMax(const char *name,
                     const int8_t *data,
                     int count)
{
    int8_t mn = data[0];
    int8_t mx = data[0];

    for (int i = 1; i < count; ++i)
    {
        if (data[i] < mn)
        {
            mn = data[i];
        }

        if (data[i] > mx)
        {
            mx = data[i];
        }
    }

    PRINTF("%s min=", name);

    if (mn < 0)
    {
        PRINTF("-%u", (unsigned)(-mn));
    }
    else
    {
        PRINTF("%u", (unsigned)mn);
    }

    PRINTF(" max=");

    if (mx < 0)
    {
        PRINTF("-%u", (unsigned)(-mx));
    }
    else
    {
        PRINTF("%u", (unsigned)mx);
    }

    PRINTF(" count=%d\r\n", count);
}


void StitchPrefixToSuffixInput(const int8_t *prefix_output,
                               int8_t *suffix_input,
                               const patch_region_t *r)
{
    const int valid_h = r->ly1 - r->ly0;
    const int valid_w = r->lx1 - r->lx0;

    for (int y = 0; y < valid_h; ++y)
    {
        const int src_y = r->ly0 + y;
        const int dst_y = r->oy0 + y;

        const int8_t *src = prefix_output +
            ((src_y * PREFIX_OUTPUT_W + r->lx0) * STEM_C);

        int8_t *dst = suffix_input +
            ((dst_y * STEM_W + r->ox0) * STEM_C);

        memcpy(dst, src, valid_w * STEM_C);
    }
}