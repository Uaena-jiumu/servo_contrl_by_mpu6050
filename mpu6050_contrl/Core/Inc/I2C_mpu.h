#ifndef __MPU6050_H
#define __MPU6050_H
#include "stm32f1xx_hal.h"
#include <math.h>



// 互补滤波参数 (0.98 代表信任陀螺仪 98%，加速度计 2%)
#define alpha 0.98 
#define FILTER_TAU_S   0.05f
/* MPU6050 基础定义 */
#define MPU6050_ADDR        0xD0    // AD0拉低，器件地址
#define MPU6050_PWR_MGMT_1  0x6B    // 电源管理寄存器
#define MPU6050_ACCEL_XOUT_H 0x3B   // 加速度起始寄存器
//#define dt    0.01f  // 采样周期 10ms

extern float roll ;   // 全局历史角度
extern float pitch;


/* 存储MPU6050数据结构体 */
typedef struct
{
    int16_t AccX;
    int16_t AccY;
    int16_t AccZ;
    int16_t GyroX;
    int16_t GyroY;
    int16_t GyroZ;
    int16_t Temp;
		uint8_t new_data_flag;
}MPU6050_DataTypeDef;

/* 存储滤波计算后数据结构体,为了方便串口传输，把两个模式的结果合在这个结构体里面 */
typedef struct
{
	float roll;
	float pitch;
}resultTypeDef;

extern  MPU6050_DataTypeDef MPU6050_Data;
extern	resultTypeDef Angle_result;
extern  I2C_HandleTypeDef hi2c2;
/* 函数声明 */
uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c);
uint8_t MPU6050_ReadReg(I2C_HandleTypeDef *hi2c, uint8_t regAddr, uint8_t *pData, uint16_t len);
uint8_t MPU6050_WriteReg(I2C_HandleTypeDef *hi2c, uint8_t regAddr, uint8_t data);
uint16_t MPU6050_ReadData(I2C_HandleTypeDef *hi2c);
void MPU6050_Process(void);

#endif
