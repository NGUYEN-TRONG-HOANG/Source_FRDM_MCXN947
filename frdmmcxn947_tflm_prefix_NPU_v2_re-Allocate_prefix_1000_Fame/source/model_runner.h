#pragma once

#include <stdint.h>
#include <stddef.h>

#include "tensorflow/lite/c/common.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"

typedef struct
{
    const char *name;

    const unsigned char *model_data;
    unsigned int model_len;

    uint8_t *arena;
    size_t arena_size;

    const tflite::Model *model;
    tflite::MicroInterpreter *interpreter;

    alignas(tflite::MicroInterpreter)
    uint8_t interpreter_storage[sizeof(tflite::MicroInterpreter)];

    TfLiteTensor *input;
    TfLiteTensor *output;

    size_t arena_used;
} ModelContext;

bool ModelContext_Init(ModelContext *ctx,
                       const char *name,
                       const unsigned char *model_data,
                       unsigned int model_len,
                       tflite::MicroOpResolver &resolver,
                       uint8_t *arena,
                       size_t arena_size);

bool ModelContext_Invoke(ModelContext *ctx);

void ModelContext_PrintTensorInfo(const ModelContext *ctx);

bool ModelContext_CheckTensorShape(const TfLiteTensor *t,
                                   int d0,
                                   int d1,
                                   int d2,
                                   int d3,
                                   const char *name);


bool ModelContext_InitEx(ModelContext *ctx,
                         const char *name,
                         const unsigned char *model_data,
                         unsigned int model_len,
                         tflite::MicroOpResolver &resolver,
                         uint8_t *arena,
                         size_t arena_size,
                         bool verbose);