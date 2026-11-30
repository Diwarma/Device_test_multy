################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
/home/diana/Work/HS_dev/CDC_Standalone/Appli/Src/system_stm32h7rsxx.c 

OBJS += \
./Drivers/CMSIS/system_stm32h7rsxx.o 

C_DEPS += \
./Drivers/CMSIS/system_stm32h7rsxx.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/CMSIS/system_stm32h7rsxx.o: /home/diana/Work/HS_dev/CDC_Standalone/Appli/Src/system_stm32h7rsxx.c Drivers/CMSIS/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32H7S3xx -DUSE_FULL_LL_DRIVER -DUSBPD_PORT_COUNT=1 -D_SNK -DUSBPDCORE_LIB_NO_PD -DTCPP0203_SUPPORT -D_RTOS -DosCMSIS=0x20001U -c -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/RTOS2/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/STM32H7RSxx_Nucleo -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/BSP/Components/tcpp0203 -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Core/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Drivers/CMSIS/Include -I../../../../../../../../Drivers/BSP/STM32H7RSxx_Nucleo -I../../.././../../../../../Drivers/BSP/Components/tcpp0203 -I../../../../../../../../Drivers/STM32H7RSxx_HAL_Driver/Inc -I../../../../../../../../Drivers/STM32H7RSxx_HAL_Driver/Inc/Legacy -I../../../../../../../../Middlewares/ST/STM32_USBPD_Library/Core/inc -I../../../../../../../../Middlewares/ST/STM32_USBPD_Library/Devices/STM32H7RSXX/inc -I../../../../../../../../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../../../../../../../../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../../../../../../../../Drivers/CMSIS/Device/ST/STM32H7RSxx/Include -I../../../../../../../../Drivers/CMSIS/Include -I/home/diana/STM32Cube/Repository/STM32Cube_FW_H7RS_V1.3.0/Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-CMSIS

clean-Drivers-2f-CMSIS:
	-$(RM) ./Drivers/CMSIS/system_stm32h7rsxx.cyclo ./Drivers/CMSIS/system_stm32h7rsxx.d ./Drivers/CMSIS/system_stm32h7rsxx.o ./Drivers/CMSIS/system_stm32h7rsxx.su

.PHONY: clean-Drivers-2f-CMSIS

