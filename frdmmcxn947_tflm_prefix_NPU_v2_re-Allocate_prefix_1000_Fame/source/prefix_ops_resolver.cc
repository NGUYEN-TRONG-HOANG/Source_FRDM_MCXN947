#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/kernels/micro_ops.h"
#include "tensorflow/lite/micro/kernels/neutron/neutron.h"

tflite::MicroOpResolver &GetPrefixNpuOpsResolver()
{
    static tflite::MicroMutableOpResolver<2> resolver;
    static bool initialized = false;

    if (!initialized)
    {
        resolver.AddSlice();

        resolver.AddCustom(tflite::GetString_NEUTRON_GRAPH(),
                           tflite::Register_NEUTRON_GRAPH());

        initialized = true;
    }

    return resolver;
}