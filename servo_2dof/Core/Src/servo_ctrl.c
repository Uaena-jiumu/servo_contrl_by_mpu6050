#include "servo_ctrl.h"

resultTypeDef Angle_result;

/* pitch 舵机的机械可用范围：50 ~ 90 度 */
#define PITCH_MIN_DEG    0.0f
#define PITCH_MAX_DEG  180.0f

static uint16_t angle_to_CCR(uint16_t angle);
static float s_cur[2] = {90.0f, 90.0f};   /* 当前角度：roll, pitch */
static float s_tgt[2] = {90.0f, 90.0f};   /* 目标角度 */



//上电之后两个舵机都会先转一遍，最终停在90度位置
void servo_init(void)
{
    int a;
    int p;

    HAL_TIM_PWM_Start(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL);
    HAL_TIM_PWM_Start(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL);

		__HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL,  angle_to_CCR(90));		//将舵机调至90度位置
    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL, angle_to_CCR(90));
    HAL_Delay(300);

    for (a = 0; a <= 180; a += 10)
    {
        p = a;
        __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL,  angle_to_CCR((uint16_t)a));
        __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL, angle_to_CCR((uint16_t)p));
        HAL_Delay(30);
    }
    for (a = 180; a >= 0; a -= 10)
    {
        p = a;
        __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL,  angle_to_CCR((uint16_t)a));
        __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL, angle_to_CCR((uint16_t)p));
        HAL_Delay(30);
    }

    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL,  angle_to_CCR(90));
    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL, angle_to_CCR(90));
}

static uint16_t angle_to_CCR(uint16_t angle)
{
    if (angle > 180U) angle = 180U;
    return 500U + (angle * 2000U) / 180U;				//0° 对应 0.5ms = 500µs,180° 对应 2.5ms = 2500µs,CCR总共要变化2000

}

void contrl_action(float roll_angle, float pitch_angle)
{
    /* roll：0 ~ 180 */
    if (roll_angle > 180.0f) roll_angle = 180.0f;
    if (roll_angle <   0.0f) roll_angle =   0.0f;
    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL, angle_to_CCR((uint16_t)roll_angle));

    /* pitch：只允许 50 ~ 90，超出直接钳位 */
    if (pitch_angle > PITCH_MAX_DEG) pitch_angle = PITCH_MAX_DEG;
    if (pitch_angle < PITCH_MIN_DEG) pitch_angle = PITCH_MIN_DEG;
    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL, angle_to_CCR((uint16_t)pitch_angle));
}

static float calc_step(float d)
{
    if (d < SMALL_ANGLE) return SMALL_STEP;
    if (d < LARGE_ANGLE) return SMALL_STEP + (LARGE_STEP - SMALL_STEP) * (d - SMALL_ANGLE) / (LARGE_ANGLE - SMALL_ANGLE);
    return LARGE_STEP;
}

/* 防止蓝牙发来的目标值发生突跳，先平滑一下目标 */
void servo_set_target(float roll, float pitch)
{
    if (roll  > 180.0f) roll  = 180.0f;
    if (roll  <   0.0f) roll  =   0.0f;
    if (pitch > PITCH_MAX_DEG) pitch = PITCH_MAX_DEG;
    if (pitch < PITCH_MIN_DEG) pitch = PITCH_MIN_DEG;

    s_tgt[0] = s_tgt[0] * 0.1f + roll  * 0.9f;   /*一阶 IIR（指数加权移动平均）滤波器。新目标 = 旧目标 × 0.1 + 最新收到的目标 × 0.9 */
    s_tgt[1] = s_tgt[1] * 0.1f + pitch * 0.9f;
}

/* 每 3~5 ms 调用一次：向目标逼近一小步 */
void servo_tick(void)
{
    int i;
    for (i = 0; i < 2; i++)
    {
        float d = s_tgt[i] - s_cur[i];
        if (fabsf(d) < ANGLE_DEAD_ZONE) { s_cur[i] = s_tgt[i]; }		//fabsf(d)这个函数是求浮点数的绝对值
        else
        {
            float st = calc_step(fabsf(d));			//根据误差大小，算出一个合理的步长
					s_cur[i] += (d > 0) ? ((d > st) ? st : d) : ((d < -st) ? -st : d);		//还没到就先加一个步长st，如果不够一个步长就直接一步到位d
        }
    }
    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_ROLL_CHANNEL,  angle_to_CCR((uint16_t)(s_cur[0] + 0.5f)));		//floor(x + 0.5) 四舍五入法,浮点数（float）强制转换成整数（uint16_t）时，编译器会去掉小数部分
    __HAL_TIM_SET_COMPARE(&SERVO_TIM_HANDLE, SERVO_PITCH_CHANNEL, angle_to_CCR((uint16_t)(s_cur[1] + 0.5f)));
}
