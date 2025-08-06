################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
MPU6050/%.o: ../MPU6050/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"E:/Work/TI/ccs/ccs/tools/compiler/ti-cgt-armllvm_3.2.2.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"C:/Users/SuYan/Desktop/M03507_CCS-master" -I"C:/Users/SuYan/Desktop/M03507_CCS-master/MyCode" -I"C:/Users/SuYan/Desktop/M03507_CCS-master/MPU6050" -I"C:/Users/SuYan/Desktop/M03507_CCS-master/Debug" -I"E:/Work/TI/ccs/mspm0_sdk_2_01_00_03/source/third_party/CMSIS/Core/Include" -I"E:/Work/TI/ccs/mspm0_sdk_2_01_00_03/source" -gdwarf-3 -MMD -MP -MF"MPU6050/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


