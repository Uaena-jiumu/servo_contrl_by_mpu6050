#ifndef  _USART_RECEIVE_H
#define  _USART_RECEIVE_H

#include "stdint.h"
#include "stdlib.h"	
#include <math.h>
#include "stm32f1xx_hal.h"
#include "string.h"
#include "servo_ctrl.h"
#include <stdlib.h>

#define RE_BUF_SIZE 100

extern uint8_t re_buf_A[];
extern uint8_t *dma_target;
extern uint8_t *parse_target;
extern volatile uint8_t re_flag;
extern UART_HandleTypeDef huart1;



int data_receive(char *rx_data);
void UART_DMA_Init(void);
int calculate_checksum(const char *data_str);
#endif
