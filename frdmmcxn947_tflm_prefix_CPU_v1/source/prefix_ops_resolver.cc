#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/kernels/micro_ops.h"

tflite::MicroOpResolver &GetPrefixCpuOpsResolver()
{
    static tflite::MicroMutableOpResolver<8> resolver;
    static bool initialized = false;

    if (!initialized)
    {
        resolver.AddConv2D();
        resolver.AddRelu();

        // Dự phòng bring-up. Sau khi chạy ổn thì rút gọn lại.
        resolver.AddReshape();
        resolver.AddPad();
        resolver.AddQuantize();
        resolver.AddDequantize();
        resolver.AddDepthwiseConv2D();
        resolver.AddAdd();

        initialized = true;
    }

    return resolver;
}