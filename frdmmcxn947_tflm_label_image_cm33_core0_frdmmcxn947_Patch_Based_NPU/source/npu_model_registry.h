#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    const unsigned char *data;
    unsigned int len;
    const char *input_name;
    const char *output_name;
    int input_count;
} npu_model_desc_t;

extern const npu_model_desc_t g_prefix_patch_model;
extern const npu_model_desc_t g_all_npu_suffix_models[35];

#ifdef __cplusplus
}
#endif