#pragma once

#include <stdint.h>

#define MAX_DETECTIONS 64

typedef struct
{
    float x1;
    float y1;
    float x2;
    float y2;
    float score;
    int gx;
    int gy;
    int keep;
} Detection;

int DecodeDetections(const int8_t *output,
                     Detection *detections,
                     int max_detections);

int ApplyNms(Detection *detections,
             int num_detections,
             float iou_thresh);

void PrintDetections(const Detection *detections,
                     int num_detections);