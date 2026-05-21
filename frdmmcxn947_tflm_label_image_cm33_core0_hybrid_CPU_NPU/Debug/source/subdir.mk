################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../source/hybrid_buffers.cpp \
../source/hybrid_debug.cpp \
../source/hybrid_prefix.cpp \
../source/hybrid_profiler.cpp \
../source/hybrid_suffix.cpp \
../source/main.cpp \
../source/memory_probe.cpp \
../source/npu_invoke.cpp \
../source/npu_models.cpp 

C_SRCS += \
../source/cpu_add_requant_i8.c \
../source/final_safe_pipeline_pseudocode.c \
../source/image_decode_raw.c \
../source/mcu_check_pseudocode.c \
../source/semihost_hardfault.c \
../source/timer.c 

CPP_DEPS += \
./source/hybrid_buffers.d \
./source/hybrid_debug.d \
./source/hybrid_prefix.d \
./source/hybrid_profiler.d \
./source/hybrid_suffix.d \
./source/main.d \
./source/memory_probe.d \
./source/npu_invoke.d \
./source/npu_models.d 

C_DEPS += \
./source/cpu_add_requant_i8.d \
./source/final_safe_pipeline_pseudocode.d \
./source/image_decode_raw.d \
./source/mcu_check_pseudocode.d \
./source/semihost_hardfault.d \
./source/timer.d 

OBJS += \
./source/cpu_add_requant_i8.o \
./source/final_safe_pipeline_pseudocode.o \
./source/hybrid_buffers.o \
./source/hybrid_debug.o \
./source/hybrid_prefix.o \
./source/hybrid_profiler.o \
./source/hybrid_suffix.o \
./source/image_decode_raw.o \
./source/main.o \
./source/mcu_check_pseudocode.o \
./source/memory_probe.o \
./source/npu_invoke.o \
./source/npu_models.o \
./source/semihost_hardfault.o \
./source/timer.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__NEWLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE_UART -DARM_MATH_CM33 -D__FPU_PRESENT=1 -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXN947_cm33_core0_SERIES -DTF_LITE_STATIC_MEMORY -DKERNELS_OPTIMIZED_FOR_SPEED -DCR_INTEGER_PRINTF -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\source" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\drivers" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\CMSIS" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\CMSIS\m-profile" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\device" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\device\periph" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\utilities" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\component\lists" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\utilities\str" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\utilities\debug_console_lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\component\uart" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\neutron\common\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\neutron\driver\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\flatbuffers\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\gemmlowp" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\kissfft" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\ruy" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\cmsis_nn" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\cmsis_nn\Include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\board" -O3 -fno-common -g3 -gdwarf-4 -Wall -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\source\mcux_config.h" -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\source\mcuxsdk_version.h" -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

source/%.o: ../source/%.cpp source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -std=gnu++11 -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE_UART -DARM_MATH_CM33 -D__FPU_PRESENT=1 -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXN947_cm33_core0_SERIES -DTF_LITE_STATIC_MEMORY -DKERNELS_OPTIMIZED_FOR_SPEED -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__NEWLIB__ -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\source" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\drivers" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\CMSIS" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\CMSIS\m-profile" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\device" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\device\periph" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\utilities" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\component\lists" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\utilities\str" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\utilities\debug_console_lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\component\uart" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\neutron\common\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\neutron\driver\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\flatbuffers\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\gemmlowp" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\kissfft" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\ruy" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\cmsis_nn" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\eiq\tensorflow-lite\third_party\cmsis_nn\Include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\board" -O3 -fno-common -g3 -gdwarf-4 -Wall -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -fno-rtti -fno-exceptions -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\source\mcux_config.h" -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_hybrid_CPU_NPU\source\mcuxsdk_version.h" -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/cpu_add_requant_i8.d ./source/cpu_add_requant_i8.o ./source/final_safe_pipeline_pseudocode.d ./source/final_safe_pipeline_pseudocode.o ./source/hybrid_buffers.d ./source/hybrid_buffers.o ./source/hybrid_debug.d ./source/hybrid_debug.o ./source/hybrid_prefix.d ./source/hybrid_prefix.o ./source/hybrid_profiler.d ./source/hybrid_profiler.o ./source/hybrid_suffix.d ./source/hybrid_suffix.o ./source/image_decode_raw.d ./source/image_decode_raw.o ./source/main.d ./source/main.o ./source/mcu_check_pseudocode.d ./source/mcu_check_pseudocode.o ./source/memory_probe.d ./source/memory_probe.o ./source/npu_invoke.d ./source/npu_invoke.o ./source/npu_models.d ./source/npu_models.o ./source/semihost_hardfault.d ./source/semihost_hardfault.o ./source/timer.d ./source/timer.o

.PHONY: clean-source

