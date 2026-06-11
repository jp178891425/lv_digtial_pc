################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../bt_audio_app_src/audio/effect_parameter/AECBuf.c \
../bt_audio_app_src/audio/effect_parameter/DianYin.c \
../bt_audio_app_src/audio/effect_parameter/DianYin_Slave.c \
../bt_audio_app_src/audio/effect_parameter/HanMai.c \
../bt_audio_app_src/audio/effect_parameter/HanMai_Slave.c \
../bt_audio_app_src/audio/effect_parameter/HunXiang.c \
../bt_audio_app_src/audio/effect_parameter/HunXiang_Slave.c \
../bt_audio_app_src/audio/effect_parameter/MoYin.c \
../bt_audio_app_src/audio/effect_parameter/MoYin_Slave.c \
../bt_audio_app_src/audio/effect_parameter/NanBianNv.c \
../bt_audio_app_src/audio/effect_parameter/NanBianNv_Slave.c \
../bt_audio_app_src/audio/effect_parameter/NvBianNan.c \
../bt_audio_app_src/audio/effect_parameter/NvBianNan_Slave.c \
../bt_audio_app_src/audio/effect_parameter/UsbAecBuf.c \
../bt_audio_app_src/audio/effect_parameter/WaWaYin.c \
../bt_audio_app_src/audio/effect_parameter/WaWaYin_Slave.c \
../bt_audio_app_src/audio/effect_parameter/YuanSheng.c 

OBJS += \
./bt_audio_app_src/audio/effect_parameter/AECBuf.o \
./bt_audio_app_src/audio/effect_parameter/DianYin.o \
./bt_audio_app_src/audio/effect_parameter/DianYin_Slave.o \
./bt_audio_app_src/audio/effect_parameter/HanMai.o \
./bt_audio_app_src/audio/effect_parameter/HanMai_Slave.o \
./bt_audio_app_src/audio/effect_parameter/HunXiang.o \
./bt_audio_app_src/audio/effect_parameter/HunXiang_Slave.o \
./bt_audio_app_src/audio/effect_parameter/MoYin.o \
./bt_audio_app_src/audio/effect_parameter/MoYin_Slave.o \
./bt_audio_app_src/audio/effect_parameter/NanBianNv.o \
./bt_audio_app_src/audio/effect_parameter/NanBianNv_Slave.o \
./bt_audio_app_src/audio/effect_parameter/NvBianNan.o \
./bt_audio_app_src/audio/effect_parameter/NvBianNan_Slave.o \
./bt_audio_app_src/audio/effect_parameter/UsbAecBuf.o \
./bt_audio_app_src/audio/effect_parameter/WaWaYin.o \
./bt_audio_app_src/audio/effect_parameter/WaWaYin_Slave.o \
./bt_audio_app_src/audio/effect_parameter/YuanSheng.o 

C_DEPS += \
./bt_audio_app_src/audio/effect_parameter/AECBuf.d \
./bt_audio_app_src/audio/effect_parameter/DianYin.d \
./bt_audio_app_src/audio/effect_parameter/DianYin_Slave.d \
./bt_audio_app_src/audio/effect_parameter/HanMai.d \
./bt_audio_app_src/audio/effect_parameter/HanMai_Slave.d \
./bt_audio_app_src/audio/effect_parameter/HunXiang.d \
./bt_audio_app_src/audio/effect_parameter/HunXiang_Slave.d \
./bt_audio_app_src/audio/effect_parameter/MoYin.d \
./bt_audio_app_src/audio/effect_parameter/MoYin_Slave.d \
./bt_audio_app_src/audio/effect_parameter/NanBianNv.d \
./bt_audio_app_src/audio/effect_parameter/NanBianNv_Slave.d \
./bt_audio_app_src/audio/effect_parameter/NvBianNan.d \
./bt_audio_app_src/audio/effect_parameter/NvBianNan_Slave.d \
./bt_audio_app_src/audio/effect_parameter/UsbAecBuf.d \
./bt_audio_app_src/audio/effect_parameter/WaWaYin.d \
./bt_audio_app_src/audio/effect_parameter/WaWaYin_Slave.d \
./bt_audio_app_src/audio/effect_parameter/YuanSheng.d 


# Each subdirectory must supply rules for building sources it contributes
bt_audio_app_src/audio/effect_parameter/%.o: ../bt_audio_app_src/audio/effect_parameter/%.c
	@echo 'Building file: $<'
	@echo 'Invoking: Andes C Compiler'
	$(CROSS_COMPILE)gcc -DFUNC_OS_EN=1 -DCFG_APP_CONFIG -DHAVE_CONFIG_H -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/BT_Audio_APP/bt_audio_app_src/audio" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/BT_Audio_APP/bt_audio_app_src/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/driver/driver_api/inc/otg" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/rtc/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/fatfs/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/user/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/bluetooth/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/audio/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/driver/driver/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/driver/driver_api/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/mv_utils/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/lrc/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/rtos/rtos_api" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/rtos/freertos/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/flashfs/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/BT_Audio_APP/bt_audio_app_src/display" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/BT_Audio_APP/bt_audio_app_src/user" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/MVsB1_Base_SDK/middleware/cec/inc" -I"/cygdrive/D/2025_MV/lvgl_digital_aux/MVsB1_BT_Karaoke_SDK_v0.3.3/BT_Audio_APP/bt_audio_app_src/ble" -O2 -mcmodel=medium -g3 -Wall -mcpu=d1088-spu -c -fmessage-length=0 -ldsp -mext-dsp -std=gnu99 -ffunction-sections -fdata-sections -mext-dsp -mext-zol -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.d) $(@:%.o=%.o)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


