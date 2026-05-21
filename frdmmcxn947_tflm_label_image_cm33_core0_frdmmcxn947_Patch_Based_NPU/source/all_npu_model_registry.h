#ifndef ALL_NPU_MODEL_REGISTRY_H_
#define ALL_NPU_MODEL_REGISTRY_H_

#include <stdint.h>
#include <stddef.h>

#define ALL_NPU_SUFFIX_MODEL_COUNT 35

typedef struct {
    const char *name;
    const unsigned char *data;
    unsigned int len;
    const char *input_name;
    const char *output_name;
    int input_count;
} npu_model_desc_t;

extern const npu_model_desc_t g_prefix_patch_model;
extern const npu_model_desc_t g_all_npu_suffix_models[ALL_NPU_SUFFIX_MODEL_COUNT];

#endif // ALL_NPU_MODEL_REGISTRY_H_
