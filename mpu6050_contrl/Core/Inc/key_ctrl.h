#ifndef __KEYCTRL_H
#define __KEYCTRL_H
#include "stm32f1xx_hal.h"
#include "I2C_mpu.h"
#include "OLED_hal.h"
#include "OLED_hal_font.h"


/* ================= °´¼üÒý½Å ================= */
#define KEY_CTRL_PIN       GPIO_PIN_6
#define KEY_CTRL_PORT      GPIOA



typedef enum
{
	MODE1=0,
	MODE2
}key_ctrlTypeDef;
extern key_ctrlTypeDef key_ctrl;

void mode_scan(void);
void Interface_Refresh(void);



#endif
