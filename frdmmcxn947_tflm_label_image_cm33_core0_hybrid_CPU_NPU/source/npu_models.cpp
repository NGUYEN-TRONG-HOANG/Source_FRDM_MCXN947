#include "npu_models.h"
#include "hybrid_config.h"
#include "prefix_qat_until_stage2_1_fullinput_128x160_int8_npu.h"

/*
 * 30 model array headers.
 * Tên file lấy đúng theo log bạn gửi.
 */
#include "G00_s21_to_p1_int8_npu.h"
#include "seg01_s21_to_s30dw_int8_npu.h"
#include "seg02_s30dw_to_s30_int8_npu.h"
#include "seg03_s30_to_s31dw_int8_npu.h"
#include "seg04_s31dw_to_s31_int8_npu.h"
#include "seg05_s31_to_s32dw_int8_npu.h"
#include "seg06_s32dw_to_s32_int8_npu.h"
#include "G02_s32_to_p2_int8_npu.h"
#include "seg08_s32_to_s40dw_int8_npu.h"
#include "seg09_s40dw_to_s40_int8_npu.h"
#include "seg10_s40_to_s41dw_int8_npu.h"
#include "seg11_s41dw_to_s41_int8_npu.h"
#include "G04_s41_to_p3_int8_npu.h"
#include "G05_add123_to_red_int8_npu.h"
#include "seg16_red_to_s1dw_int8_npu.h"
#include "seg17_s1dw_to_s1_int8_npu.h"
#include "seg18_s1_to_o1_int8_npu.h"
#include "seg19_red_to_s2adw_int8_npu.h"
#include "seg20_s2adw_to_s2a_int8_npu.h"
#include "seg21_s2a_to_s2bdw_int8_npu.h"
#include "seg22_s2bdw_to_s2b_int8_npu.h"
#include "seg23_s2b_to_o2_int8_npu.h"
#include "seg24_red_to_s3adw_int8_npu.h"
#include "seg25_s3adw_to_s3a_int8_npu.h"
#include "seg26_s3a_to_s3bdw_int8_npu.h"
#include "seg27_s3bdw_to_s3b_int8_npu.h"
#include "seg28_s3b_to_s3cdw_int8_npu.h"
#include "seg29_s3cdw_to_s3c_int8_npu.h"
#include "seg30_s3c_to_o3_int8_npu.h"
#include "G09_sppadd_to_out_int8_npu.h"

/*
 * Vì header không có shape hint, giai đoạn bring-up:
 * - Chỉ ép check G00 input = S21_BYTES nếu muốn.
 * - Chỉ ép check final G09 output = DET_OUT_BYTES nếu muốn.
 * - Các model trung gian để 0, runtime sẽ tự in input/output bytes thật.
 */

const npu_model_t NPU_PREFIX = {
    prefix_qat_until_stage2_1_fullinput_128x160_int8_npu,
    sizeof(prefix_qat_until_stage2_1_fullinput_128x160_int8_npu),
    "prefix_qat_until_stage2_1",
    9360,
    7020
};

const npu_model_t NPU_G00 = {
    G00_s21_to_p1_int8_npu,
    sizeof(G00_s21_to_p1_int8_npu),
    "G00_s21_to_p1",
    S21_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG01 = {
    seg01_s21_to_s30dw_int8_npu,
    sizeof(seg01_s21_to_s30dw_int8_npu),
    "seg01_s21_to_s30dw",
    S21_BYTES,
    TENSOR_16x20x36_BYTES
};

const npu_model_t NPU_SEG02 = {
    seg02_s30dw_to_s30_int8_npu,
    sizeof(seg02_s30dw_to_s30_int8_npu),
    "seg02_s30dw_to_s30",
    TENSOR_16x20x36_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG03 = {
    seg03_s30_to_s31dw_int8_npu,
    sizeof(seg03_s30_to_s31dw_int8_npu),
    "seg03_s30_to_s31dw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG04 = {
    seg04_s31dw_to_s31_int8_npu,
    sizeof(seg04_s31dw_to_s31_int8_npu),
    "seg04_s31dw_to_s31",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG05 = {
    seg05_s31_to_s32dw_int8_npu,
    sizeof(seg05_s31_to_s32dw_int8_npu),
    "seg05_s31_to_s32dw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG06 = {
    seg06_s32dw_to_s32_int8_npu,
    sizeof(seg06_s32dw_to_s32_int8_npu),
    "seg06_s32dw_to_s32",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_G02 = {
    G02_s32_to_p2_int8_npu,
    sizeof(G02_s32_to_p2_int8_npu),
    "G02_s32_to_p2",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG08 = {
    seg08_s32_to_s40dw_int8_npu,
    sizeof(seg08_s32_to_s40dw_int8_npu),
    "seg08_s32_to_s40dw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG09 = {
    seg09_s40dw_to_s40_int8_npu,
    sizeof(seg09_s40dw_to_s40_int8_npu),
    "seg09_s40dw_to_s40",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x96_BYTES
};

const npu_model_t NPU_SEG10 = {
    seg10_s40_to_s41dw_int8_npu,
    sizeof(seg10_s40_to_s41dw_int8_npu),
    "seg10_s40_to_s41dw",
    TENSOR_16x20x96_BYTES,
    TENSOR_16x20x96_BYTES
};

const npu_model_t NPU_SEG11 = {
    seg11_s41dw_to_s41_int8_npu,
    sizeof(seg11_s41dw_to_s41_int8_npu),
    "seg11_s41dw_to_s41",
    TENSOR_16x20x96_BYTES,
    TENSOR_16x20x96_BYTES
};

const npu_model_t NPU_G04 = {
    G04_s41_to_p3_int8_npu,
    sizeof(G04_s41_to_p3_int8_npu),
    "G04_s41_to_p3",
    TENSOR_16x20x96_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_G05 = {
    G05_add123_to_red_int8_npu,
    sizeof(G05_add123_to_red_int8_npu),
    "G05_add123_to_red",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG16 = {
    seg16_red_to_s1dw_int8_npu,
    sizeof(seg16_red_to_s1dw_int8_npu),
    "seg16_red_to_s1dw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG17 = {
    seg17_s1dw_to_s1_int8_npu,
    sizeof(seg17_s1dw_to_s1_int8_npu),
    "seg17_s1dw_to_s1",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG18 = {
    seg18_s1_to_o1_int8_npu,
    sizeof(seg18_s1_to_o1_int8_npu),
    "seg18_s1_to_o1",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG19 = {
    seg19_red_to_s2adw_int8_npu,
    sizeof(seg19_red_to_s2adw_int8_npu),
    "seg19_red_to_s2adw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG20 = {
    seg20_s2adw_to_s2a_int8_npu,
    sizeof(seg20_s2adw_to_s2a_int8_npu),
    "seg20_s2adw_to_s2a",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG21 = {
    seg21_s2a_to_s2bdw_int8_npu,
    sizeof(seg21_s2a_to_s2bdw_int8_npu),
    "seg21_s2a_to_s2bdw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG22 = {
    seg22_s2bdw_to_s2b_int8_npu,
    sizeof(seg22_s2bdw_to_s2b_int8_npu),
    "seg22_s2bdw_to_s2b",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG23 = {
    seg23_s2b_to_o2_int8_npu,
    sizeof(seg23_s2b_to_o2_int8_npu),
    "seg23_s2b_to_o2",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG24 = {
    seg24_red_to_s3adw_int8_npu,
    sizeof(seg24_red_to_s3adw_int8_npu),
    "seg24_red_to_s3adw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG25 = {
    seg25_s3adw_to_s3a_int8_npu,
    sizeof(seg25_s3adw_to_s3a_int8_npu),
    "seg25_s3adw_to_s3a",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG26 = {
    seg26_s3a_to_s3bdw_int8_npu,
    sizeof(seg26_s3a_to_s3bdw_int8_npu),
    "seg26_s3a_to_s3bdw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG27 = {
    seg27_s3bdw_to_s3b_int8_npu,
    sizeof(seg27_s3bdw_to_s3b_int8_npu),
    "seg27_s3bdw_to_s3b",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG28 = {
    seg28_s3b_to_s3cdw_int8_npu,
    sizeof(seg28_s3b_to_s3cdw_int8_npu),
    "seg28_s3b_to_s3cdw",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG29 = {
    seg29_s3cdw_to_s3c_int8_npu,
    sizeof(seg29_s3cdw_to_s3c_int8_npu),
    "seg29_s3cdw_to_s3c",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_SEG30 = {
    seg30_s3c_to_o3_int8_npu,
    sizeof(seg30_s3c_to_o3_int8_npu),
    "seg30_s3c_to_o3",
    TENSOR_16x20x72_BYTES,
    TENSOR_16x20x72_BYTES
};

const npu_model_t NPU_G09 = {
    G09_sppadd_to_out_int8_npu,
    sizeof(G09_sppadd_to_out_int8_npu),
    "G09_sppadd_to_out",
    TENSOR_16x20x72_BYTES,
    DET_OUT_BYTES
};
