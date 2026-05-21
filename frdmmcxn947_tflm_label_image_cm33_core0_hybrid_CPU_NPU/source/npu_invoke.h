#ifndef NPU_INVOKE_H_
#define NPU_INVOKE_H_

#include <stdint.h>
#include "tensorflow/lite/core/c/common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    const unsigned char *model_data;
    unsigned int model_size;
    const char *name;
    unsigned int expected_input_bytes;
    unsigned int expected_output_bytes;
} npu_model_t;

int npu_invoke_init(void);

int invoke_npu_model(const npu_model_t *model_info,
                     const int8_t *input_data,
                     int8_t *output_data,
                     unsigned int output_capacity_bytes);

typedef void (*npu_fill_input_cb_t)(TfLiteTensor *input, void *user);
typedef void (*npu_consume_output_cb_t)(const TfLiteTensor *output, void *user);

int invoke_npu_model_direct_io(const npu_model_t *model_info,
                               npu_fill_input_cb_t fill_input,
                               npu_consume_output_cb_t consume_output,
                               void *user);

/*
 * Runtime TensorArena report helpers.
 */
const void *npu_get_arena_addr(void);
unsigned int npu_get_arena_size(void);
unsigned int npu_get_arena_max_used(void);
const char *npu_get_arena_max_model(void);
void npu_reset_arena_max_used(void);
void npu_print_arena_report(void);

#ifdef __cplusplus
}
#endif

#endif /* NPU_INVOKE_H_ */