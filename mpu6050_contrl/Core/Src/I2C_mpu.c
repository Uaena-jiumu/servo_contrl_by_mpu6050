#include "I2C_mpu.h"


MPU6050_DataTypeDef MPU6050_Data;
resultTypeDef Angle_result;

float roll = 0.0f;   // 全局历史角度
float pitch = 0.0f;

/**
 * @brief  MPU6050写单个寄存器
 * @param  hi2c: I2C句柄指针
 * @param  regAddr: 要写的寄存器地址
 * @param  data: 写入的数据
 * @retval 0成功，1失败
 */
uint8_t MPU6050_WriteReg(I2C_HandleTypeDef *hi2c, uint8_t regAddr, uint8_t data)
{
    if(HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, regAddr, I2C_MEMADD_SIZE_8BIT, &data, 1, 100) == HAL_OK)
    {
        return 0;
    }
    return 1;
}

/**
 * @brief  MPU6050读取多个寄存器
 * @param  hi2c: I2C句柄指针
 * @param  regAddr: 起始寄存器地址
 * @param  pData: 接收数据缓存
 * @param  len: 读取字节长度
 * @retval 0成功，1失败
 */
uint8_t MPU6050_ReadReg(I2C_HandleTypeDef *hi2c, uint8_t regAddr, uint8_t *pData, uint16_t len)
{
    if(HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR, regAddr, I2C_MEMADD_SIZE_8BIT, pData, len, 5) == HAL_OK)
    {
        return 0;
    }
    return 1;
}

/**
 * @brief  MPU6050初始化，唤醒芯片
 * @param  hi2c: I2C句柄指针
 * @retval 0成功，1失败
 */
uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c)
{
    	uint8_t res;
    // 读 WHO_AM_I 验证
    uint8_t id = 0;
    MPU6050_ReadReg(hi2c, 0x75, &id, 1);
    if(id != 0x68) {
        return 1; 
    }
    // 软复位
    MPU6050_WriteReg(hi2c, 0x6B, 0x80);
    HAL_Delay(50);

    //电源管理，唤醒，选择陀螺仪时钟源
    res = MPU6050_WriteReg(hi2c, MPU6050_PWR_MGMT_1, 0x01);
    HAL_Delay(100);
	
    //采样率分频 125Hz
    MPU6050_WriteReg(hi2c, 0x19, 0x07);
    HAL_Delay(20);
	
    //低通滤波，抑制噪声
    MPU6050_WriteReg(hi2c, 0x1A, 0x03);
    HAL_Delay(20);
	
    //加速度量程 ±2g
    MPU6050_WriteReg(hi2c, 0x1C, 0x00);
    HAL_Delay(20);
	
    //陀螺仪量程 ±250°/s
    MPU6050_WriteReg(hi2c, 0x1B, 0x00);
    HAL_Delay(20);
	
    return res;
}
/**
 * @brief  读取MPU6050加速度、陀螺仪、温度原始数据
 * @param  hi2c: I2C句柄指针
 * @note   从0x3B连续读取14字节数据
 */
uint16_t MPU6050_ReadData(I2C_HandleTypeDef *hi2c)
{
    uint8_t buf[14];
    // 先判断读取是否成功
    if(MPU6050_ReadReg(hi2c, MPU6050_ACCEL_XOUT_H, buf, 14) == 0)
    {
        // 读取成功才拼接数据
        MPU6050_Data.AccX  = (int16_t)((buf[0] << 8) | buf[1]);
        MPU6050_Data.AccY  = (int16_t)((buf[2] << 8) | buf[3]);
        MPU6050_Data.AccZ  = (int16_t)((buf[4] << 8) | buf[5]);
        MPU6050_Data.Temp  = (int16_t)((buf[6] << 8) | buf[7]);
        MPU6050_Data.GyroX = (int16_t)((buf[8] << 8) | buf[9]);
        MPU6050_Data.GyroY = (int16_t)((buf[10]<< 8) | buf[11]);
        MPU6050_Data.GyroZ = (int16_t)((buf[12]<< 8) | buf[13]);
        MPU6050_Data.new_data_flag = 1; // 告诉上层有新数据
        return 0;
    }
    return 1; // 读取失败，返回错误
   
		
		
}
void MPU6050_Process()
{
		if(MPU6050_ReadData(&hi2c2) ==1)		   			//判断读取MPU6050成功还是失败
		{
			return;
		}
    static uint32_t last_tick = 0;	  					//定义静态变量记录上一次的时间
    

    uint32_t current_tick = HAL_GetTick();       //计算真实的时间差 (单位：秒)
    float dt = (current_tick - last_tick) / 1000.0f; 
    
    //第一次调用，dt(时间常数)会是超大值，要跳过或者给个默认值
    if (last_tick == 0 || dt > 0.5f) 
			{ 
        dt = 0.01f; 
      }
    last_tick = current_tick;

	  float accX = MPU6050_Data.AccX / 16384.0f;
    float accY = MPU6050_Data.AccY / 16384.0f;
    float accZ = MPU6050_Data.AccZ / 16384.0f;
    
    float gyroX = MPU6050_Data.GyroX / 16.4f; // 陀螺仪量程 ±250 时，比例因子是 16.4
    float gyroY = MPU6050_Data.GyroY / 16.4f;

														/*互补滤波计算*/
		//用加速度计计算原始角度
    float roll_acc = atan2(accY, accZ) * 180.0f / 3.1415926f;
    float pitch_acc = atan2(-accX, sqrt(accY*accY + accZ*accZ)) * 180.0f / 3.1415926f;
		//计算自适应滤波系数
    float a = FILTER_TAU_S / (FILTER_TAU_S + dt);
		//互补滤波融合，
    roll  = a * (roll  + gyroX * dt) 			//上一时刻角度 + 角速度×时间 = 新的预测角度
						+ (1.0f - a) * roll_acc;			//信任加速度计。用它来拉回陀螺仪的漂移。
			
    pitch = a * (pitch + gyroY * dt) + (1.0f - a) * pitch_acc;
		//对舵机进行限幅
    if (roll  < -30.0f) roll  = -30.0f;
    if (roll  >  30.0f) roll  =  30.0f;
    if (pitch < -30.0f) pitch = -30.0f;
    if (pitch >  30.0f) pitch =  30.0f;
		//映射舵机量程
    Angle_result.roll  = (roll  + 30.0f) / 60.0f * 180.0f;
    Angle_result.pitch = (pitch + 30.0f) / 60.0f * 180.0f;

}




