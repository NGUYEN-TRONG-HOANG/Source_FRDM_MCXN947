#pragma once

#include <stdint.h>
#include "patch_plan.h"

void CopyPatchBgrU8ToPrefixInput(const uint8_t *image_bgr_u8,
                                 int8_t *prefix_input,
                                 const patch_region_t *r);

void PrintU8MinMax(const char *name,
                   const uint8_t *data,
                   int count);

void PrintInt8MinMax(const char *name,
                     const int8_t *data,
                     int count);

void StitchPrefixToSuffixInput(const int8_t *prefix_output,
                               int8_t *suffix_input,
                               const patch_region_t *r);