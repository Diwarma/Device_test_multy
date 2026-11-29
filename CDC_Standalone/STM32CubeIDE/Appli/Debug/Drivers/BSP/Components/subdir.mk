################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203/tcpp0203.c \
/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203/tcpp0203_reg.c 

OBJS += \
./Drivers/BSP/Components/tcpp0203.o \
./Drivers/BSP/Components/tcpp0203_reg.o 

C_DEPS += \
./Drivers/BSP/Components/tcpp0203.d \
./Drivers/BSP/Components/tcpp0203_reg.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/Components/tcpp0203.o: /home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203/tcpp0203.c Drivers/BSP/Components/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -DUSE_FULL_LL_DRIVER -DUSBPD_PORT_COUNT=1 -D_SNK -DUSBPDCORE_LIB_NO_PD -DTCPP0203_SUPPORT -c -I../../../Appli/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/RTOS2/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Core/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -I"/home/diana/Work/HS_dev/CDC_Standalone/STM32CubeIDE/Appli/Middlewares/STM32_USB_Device_Library" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
Drivers/BSP/Components/tcpp0203_reg.o: /home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203/tcpp0203_reg.c Drivers/BSP/Components/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -DUSE_FULL_LL_DRIVER -DUSBPD_PORT_COUNT=1 -D_SNK -DUSBPDCORE_LIB_NO_PD -DTCPP0203_SUPPORT -c -I../../../Appli/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/RTOS2/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Core/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -I"/home/diana/Work/HS_dev/CDC_Standalone/STM32CubeIDE/Appli/Middlewares/STM32_USB_Device_Library" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-Components

clean-Drivers-2f-BSP-2f-Components:
	-$(RM) ./Drivers/BSP/Components/tcpp0203.cyclo ./Drivers/BSP/Components/tcpp0203.d ./Drivers/BSP/Components/tcpp0203.o ./Drivers/BSP/Components/tcpp0203.su ./Drivers/BSP/Components/tcpp0203_reg.cyclo ./Drivers/BSP/Components/tcpp0203_reg.d ./Drivers/BSP/Components/tcpp0203_reg.o ./Drivers/BSP/Components/tcpp0203_reg.su

.PHONY: clean-Drivers-2f-BSP-2f-Components

