################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"D:/TI_CCS_THEIA/ccs/tools/compiler/ti-cgt-armllvm_3.2.2.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/22855/workspace_ccstheia/24AI" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware/ATKIMU" -I"C:/Users/22855/workspace_ccstheia/24AI/Debug" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source/third_party/CMSIS/Core/Include" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source" -I"C:/Users/22855/workspace_ccstheia/24AI/Task" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-1855881009: ../empty.syscfg
	@echo 'Building file: "$<"'
	@echo 'Invoking: SysConfig'
	"C:/ti/sysconfig_1.19.0/sysconfig_cli.bat" --script "C:/Users/22855/workspace_ccstheia/24AI/empty.syscfg" -o "." -s "D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/.metadata/product.json" --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

device_linker.cmd: build-1855881009 ../empty.syscfg
device.opt: build-1855881009
device.cmd.genlibs: build-1855881009
ti_msp_dl_config.c: build-1855881009
ti_msp_dl_config.h: build-1855881009
Event.dot: build-1855881009

%.o: ./%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"D:/TI_CCS_THEIA/ccs/tools/compiler/ti-cgt-armllvm_3.2.2.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/22855/workspace_ccstheia/24AI" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware/ATKIMU" -I"C:/Users/22855/workspace_ccstheia/24AI/Debug" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source/third_party/CMSIS/Core/Include" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source" -I"C:/Users/22855/workspace_ccstheia/24AI/Task" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

startup_mspm0g350x_ticlang.o: D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source/ti/devices/msp/m0p/startup_system_files/ticlang/startup_mspm0g350x_ticlang.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Building file: "$<"'
	@echo 'Invoking: Arm Compiler'
	"D:/TI_CCS_THEIA/ccs/tools/compiler/ti-cgt-armllvm_3.2.2.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O2 -I"C:/Users/22855/workspace_ccstheia/24AI" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware" -I"C:/Users/22855/workspace_ccstheia/24AI/Hardware/ATKIMU" -I"C:/Users/22855/workspace_ccstheia/24AI/Debug" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source/third_party/CMSIS/Core/Include" -I"D:/TI_CCS_THEIA/mspm0_sdk_2_01_00_03/source" -I"C:/Users/22855/workspace_ccstheia/24AI/Task" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


