#include "model.h"

#include "fsl_debug_console.h"

#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/kernels/neutron/neutron.h"

const tflite::MicroOpResolver &MODEL_GetOpsResolver()
{
    static tflite::MicroMutableOpResolver<5> s_microOpResolver;

    static bool initialized = false;

    if (!initialized)
    {
        if (s_microOpResolver.AddConv2D() != kTfLiteOk)
        {
            PRINTF("AddConv2D failed\r\n");
        }

        if (s_microOpResolver.AddSlice() != kTfLiteOk)
        {
            PRINTF("AddSlice failed\r\n");
        }

        if (s_microOpResolver.AddPad() != kTfLiteOk)
        {
            PRINTF("AddPad failed\r\n");
        }

        if (s_microOpResolver.AddConcatenation() != kTfLiteOk)
        {
            PRINTF("AddConcatenation failed\r\n");
        }

        if (s_microOpResolver.AddCustom(
                tflite::GetString_NEUTRON_GRAPH(),
                tflite::Register_NEUTRON_GRAPH()) != kTfLiteOk)
        {
            PRINTF("Add NEUTRON_GRAPH failed\r\n");
        }

        initialized = true;

        PRINTF("Registered ops for stem_patch_full_2x2_int8_npu\r\n");
    }

    return s_microOpResolver;
}
