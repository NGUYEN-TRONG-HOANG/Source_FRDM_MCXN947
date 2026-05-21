#pragma once

typedef struct
{
    int iy0, iy1;
    int ix0, ix1;

    int ly0, ly1;
    int lx0, lx1;

    int oy0, oy1;
    int ox0, ox1;
} patch_region_t;

static const patch_region_t kPatchPlan[4] =
{
    // patch 0: top-left
    {  0,  66,   0,  82,   0, 32, 0, 40,   0, 32,  0, 40 },

    // patch 1: top-right
    {  0,  66,  78, 160,   0, 32, 1, 41,   0, 32, 40, 80 },

    // patch 2: bottom-left
    { 62, 128,   0,  82,   1, 33, 0, 40,  32, 64,  0, 40 },

    // patch 3: bottom-right
    { 62, 128,  78, 160,   1, 33, 1, 41,  32, 64, 40, 80 },
};