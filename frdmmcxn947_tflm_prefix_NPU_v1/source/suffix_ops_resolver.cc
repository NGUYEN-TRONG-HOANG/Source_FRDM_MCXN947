#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/kernels/micro_ops.h"
#include "tensorflow/lite/micro/kernels/neutron/neutron.h"

tflite::MicroOpResolver &GetSuffixNpuOpsResolver()
{
    static tflite::MicroMutableOpResolver<5> resolver;
    static bool initialized = false;

    if (!initialized)
    {
        resolver.AddPad();
        resolver.AddAveragePool2D();
        resolver.AddSlice();
        resolver.AddConcatenation();

        resolver.AddCustom(tflite::GetString_NEUTRON_GRAPH(),
                           tflite::Register_NEUTRON_GRAPH());

        initialized = true;
    }

    return resolver;
}