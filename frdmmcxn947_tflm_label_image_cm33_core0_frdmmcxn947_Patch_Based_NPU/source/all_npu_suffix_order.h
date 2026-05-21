#ifndef ALL_NPU_SUFFIX_ORDER_H_
#define ALL_NPU_SUFFIX_ORDER_H_

#include <stdint.h>

#define ALL_NPU_SUFFIX_MODEL_COUNT 35

typedef struct {
    int order;
    const char *model_id;
    const char *input_name;
    const char *output_name;
    int input_count;
} all_npu_suffix_order_t;

static const all_npu_suffix_order_t ALL_NPU_SUFFIX_ORDER[ALL_NPU_SUFFIX_MODEL_COUNT] = {
    {0, "G00_s21_to_p1", "s21", "p1", 1},
    {1, "seg01_s21_to_s30dw", "s21", "s30dw", 1},
    {2, "seg02_s30dw_to_s30", "s30dw", "s30", 1},
    {3, "seg03_s30_to_s31dw", "s30", "s31dw", 1},
    {4, "seg04_s31dw_to_s31", "s31dw", "s31", 1},
    {5, "seg05_s31_to_s32dw", "s31", "s32dw", 1},
    {6, "seg06_s32dw_to_s32", "s32dw", "s32", 1},
    {7, "G02_s32_to_p2", "s32", "p2", 1},
    {8, "A13_p1_p2_to_add12", "p1,p2", "add12", 2},
    {9, "seg08_s32_to_s40dw", "s32", "s40dw", 1},
    {10, "seg09_s40dw_to_s40", "s40dw", "s40", 1},
    {11, "seg10_s40_to_s41dw", "s40", "s41dw", 1},
    {12, "seg11_s41dw_to_s41", "s41dw", "s41", 1},
    {13, "G04_s41_to_p3", "s41", "p3", 1},
    {14, "A14_add12_p3_to_add123", "add12,p3", "add123", 2},
    {15, "G05_add123_to_red", "add123", "red", 1},
    {16, "seg16_red_to_s1dw", "red", "s1dw", 1},
    {17, "seg17_s1dw_to_s1", "s1dw", "s1", 1},
    {18, "seg18_s1_to_o1", "s1", "o1", 1},
    {19, "seg19_red_to_s2adw", "red", "s2adw", 1},
    {20, "seg20_s2adw_to_s2a", "s2adw", "s2a", 1},
    {21, "seg21_s2a_to_s2bdw", "s2a", "s2bdw", 1},
    {22, "seg22_s2bdw_to_s2b", "s2bdw", "s2b", 1},
    {23, "seg23_s2b_to_o2", "s2b", "o2", 1},
    {24, "A31_o1_o2_to_sum12", "o1,o2", "sum12", 2},
    {25, "seg24_red_to_s3adw", "red", "s3adw", 1},
    {26, "seg25_s3adw_to_s3a", "s3adw", "s3a", 1},
    {27, "seg26_s3a_to_s3bdw", "s3a", "s3bdw", 1},
    {28, "seg27_s3bdw_to_s3b", "s3bdw", "s3b", 1},
    {29, "seg28_s3b_to_s3cdw", "s3b", "s3cdw", 1},
    {30, "seg29_s3cdw_to_s3c", "s3cdw", "s3c", 1},
    {31, "seg30_s3c_to_o3", "s3c", "o3", 1},
    {32, "A32_sum12_o3_to_sum123", "sum12,o3", "sum123", 2},
    {33, "A33_red_sum123_to_sppadd", "red,sum123", "sppadd", 2},
    {34, "G09_sppadd_to_out", "sppadd", "out", 1},
};

#endif // ALL_NPU_SUFFIX_ORDER_H_
