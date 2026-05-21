// final_safe_pipeline_pseudocode.c
//
// Pseudocode for FRDM-MCXN947 integration.
// Replace invoke_npu_model(...) with your TFLM/Neutron wrapper.

#include <stdint.h>
#include "hybrid_shapes.h"
#include "cpu_add_qparams.h"

void cpu_add_requant_i8(const int8_t *in0, const int8_t *in1, int8_t *out, const cpu_add_qparams_t *q);

// TODO: implement this wrapper in your MCUXpresso/TFLM project.
void invoke_npu_model(const unsigned char *model_data, unsigned int model_len, const int8_t *input, int8_t *output);

static int8_t s21[S21_SIZE];
static int8_t buf72_a[TENSOR_16X20X72_SIZE];
static int8_t buf72_b[TENSOR_16X20X72_SIZE];
static int8_t buf72_c[TENSOR_16X20X72_SIZE];
static int8_t buf72_d[TENSOR_16X20X72_SIZE];
static int8_t buf96_a[TENSOR_16X20X96_SIZE];
static int8_t buf96_b[TENSOR_16X20X96_SIZE];
static int8_t output_det[OUT_SIZE];

void final_safe_hybrid_inference_pseudocode(const int8_t *input_image)
{
    // 0. Prefix patch4x4: input_image -> s21
    // TODO: invoke prefix patch model 16 times and stitch to s21.

    // 1. G00: s21 -> p1 = buf72_a
    // 2. seg01..seg06: s21 -> s32 = buf72_c
    // 3. G02: s32 -> p2 = buf72_b
    cpu_add_requant_i8(buf72_a, buf72_b, buf72_a, &QPARAMS_ADD12);

    // 4. seg08..seg11: s32 -> s41 = buf96_a
    // 5. G04: s41 -> p3 = buf72_b
    cpu_add_requant_i8(buf72_a, buf72_b, buf72_a, &QPARAMS_ADD123);

    // 6. G05: add123 -> red = buf72_c
    // 7. seg16..seg18: red -> o1 = buf72_b
    // 8. seg19..seg23: red -> o2 = buf72_d
    cpu_add_requant_i8(buf72_b, buf72_d, buf72_b, &QPARAMS_SUM12);

    // 9. seg24..seg30: red -> o3 = buf72_d
    cpu_add_requant_i8(buf72_b, buf72_d, buf72_b, &QPARAMS_SUM123);
    cpu_add_requant_i8(buf72_c, buf72_b, buf72_a, &QPARAMS_SPPADD);

    // 10. G09: sppadd = buf72_a -> output_det
}
