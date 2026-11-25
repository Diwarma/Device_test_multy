################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.c \
/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.c \
/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.c 

OBJS += \
./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.o \
./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.o \
./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.o 

C_DEPS += \
./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.d \
./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.d \
./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.o: /home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.c Drivers/BSP/STM32H7RSxx_Nucleo/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -DUSE_FULL_LL_DRIVER -DUSBPD_PORT_COUNT=1 -D_SNK -DUSBPDCORE_LIB_NO_PD -DTCPP0203_SUPPORT -c -I../../../Appli/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Core/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -I"/home/diana/Загрузки/CDC_Standalone/STM32CubeIDE/Appli/Middlewares/STM32_USB_Device_Library" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.o: /home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.c Drivers/BSP/STM32H7RSxx_Nucleo/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -DUSE_FULL_LL_DRIVER -DUSBPD_PORT_COUNT=1 -D_SNK -DUSBPDCORE_LIB_NO_PD -DTCPP0203_SUPPORT -c -I../../../Appli/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Core/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -I"/home/diana/Загрузки/CDC_Standalone/STM32CubeIDE/Appli/Middlewares/STM32_USB_Device_Library" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.o: /home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.c Drivers/BSP/STM32H7RSxx_Nucleo/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -DUSE_FULL_LL_DRIVER -DUSBPD_PORT_COUNT=1 -D_SNK -DUSBPDCORE_LIB_NO_PD -DTCPP0203_SUPPORT -c -I../../../Appli/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Core/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -I"/home/diana/Загрузки/CDC_Standalone/STM32CubeIDE/Appli/Middlewares/STM32_USB_Device_Library" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-STM32H7RSxx_Nucleo

clean-Drivers-2f-BSP-2f-STM32H7RSxx_Nucleo:
	-$(RM) ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.cyclo ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.d ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.o ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo.su ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.cyclo ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.d ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.o ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_bus.su ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.cyclo ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.d ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.o ./Drivers/BSP/STM32H7RSxx_Nucleo/stm32h7rsxx_nucleo_usbpd_pwr.su

.PHONY: clean-Drivers-2f-BSP-2f-STM32H7RSxx_Nucleo

