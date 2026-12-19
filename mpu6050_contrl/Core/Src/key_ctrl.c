#include "key_ctrl.h"
key_ctrlTypeDef key_ctrl;

/**
 * @brief  控制OLED和模式的切换，mode1是用MPU6050控制，mode2是用电位器控制
 */
void mode_scan(void)
{
    static uint8_t prev = 0;
    uint8_t now = (HAL_GPIO_ReadPin(KEY_CTRL_PORT, KEY_CTRL_PIN) == GPIO_PIN_SET) ? 1 : 0;

    if (now && !prev)
    {
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(KEY_CTRL_PORT, KEY_CTRL_PIN) == GPIO_PIN_SET)
        {
            if (key_ctrl == MODE1) { key_ctrl = MODE2; }
            else                   { key_ctrl = MODE1; }
            OLED_Clear();
        }
    }
    prev = now;
}
	


//OLED界面显示函数
void Interface_Refresh(void)
{
	if(key_ctrl==MODE1)
	{

    OLED_ShowString(0, 12, "MPU6050");
		OLED_ShowString(1, 0, "roll:");
		OLED_ShowSignedNum(1,20,Angle_result.roll,6);
		OLED_ShowString(2, 0, "pitch:");
		OLED_ShowSignedNum(2,20,Angle_result.pitch,6);
	}
	else if(key_ctrl==MODE2)
	{

    OLED_ShowString(0, 12, "potentiometer");
		OLED_ShowString(1, 0, "roll:");
		OLED_ShowSignedNum(1,20,Angle_result.roll,6);
		OLED_ShowString(2, 0, "pitch:");
		OLED_ShowSignedNum(2,20,Angle_result.pitch,6);
	}
}


////////////////////////////////////////////中断回调/////////////////////////////////////////////////////


