/* Copyright 2019 The TensorFlow Authors. All Rights Reserved.
   Copyright 2021-2023 NXP

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
==============================================================================*/

/* File modified by NXP. Changes are described in file
   /middleware/eiq/tensorflow-lite/readme.txt in section "Release notes" */

#include <assert.h>

#include "tensorflow/lite/micro/kernels/micro_ops.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_op_resolver.h"
#include "tensorflow/lite/schema/schema_generated.h"

#include "fsl_debug_console.h"
#include "model.h"
#include "model_data.h"

static const tflite::Model* s_model = nullptr;
static tflite::MicroInterpreter* s_interpreter = nullptr;

extern tflite::MicroOpResolver &MODEL_GetOpsResolver();

// An area of memory to use for input, output, and intermediate arrays.
// (Can be adjusted based on the model needs.)
#ifdef TENSORARENA_NONCACHE
static uint8_t s_tensorArena[kTensorArenaSize] __ALIGNED(16) __attribute__((section("NonCacheable")));
#elif defined(TENSORARENA_DATA)
static uint8_t s_tensorArena[kTensorArenaSize] __ALIGNED(16) __attribute__((section(".tensordata")));
#else
static uint8_t s_tensorArena[kTensorArenaSize] __ALIGNED(16);
#endif

static uint32_t s_tensorArenaSizeUsed = 0;

/* =========================
 * Debug helpers for static inference
 * ========================= */
#define ENABLE_OUTPUT_TENSOR_DUMP 1
#define OUTPUT_TENSOR_DUMP_COUNT  32

#if ENABLE_OUTPUT_TENSOR_DUMP
static bool s_outputDumpDone = false;

static const char* TensorTypeName(TfLiteType type)
{
    switch (type)
    {
        case kTfLiteNoType:    return "NoType";
        case kTfLiteFloat32:   return "Float32";
        case kTfLiteInt32:     return "Int32";
        case kTfLiteUInt8:     return "UInt8";
        case kTfLiteInt64:     return "Int64";
        case kTfLiteString:    return "String";
        case kTfLiteBool:      return "Bool";
        case kTfLiteInt16:     return "Int16";
        case kTfLiteComplex64: return "Complex64";
        case kTfLiteInt8:      return "Int8";
        default:               return "Unknown";
    }
}

static int GetTensorElementCount(const TfLiteTensor* tensor)
{
    if ((tensor == nullptr) || (tensor->dims == nullptr))
    {
        return 0;
    }

    int count = 1;
    for (int i = 0; i < tensor->dims->size; i++)
    {
        count *= tensor->dims->data[i];
    }
    return count;
}

static void DumpTensorShape(const TfLiteTensor* tensor, int index)
{
    int scale_x1000000 = (int)(tensor->params.scale * 1000000.0f);

    PRINTF("Output[%d]: type=%s, bytes=%d, zero_point=%d, scale_x1e6=%d, dims=",
           index,
           TensorTypeName(tensor->type),
           tensor->bytes,
           tensor->params.zero_point,
           scale_x1000000);

    if (tensor->dims != nullptr)
    {
        for (int i = 0; i < tensor->dims->size; i++)
        {
            PRINTF("%d", tensor->dims->data[i]);
            if (i < tensor->dims->size - 1)
            {
                PRINTF("x");
            }
        }
    }
    PRINTF("\r\n");
}

static void DumpTensorData(const TfLiteTensor* tensor, int index, int dumpCount)
{
    int totalCount = GetTensorElementCount(tensor);
    int count = (dumpCount < totalCount) ? dumpCount : totalCount;

    if (count <= 0)
    {
        PRINTF("Output[%d] has no data.\r\n", index);
        return;
    }

    switch (tensor->type)
    {
        case kTfLiteInt8:
            PRINTF("Output[%d] first %d values (int8): ", index, count);
            for (int i = 0; i < count; i++)
            {
                PRINTF("%d ", (int)tensor->data.int8[i]);
            }
            PRINTF("\r\n");
            break;

        case kTfLiteUInt8:
            PRINTF("Output[%d] first %d values (uint8): ", index, count);
            for (int i = 0; i < count; i++)
            {
                PRINTF("%u ", (unsigned int)tensor->data.uint8[i]);
            }
            PRINTF("\r\n");
            break;

        case kTfLiteInt16:
            PRINTF("Output[%d] first %d values (int16): ", index, count);
            for (int i = 0; i < count; i++)
            {
                PRINTF("%d ", (int)tensor->data.i16[i]);
            }
            PRINTF("\r\n");
            break;

        case kTfLiteInt32:
            PRINTF("Output[%d] first %d values (int32): ", index, count);
            for (int i = 0; i < count; i++)
            {
                PRINTF("%ld ", (long)tensor->data.i32[i]);
            }
            PRINTF("\r\n");
            break;

        case kTfLiteFloat32:
            // Không dùng %f trên embedded, in float * 1000 cho an toàn
            PRINTF("Output[%d] first %d values (float x1000): ", index, count);
            for (int i = 0; i < count; i++)
            {
                int scaled = (int)(tensor->data.f[i] * 1000.0f);
                PRINTF("%d ", scaled);
            }
            PRINTF("\r\n");
            break;

        default:
            PRINTF("Output[%d] dump not supported for tensor type %s\r\n",
                   index,
                   TensorTypeName(tensor->type));
            break;
    }
}

static void DumpAllOutputTensors(void)
{
    if ((s_model == nullptr) || (s_interpreter == nullptr))
    {
        PRINTF("Tensor dump skipped: model or interpreter is null.\r\n");
        return;
    }

    const auto* subgraphs = s_model->subgraphs();
    if ((subgraphs == nullptr) || (subgraphs->size() <= 0))
    {
        PRINTF("Tensor dump skipped: no subgraph found.\r\n");
        return;
    }

    const auto* subgraph = subgraphs->Get(0);
    if ((subgraph == nullptr) || (subgraph->outputs() == nullptr))
    {
        PRINTF("Tensor dump skipped: no output tensor list found.\r\n");
        return;
    }

    int outputCount = subgraph->outputs()->size();
    PRINTF("Number of output tensors: %d\r\n", outputCount);

    for (int i = 0; i < outputCount; i++)
    {
        TfLiteTensor* outputTensor = s_interpreter->output(i);
        if (outputTensor == nullptr)
        {
            PRINTF("Output[%d] is null\r\n", i);
            continue;
        }

        DumpTensorShape(outputTensor, i);
        DumpTensorData(outputTensor, i, OUTPUT_TENSOR_DUMP_COUNT);
    }
}
#endif

status_t MODEL_Init(void)
{
    s_model = tflite::GetModel(model_data);
    if (s_model->version() != TFLITE_SCHEMA_VERSION)
    {
        PRINTF("Model provided is schema version %d not equal "
               "to supported version %d!\r\n",
               s_model->version(), TFLITE_SCHEMA_VERSION);
        return kStatus_Fail;
    }

    tflite::MicroOpResolver &micro_op_resolver = MODEL_GetOpsResolver();

    static tflite::MicroInterpreter static_interpreter(
        s_model, micro_op_resolver, s_tensorArena, kTensorArenaSize);
    s_interpreter = &static_interpreter;

    TfLiteStatus allocate_status = s_interpreter->AllocateTensors();

    PRINTF("Tensor arena size: %u bytes\r\n", (unsigned)kTensorArenaSize);
    PRINTF("Tensor arena used: %u bytes\r\n", (unsigned)s_interpreter->arena_used_bytes());
    PRINTF("Tensor arena free: %u bytes\r\n",
       (unsigned)(kTensorArenaSize - s_interpreter->arena_used_bytes()));

    if (allocate_status != kTfLiteOk)
    {
        PRINTF("AllocateTensors() failed!\r\n");
        return kStatus_Fail;
    }

    s_tensorArenaSizeUsed = s_interpreter->arena_used_bytes();

#if (defined(CPU_MIMXRT798SGAWAR_hifi4) || defined(CPU_MIMXRT798SGFOA_hifi4) || defined(CPU_MIMXRT798SGAWBR_hifi4) || defined(CPU_MIMXRT798SGFOB_hifi4))
    PRINTF("Hifi4 DSP Frequency: %d MHz\r\n", CLOCK_GetFreq(kCLOCK_Hifi4CpuClk)/1000000);
#elif  (defined(CPU_MIMXRT798SGAWAR_hifi1) || defined(CPU_MIMXRT798SGFOA_hifi1) || defined(CPU_MIMXRT798SGAWBR_hifi1) || defined(CPU_MIMXRT798SGFOB_hifi1))
    PRINTF("Hifi1 DSP Frequency: %d MHz\r\n", CLOCK_GetFreq(kCLOCK_Hifi1CpuClk)/1000000);
#elif (defined(CPU_MIMXRT685SFAWBR_dsp) || defined(CPU_MIMXRT685SFFOB_dsp) || defined(CPU_MIMXRT685SFVKB_dsp) || defined(CPU_MIMXRT685SVFVKB_dsp) ||(defined(CPU_MIMXRT595SFAWC_dsp) || defined(CPU_MIMXRT595SFFOC_dsp)))
    PRINTF("DSP Frequency: %d MHz\r\n", CLOCK_GetFreq(kCLOCK_DspCpuClk)/1000000);
#elif (defined(CPU_MIMXRT2662AVJ7A) || defined(CPU_MIMXRT2662AVM7A) || defined(CPU_MIMXRT2662CVJ8A) || defined(CPU_MIMXRT2662CVL8A) || defined(CPU_MIMXRT2662CVM8A) || defined(CPU_MIMXRT2662DVJAA) || defined(CPU_MIMXRT2662DVLAA) || defined(CPU_MIMXRT2662DVMAA) || defined(CPU_MIMXRT2662XVJ78A) || defined(CPU_MIMXRT2662XVL8A) || defined(CPU_MIMXRT2662XVM8A))
    PRINTF("Core/NPU Frequency: %d MHz\r\n", 12000000/1000000);
#else
    PRINTF("Core/NPU Frequency: %d MHz\r\n", CLOCK_GetFreq(kCLOCK_CoreSysClk)/1000000);
#endif

    PRINTF("TensorArena Addr: 0x%x - 0x%x\r\n", s_tensorArena, s_tensorArena + kTensorArenaSize);
    PRINTF("TensorArena Size: Total 0x%x (%d B); Used 0x%x (%d B)\r\n",
           kTensorArenaSize, kTensorArenaSize, s_tensorArenaSizeUsed, s_tensorArenaSizeUsed);
    PRINTF("Model Addr: 0x%x - 0x%x\r\n", model_data, model_data + sizeof(model_data));
    PRINTF("Model Size: 0x%x (%d B)\r\n", sizeof(model_data), sizeof(model_data));
    PRINTF("Total Size Used: %d B (Model (%d B) + TensorArena (%d B))\r\n",
           (sizeof(model_data) + s_tensorArenaSizeUsed), sizeof(model_data), s_tensorArenaSizeUsed);

    return kStatus_Success;
}

status_t MODEL_RunInference(void)
{
    if (s_interpreter->Invoke() != kTfLiteOk)
    {
        PRINTF("Invoke failed!\r\n");
        return kStatus_Fail;
    }

#if ENABLE_OUTPUT_TENSOR_DUMP
    if (!s_outputDumpDone)
    {
        PRINTF("----- RAW OUTPUT TENSOR DUMP BEGIN -----\r\n");
        DumpAllOutputTensors();
        PRINTF("----- RAW OUTPUT TENSOR DUMP END -----\r\n");
        s_outputDumpDone = true;
    }
#endif

    return kStatus_Success;
}

uint8_t* GetTensorData(TfLiteTensor* tensor, tensor_dims_t* dims, tensor_type_t* type)
{
    switch (tensor->type)
    {
        case kTfLiteFloat32:
            *type = kTensorType_FLOAT32;
            break;
        case kTfLiteUInt8:
            *type = kTensorType_UINT8;
            break;
        case kTfLiteInt8:
            *type = kTensorType_INT8;
            break;
        default:
            assert(!"Unknown input/output tensor data type!");
    };

    dims->size = tensor->dims->size;
    assert(dims->size <= MAX_TENSOR_DIMS);
    for (int i = 0; i < tensor->dims->size; i++)
    {
        dims->data[i] = tensor->dims->data[i];
    }

    return tensor->data.uint8;
}

uint8_t* MODEL_GetInputTensorData(tensor_dims_t* dims, tensor_type_t* type)
{
    TfLiteTensor* inputTensor = s_interpreter->input(0);
    return GetTensorData(inputTensor, dims, type);
}

uint8_t* MODEL_GetOutputTensorData(tensor_dims_t* dims, tensor_type_t* type)
{
    TfLiteTensor* outputTensor = s_interpreter->output(0);
    return GetTensorData(outputTensor, dims, type);
}

void MODEL_ConvertInput(uint8_t* data, tensor_dims_t* dims, tensor_type_t type)
{
    int size = dims->data[2] * dims->data[1] * dims->data[3];

    switch (type)
    {
        case kTensorType_UINT8:
            break;

        case kTensorType_INT8:
            for (int i = size - 1; i >= 0; i--)
            {
                reinterpret_cast<int8_t*>(data)[i] =
                    static_cast<int>(data[i]) - 127;
            }
            break;

        case kTensorType_FLOAT32:
            for (int i = size - 1; i >= 0; i--)
            {
                reinterpret_cast<float*>(data)[i] =
                    (static_cast<int>(data[i]) - MODEL_INPUT_MEAN) / MODEL_INPUT_STD;
            }
            break;

        default:
            assert(!"Unknown input tensor data type!");
    }
}

const char* MODEL_GetModelName(void)
{
    return MODEL_NAME;
}

int MODEL_GetInputTensorCount(void)
{
    return s_interpreter->inputs_size();
}

uint8_t *MODEL_GetInputTensorDataByIndex(
    int inputIndex,
    tensor_dims_t *dims,
    tensor_type_t *type
)
{
    TfLiteTensor *tensor = s_interpreter->input(inputIndex);

    dims->size = tensor->dims->size;

    for (int i = 0; i < tensor->dims->size; i++)
    {
        dims->data[i] = tensor->dims->data[i];
    }

    switch (tensor->type)
    {
        case kTfLiteInt8:
            *type = kTensorType_INT8;
            break;

        case kTfLiteUInt8:
            *type = kTensorType_UINT8;
            break;

        case kTfLiteFloat32:
            *type = kTensorType_FLOAT32;
            break;

        default:
            /*
             * Project này không có kTensorType_NONE.
             * Gán tạm UINT8 để tránh compile error.
             * Trường hợp này không nên xảy ra vì model input là INT8.
             */
            PRINTF("Unsupported tensor type: %d\r\n", tensor->type);
            *type = kTensorType_UINT8;
            break;
    }

    return tensor->data.uint8;
}
