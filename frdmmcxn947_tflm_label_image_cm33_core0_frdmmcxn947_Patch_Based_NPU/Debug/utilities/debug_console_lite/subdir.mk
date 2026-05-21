################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../utilities/debug_console_lite/fsl_debug_console.c 

C_DEPS += \
./utilities/debug_console_lite/fsl_debug_console.d 

OBJS += \
./utilities/debug_console_lite/fsl_debug_console.o 


# Each subdirectory must supply rules for building sources it contributes
utilities/debug_console_lite/%.o: ../utilities/debug_console_lite/%.c utilities/debug_console_lite/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__NEWLIB__ -DCPU_MCXN947VDF -DCPU_MCXN947VDF_cm33 -DCPU_MCXN947VDF_cm33_core0 -DMCUXPRESSO_SDK -DSDK_DEBUGCONSOLE_UART -DARM_MATH_CM33 -D__FPU_PRESENT=1 -DSDK_DEBUGCONSOLE=1 -DMCUX_META_BUILD -DMCXN947_cm33_core0_SERIES -DTF_LITE_STATIC_MEMORY -DKERNELS_OPTIMIZED_FOR_SPEED -DCR_INTEGER_PRINTF -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\source" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\drivers" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\CMSIS" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\CMSIS\m-profile" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\device" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\device\periph" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\utilities" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\component\lists" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\utilities\str" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\utilities\debug_console_lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\component\uart" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\neutron\common\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\neutron\driver\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite\third_party\flatbuffers\include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite\third_party\gemmlowp" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite\third_party\kissfft" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite\third_party\ruy" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite\third_party\cmsis_nn" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\eiq\tensorflow-lite\third_party\cmsis_nn\Include" -I"D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\board" -O3 -fno-common -g3 -gdwarf-4 -Wall -mcpu=cortex-m33 -c -ffunction-sections -fdata-sections -fno-builtin -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\source\mcux_config.h" -imacros "D:\NXP\Project_Workspace\frdmmcxn947_tflm_label_image_cm33_core0_frdmmcxn947_Patch_Based_NPU\source\mcuxsdk_version.h" -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-utilities-2f-debug_console_lite

clean-utilities-2f-debug_console_lite:
	-$(RM) ./utilities/debug_console_lite/fsl_debug_console.d ./utilities/debug_console_lite/fsl_debug_console.o

.PHONY: clean-utilities-2f-debug_console_lite

