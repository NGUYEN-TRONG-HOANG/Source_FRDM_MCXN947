/*
 * Copyright 2020-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_debug_console.h"
#include "output_postproc.h"

#ifdef EIQ_GUI_PRINTF
#include "chgui.h"
#endif

static const char* TensorTypeToString(tensor_type_t type)
{
    switch (type)
    {
        case kTensorType_FLOAT32:
            return "FLOAT32";
        case kTensorType_UINT8:
            return "UINT8";
        case kTensorType_INT8:
            return "INT8";
        default:
            return "UNKNOWN";
    }
}

static int GetTensorElementCount(const tensor_dims_t* dims)
{
    int count = 1;
    for (int i = 0; i < dims->size; i++)
    {
        count *= dims->data[i];
    }
    return count;
}

static void PrintTensorShape(const tensor_dims_t* dims)
{
    PRINTF("Output[0] dims=");
    for (int i = 0; i < dims->size; i++)
    {
        PRINTF("%d", dims->data[i]);
        if (i < dims->size - 1)
        {
            PRINTF("x");
        }
    }
    PRINTF("\r\n");
}

static void PrintFirstValues(const uint8_t* data, const tensor_dims_t* dims, tensor_type_t type, int maxCount)
{
    int totalCount = GetTensorElementCount(dims);
    int count = (maxCount < totalCount) ? maxCount : totalCount;

    switch (type)
    {
        case kTensorType_FLOAT32:
        {
            const float* f = reinterpret_cast<const float*>(data);
            PRINTF("Output[0] first %d values (float x1000): ", count);
            for (int i = 0; i < count; i++)
            {
                int scaled = (int)(f[i] * 1000.0f);
                PRINTF("%d ", scaled);
            }
            PRINTF("\r\n");
            break;
        }

        case kTensorType_UINT8:
        {
            const uint8_t* u = reinterpret_cast<const uint8_t*>(data);
            PRINTF("Output[0] first %d values (uint8): ", count);
            for (int i = 0; i < count; i++)
            {
                PRINTF("%u ", (unsigned int)u[i]);
            }
            PRINTF("\r\n");
            break;
        }

        case kTensorType_INT8:
        {
            const int8_t* s = reinterpret_cast<const int8_t*>(data);
            PRINTF("Output[0] first %d values (int8): ", count);
            for (int i = 0; i < count; i++)
            {
                PRINTF("%d ", (int)s[i]);
            }
            PRINTF("\r\n");
            break;
        }

        default:
            PRINTF("Output[0] dump not supported for this tensor type.\r\n");
            break;
    }
}

status_t MODEL_ProcessOutput(const uint8_t* data,
                             const tensor_dims_t* dims,
                             tensor_type_t type,
                             int inferenceTime)
{
    PRINTF("----------------------------------------\r\n");
    PRINTF("     Inference time: %d us\r\n", inferenceTime);
    PRINTF("----------------------------------------\r\n");

    PRINTF("Raw tensor mode - classification postprocess disabled\r\n");
    PRINTF("Output[0] type=%s\r\n", TensorTypeToString(type));
    PrintTensorShape(dims);
    PrintFirstValues(data, dims, type, 18);

#ifdef EIQ_GUI_PRINTF
    GUI_PrintfToBuffer(GUI_X_POS, GUI_Y_POS, "Raw YOLO head0, see UART log");
#endif

    return kStatus_Success;
}
