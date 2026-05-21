#pragma once

#define MODEL_IMAGE_H        128
#define MODEL_IMAGE_W        160
#define MODEL_IMAGE_C        3

#define PREFIX_INPUT_H       66
#define PREFIX_INPUT_W       82
#define PREFIX_INPUT_C       3

#define PREFIX_OUTPUT_H      33
#define PREFIX_OUTPUT_W      41
#define PREFIX_OUTPUT_C      18

#define STEM_H               64
#define STEM_W               80
#define STEM_C               18

#define DET_GRID_H           16
#define DET_GRID_W           20
#define DET_OUT_CH           6

#define PREFIX_INPUT_SCALE   1.0f
#define PREFIX_INPUT_ZP      0

#define PREFIX_OUTPUT_SCALE  0.0188735518604517f
#define PREFIX_OUTPUT_ZP     (-128)

#define SUFFIX_INPUT_SCALE   0.0188735518604517f
#define SUFFIX_INPUT_ZP      (-128)

#define SUFFIX_OUTPUT_SCALE  0.047909218817949295f
#define SUFFIX_OUTPUT_ZP     92

#define DET_CONF_THRESH      0.45f
#define DET_NMS_IOU          0.45f