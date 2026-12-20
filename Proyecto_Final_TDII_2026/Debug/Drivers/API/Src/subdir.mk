################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/API/Src/API_App.c \
../Drivers/API/Src/API_Bluetooth.c \
../Drivers/API/Src/API_Debounce.c \
../Drivers/API/Src/API_Delay.c \
../Drivers/API/Src/API_Display.c \
../Drivers/API/Src/API_GPIO.c \
../Drivers/API/Src/API_Temperatura.c \
../Drivers/API/Src/API_Ventilador.c 

OBJS += \
./Drivers/API/Src/API_App.o \
./Drivers/API/Src/API_Bluetooth.o \
./Drivers/API/Src/API_Debounce.o \
./Drivers/API/Src/API_Delay.o \
./Drivers/API/Src/API_Display.o \
./Drivers/API/Src/API_GPIO.o \
./Drivers/API/Src/API_Temperatura.o \
./Drivers/API/Src/API_Ventilador.o 

C_DEPS += \
./Drivers/API/Src/API_App.d \
./Drivers/API/Src/API_Bluetooth.d \
./Drivers/API/Src/API_Debounce.d \
./Drivers/API/Src/API_Delay.d \
./Drivers/API/Src/API_Display.d \
./Drivers/API/Src/API_GPIO.d \
./Drivers/API/Src/API_Temperatura.d \
./Drivers/API/Src/API_Ventilador.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/API/Src/%.o Drivers/API/Src/%.su Drivers/API/Src/%.cyclo: ../Drivers/API/Src/%.c Drivers/API/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F413xx -c -I../Core/Inc -I"C:/Users/Lenovo/STM32CubeIDE/workspace_1.19.0/Proyecto_Final_TDII_2026/Drivers/API/Inc" -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-API-2f-Src

clean-Drivers-2f-API-2f-Src:
	-$(RM) ./Drivers/API/Src/API_App.cyclo ./Drivers/API/Src/API_App.d ./Drivers/API/Src/API_App.o ./Drivers/API/Src/API_App.su ./Drivers/API/Src/API_Bluetooth.cyclo ./Drivers/API/Src/API_Bluetooth.d ./Drivers/API/Src/API_Bluetooth.o ./Drivers/API/Src/API_Bluetooth.su ./Drivers/API/Src/API_Debounce.cyclo ./Drivers/API/Src/API_Debounce.d ./Drivers/API/Src/API_Debounce.o ./Drivers/API/Src/API_Debounce.su ./Drivers/API/Src/API_Delay.cyclo ./Drivers/API/Src/API_Delay.d ./Drivers/API/Src/API_Delay.o ./Drivers/API/Src/API_Delay.su ./Drivers/API/Src/API_Display.cyclo ./Drivers/API/Src/API_Display.d ./Drivers/API/Src/API_Display.o ./Drivers/API/Src/API_Display.su ./Drivers/API/Src/API_GPIO.cyclo ./Drivers/API/Src/API_GPIO.d ./Drivers/API/Src/API_GPIO.o ./Drivers/API/Src/API_GPIO.su ./Drivers/API/Src/API_Temperatura.cyclo ./Drivers/API/Src/API_Temperatura.d ./Drivers/API/Src/API_Temperatura.o ./Drivers/API/Src/API_Temperatura.su ./Drivers/API/Src/API_Ventilador.cyclo ./Drivers/API/Src/API_Ventilador.d ./Drivers/API/Src/API_Ventilador.o ./Drivers/API/Src/API_Ventilador.su

.PHONY: clean-Drivers-2f-API-2f-Src

