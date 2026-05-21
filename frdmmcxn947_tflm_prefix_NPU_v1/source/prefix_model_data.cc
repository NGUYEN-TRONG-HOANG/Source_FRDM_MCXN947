#include "prefix_model_data.h"

// Header này là file do neutron-converter sinh ra.
// Chỉ include trong file này, không include ở nơi khác.
#include "prefix_patch_model_66x82_int8_npu.h"

const unsigned char *g_prefix_model_data = model_data;
const unsigned int g_prefix_model_data_len = MODEL_SIZE;