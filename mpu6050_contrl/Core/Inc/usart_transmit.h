#ifndef  _USART_TRANSMIT_H
#define  _USART_TRANSMIT_H

#include "stdint.h"
#include "stdlib.h"	
#include <math.h>
#include "stm32f1xx_hal.h"
#include "string.h"
#include <stdio.h>
/////////////////////////////////////////////////////////////////////////////////////////


extern UART_HandleTypeDef huart1;
 void uart_send_str(const char *s);
 void uart_send_float_1(float v);
 void uart_send_int(int32_t v);
 void uart_data(float roll,float pitch);
#endif
