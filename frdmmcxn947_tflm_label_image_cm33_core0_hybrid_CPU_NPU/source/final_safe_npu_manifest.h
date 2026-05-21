#ifndef FINAL_SAFE_NPU_MANIFEST_H_
#define FINAL_SAFE_NPU_MANIFEST_H_

#include <stdint.h>

#define FINAL_SAFE_NPU_MODEL_COUNT 30

typedef struct {
    int32_t step;
    const char* model_id;
    const char* input_tensor;
    const char* output_tensor;
    const char* npu_tflite_file;
} final_safe_npu_step_t;

static const final_safe_npu_step_t FINAL_SAFE_NPU_STEPS[FINAL_SAFE_NPU_MODEL_COUNT] = {
    {0, "G00_s21_to_p1", "s21", "p1", "G00_s21_to_p1_int8_npu.tflite"},
    {1, "seg01_s21_to_s30dw", "s21", "s30dw", "seg01_s21_to_s30dw_int8_npu.tflite"},
    {2, "seg02_s30dw_to_s30", "s30dw", "s30", "seg02_s30dw_to_s30_int8_npu.tflite"},
    {3, "seg03_s30_to_s31dw", "s30", "s31dw", "seg03_s30_to_s31dw_int8_npu.tflite"},
    {4, "seg04_s31dw_to_s31", "s31dw", "s31", "seg04_s31dw_to_s31_int8_npu.tflite"},
    {5, "seg05_s31_to_s32dw", "s31", "s32dw", "seg05_s31_to_s32dw_int8_npu.tflite"},
    {6, "seg06_s32dw_to_s32", "s32dw", "s32", "seg06_s32dw_to_s32_int8_npu.tflite"},
    {7, "G02_s32_to_p2", "s32", "p2", "G02_s32_to_p2_int8_npu.tflite"},
    {8, "seg08_s32_to_s40dw", "s32", "s40dw", "seg08_s32_to_s40dw_int8_npu.tflite"},
    {9, "seg09_s40dw_to_s40", "s40dw", "s40", "seg09_s40dw_to_s40_int8_npu.tflite"},
    {10, "seg10_s40_to_s41dw", "s40", "s41dw", "seg10_s40_to_s41dw_int8_npu.tflite"},
    {11, "seg11_s41dw_to_s41", "s41dw", "s41", "seg11_s41dw_to_s41_int8_npu.tflite"},
    {12, "G04_s41_to_p3", "s41", "p3", "G04_s41_to_p3_int8_npu.tflite"},
    {13, "G05_add123_to_red", "add123", "red", "G05_add123_to_red_int8_npu.tflite"},
    {14, "seg16_red_to_s1dw", "red", "s1dw", "seg16_red_to_s1dw_int8_npu.tflite"},
    {15, "seg17_s1dw_to_s1", "s1dw", "s1", "seg17_s1dw_to_s1_int8_npu.tflite"},
    {16, "seg18_s1_to_o1", "s1", "o1", "seg18_s1_to_o1_int8_npu.tflite"},
    {17, "seg19_red_to_s2adw", "red", "s2adw", "seg19_red_to_s2adw_int8_npu.tflite"},
    {18, "seg20_s2adw_to_s2a", "s2adw", "s2a", "seg20_s2adw_to_s2a_int8_npu.tflite"},
    {19, "seg21_s2a_to_s2bdw", "s2a", "s2bdw", "seg21_s2a_to_s2bdw_int8_npu.tflite"},
    {20, "seg22_s2bdw_to_s2b", "s2bdw", "s2b", "seg22_s2bdw_to_s2b_int8_npu.tflite"},
    {21, "seg23_s2b_to_o2", "s2b", "o2", "seg23_s2b_to_o2_int8_npu.tflite"},
    {22, "seg24_red_to_s3adw", "red", "s3adw", "seg24_red_to_s3adw_int8_npu.tflite"},
    {23, "seg25_s3adw_to_s3a", "s3adw", "s3a", "seg25_s3adw_to_s3a_int8_npu.tflite"},
    {24, "seg26_s3a_to_s3bdw", "s3a", "s3bdw", "seg26_s3a_to_s3bdw_int8_npu.tflite"},
    {25, "seg27_s3bdw_to_s3b", "s3bdw", "s3b", "seg27_s3bdw_to_s3b_int8_npu.tflite"},
    {26, "seg28_s3b_to_s3cdw", "s3b", "s3cdw", "seg28_s3b_to_s3cdw_int8_npu.tflite"},
    {27, "seg29_s3cdw_to_s3c", "s3cdw", "s3c", "seg29_s3cdw_to_s3c_int8_npu.tflite"},
    {28, "seg30_s3c_to_o3", "s3c", "o3", "seg30_s3c_to_o3_int8_npu.tflite"},
    {29, "G09_sppadd_to_out", "sppadd", "out", "G09_sppadd_to_out_int8_npu.tflite"},
};

#endif // FINAL_SAFE_NPU_MANIFEST_H_
