#ifndef  _SERVO_CTRL_H
#define  _SERVO_CTRL_H

#include "stm32f1xx_hal.h"
#include "main.h"
#include "tim.h"
#include <math.h>

#define SERVO_TIM_HANDLE    htim2
#define SERVO_ROLL_CHANNEL       TIM_CHANNEL_1
#define SERVO_PITCH_CHANNEL      TIM_CHANNEL_2


/* 舵机平滑参数 */
#define SMALL_ANGLE     3.0f
#define LARGE_ANGLE    20.0f		// 大误差阈值：误差大于 20 度
#define SMALL_STEP      2.0f
#define LARGE_STEP     15.0f		// 大步长：15 度
#define ANGLE_DEAD_ZONE 0.8f		//死区：误差小于 0.8 度直接到位


typedef struct
{
	float roll;
	float pitch;
}resultTypeDef;




extern	resultTypeDef Angle_result;
extern  uint16_t angle;



void servo_init(void);
void contrl_action(float roll_angle ,float pitch_angle);
void contrl_action(float roll_angle, float pitch_angle);
void servo_set_target(float roll, float pitch);
void servo_tick(void);


#endif
