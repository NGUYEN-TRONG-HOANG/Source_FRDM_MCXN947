################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CC_SRCS += \
../source/detection_decode.cc \
../source/model_prepare_check.cc \
../source/model_runner.cc \
../source/patch_image.cc \
../source/patch_person_pipeline.cc \
../source/prefix_model_data.cc \
../source/prefix_ops_resolver.cc \
../source/suffix_model_data.cc \
../source/suffix_ops_resolver.cc \
../source/test_image_128x160_bgr.cc 

CPP_SRCS += \
../source/demo_info.cpp \
../source/get_top_n.cpp \
../source/main.cpp \
../source/model.cpp \
../source/model_mobilenet_ops_npu.cpp \
../source/output_postproc.cpp 

C_SRCS += \
../source/image_decode_raw.c \
../source/image_load.c \
../source/semihost_hardfault.c \
../source/timer.c 

CC_DEPS += \
./source/detection_decode.d \
./source/model_prepare_check.d \
./source/model_runner.d \
./source/patch_image.d \
./source/patch_person_pipeline.d \
./source/prefix_model_data.d \
./source/prefix_ops_resolver.d \
./source/suffix_model_data.d \
./source/suffix_ops_resolver.d \
./source/test_image_128x160_bgr.d 

CPP_DEPS += \
./source/demo_info.d \
./source/get_top_n.d \
./source/main.d \
./source/model.d \
./source/model_mobilenet_ops_npu.d \
./source/output_postproc.d 

C_DEPS += \
./source/image_decode_raw.d \
./source/image_load.d \
./source/semihost_hardfault.d \
./source/timer.d 

OBJS += \
./source/demo_info.o \
./source/detection_decode.o \
./source/get_top_n.o \
./source/image_decode_raw.o \
./source/image_load.o \
./source/main.o \
./source/model.o \
./source/model_mobilenet_ops_npu.o \
./source/model_prepare_check.o \
./source/model_runner.o \
./source/output_postproc.o \
./source/patch_image.o \
./source/patch_person_pipeline.o \
./source/prefix_model_data.o \
./source/prefix_ops_resolver.o \
./source/semihost_hardfault.o \
./source/suffix_model_data.o \
./source/suffix_ops_resolver.o \
./source/test_image_128x160_bgr.o \
./source/timer.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.cpp source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -std=gnu++11 -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE_UART -DARM_MATH_CM33 -D__FPU_PRESENT=1 -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXN947_cm33_core0_SERIES -DTF_LITE_STATIC_MEMORY -DKERNELS_OPTIMIZED_FOR_SPEED -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__NEWLIB__ -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\drivers" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\CMSIS" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\CMSIS\m-profile" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\device" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\device\periph" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\component\lists" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities\str" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities\debug_console_lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\component\uart" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\neutron\common\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\neutron\driver\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\flatbuffers\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\gemmlowp" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\kissfft" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\ruy" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\cmsis_nn" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\cmsis_nn\Include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\board" -O0 -fno-common -g3 -gdwarf-4 -Wall -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -fno-rtti -fno-exceptions -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source\mcux_config.h" -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source\mcuxsdk_version.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

source/%.o: ../source/%.cc source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -std=gnu++11 -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE_UART -DARM_MATH_CM33 -D__FPU_PRESENT=1 -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXN947_cm33_core0_SERIES -DTF_LITE_STATIC_MEMORY -DKERNELS_OPTIMIZED_FOR_SPEED -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__NEWLIB__ -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\drivers" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\CMSIS" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\CMSIS\m-profile" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\device" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\device\periph" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\component\lists" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities\str" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities\debug_console_lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\component\uart" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\neutron\common\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\neutron\driver\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\flatbuffers\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\gemmlowp" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\kissfft" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\ruy" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\cmsis_nn" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\cmsis_nn\Include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\board" -O0 -fno-common -g3 -gdwarf-4 -Wall -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -fno-rtti -fno-exceptions -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source\mcux_config.h" -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source\mcuxsdk_version.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__NEWLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE_UART -DARM_MATH_CM33 -D__FPU_PRESENT=1 -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXN947_cm33_core0_SERIES -DTF_LITE_STATIC_MEMORY -DKERNELS_OPTIMIZED_FOR_SPEED -DCR_INTEGER_PRINTF -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\drivers" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\CMSIS" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\CMSIS\m-profile" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\device" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\device\periph" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\component\lists" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities\str" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\utilities\debug_console_lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\component\uart" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\neutron\common\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\neutron\driver\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\flatbuffers\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\gemmlowp" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\kissfft" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\ruy" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\cmsis_nn" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\eiq\tensorflow-lite\third_party\cmsis_nn\Include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\board" -O0 -fno-common -g3 -gdwarf-4 -Wall -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source\mcux_config.h" -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_prefix_NPU_v2_re-Allocate_prefix_1000_Fame\source\mcuxsdk_version.h" -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/demo_info.d ./source/demo_info.o ./source/detection_decode.d ./source/detection_decode.o ./source/get_top_n.d ./source/get_top_n.o ./source/image_decode_raw.d ./source/image_decode_raw.o ./source/image_load.d ./source/image_load.o ./source/main.d ./source/main.o ./source/model.d ./source/model.o ./source/model_mobilenet_ops_npu.d ./source/model_mobilenet_ops_npu.o ./source/model_prepare_check.d ./source/model_prepare_check.o ./source/model_runner.d ./source/model_runner.o ./source/output_postproc.d ./source/output_postproc.o ./source/patch_image.d ./source/patch_image.o ./source/patch_person_pipeline.d ./source/patch_person_pipeline.o ./source/prefix_model_data.d ./source/prefix_model_data.o ./source/prefix_ops_resolver.d ./source/prefix_ops_resolver.o ./source/semihost_hardfault.d ./source/semihost_hardfault.o ./source/suffix_model_data.d ./source/suffix_model_data.o ./source/suffix_ops_resolver.d ./source/suffix_ops_resolver.o ./source/test_image_128x160_bgr.d ./source/test_image_128x160_bgr.o ./source/timer.d ./source/timer.o

.PHONY: clean-source

