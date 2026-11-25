################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
/home/diana/Загрузки/CDC_Standalone/Boot/Src/extmem_manager.c \
/home/diana/Загрузки/CDC_Standalone/Boot/Src/main.c \
/home/diana/Загрузки/CDC_Standalone/Boot/Src/stm32h7rsxx_hal_msp.c \
/home/diana/Загрузки/CDC_Standalone/Boot/Src/stm32h7rsxx_it.c \
../Application/User/syscalls.c \
../Application/User/sysmem.c 

OBJS += \
./Application/User/extmem_manager.o \
./Application/User/main.o \
./Application/User/stm32h7rsxx_hal_msp.o \
./Application/User/stm32h7rsxx_it.o \
./Application/User/syscalls.o \
./Application/User/sysmem.o 

C_DEPS += \
./Application/User/extmem_manager.d \
./Application/User/main.d \
./Application/User/stm32h7rsxx_hal_msp.d \
./Application/User/stm32h7rsxx_it.d \
./Application/User/syscalls.d \
./Application/User/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Application/User/extmem_manager.o: /home/diana/Загрузки/CDC_Standalone/Boot/Src/extmem_manager.c Application/User/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -c -I../../../Boot/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/boot -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sal -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/nor_sfdp -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/psram -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sdcard -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/user -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/main.o: /home/diana/Загрузки/CDC_Standalone/Boot/Src/main.c Application/User/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -c -I../../../Boot/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/boot -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sal -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/nor_sfdp -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/psram -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sdcard -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/user -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/stm32h7rsxx_hal_msp.o: /home/diana/Загрузки/CDC_Standalone/Boot/Src/stm32h7rsxx_hal_msp.c Application/User/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -c -I../../../Boot/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/boot -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sal -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/nor_sfdp -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/psram -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sdcard -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/user -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/stm32h7rsxx_it.o: /home/diana/Загрузки/CDC_Standalone/Boot/Src/stm32h7rsxx_it.c Application/User/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -c -I../../../Boot/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/boot -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sal -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/nor_sfdp -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/psram -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sdcard -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/user -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Application/User/%.o Application/User/%.su Application/User/%.cyclo: ../Application/User/%.c Application/User/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -c -I../../../Boot/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/boot -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sal -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/nor_sfdp -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/psram -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/sdcard -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_ExtMem_Manager/user -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application-2f-User

clean-Application-2f-User:
	-$(RM) ./Application/User/extmem_manager.cyclo ./Application/User/extmem_manager.d ./Application/User/extmem_manager.o ./Application/User/extmem_manager.su ./Application/User/main.cyclo ./Application/User/main.d ./Application/User/main.o ./Application/User/main.su ./Application/User/stm32h7rsxx_hal_msp.cyclo ./Application/User/stm32h7rsxx_hal_msp.d ./Application/User/stm32h7rsxx_hal_msp.o ./Application/User/stm32h7rsxx_hal_msp.su ./Application/User/stm32h7rsxx_it.cyclo ./Application/User/stm32h7rsxx_it.d ./Application/User/stm32h7rsxx_it.o ./Application/User/stm32h7rsxx_it.su ./Application/User/syscalls.cyclo ./Application/User/syscalls.d ./Application/User/syscalls.o ./Application/User/syscalls.su ./Application/User/sysmem.cyclo ./Application/User/sysmem.d ./Application/User/sysmem.o ./Application/User/sysmem.su

.PHONY: clean-Application-2f-User

