#ifndef __POTENTIOMETER_H
#define __POTENTIOMETER_H
#include "stm32f1xx_hal.h"
#include "I2C_mpu.h"


extern resultTypeDef Angle_result;			//蓝牙传输的结构体，在I2C_mpu.h
extern ADC_HandleTypeDef hadc1;


void potentiometer_value(void);



#endif
