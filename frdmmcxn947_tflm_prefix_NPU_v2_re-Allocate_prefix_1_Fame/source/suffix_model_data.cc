#include "suffix_model_data.h"

// Chỉ include generated header trong file này.
// Không include suffix_model_stem_64x80_int8_npu.h ở nơi khác.
#include "suffix_model_stem_64x80_int8_npu.h"

const unsigned char *g_suffix_model_data = model_data;
const unsigned int g_suffix_model_data_len = MODEL_SIZE;