################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
Hardware/ATKIMU/%.o: ../Hardware/ATKIMU/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"D:/TI_CCS_THEIA/ccs/tools/compiler/ti-cgt-armllvm_3.2.2.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/22855/workspace_ccstheia/24AI" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware/ATKIMU" -I"C:/Users/22855/workspace_ccstheia/24AI/Debug" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source/third_party/CMSIS/Core/Include" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source" -I"C:/Users/22855/workspace_ccstheia/24AI/Task" -gdwarf-3 -MMD -MP -MF"Hardware/ATKIMU/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


