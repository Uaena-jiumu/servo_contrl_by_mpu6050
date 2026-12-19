#include "usart_transmit.h"


/* 发字符串 */
 void uart_send_str(const char *s)
{
		HAL_UART_Transmit_DMA(&huart1, (uint8_t*)s, strlen(s));
}

/* 发整数 */
 void uart_send_int(int32_t v)
{
    static char b[12];
    int n = 0;
    uint8_t neg = 0;
    if (v < 0) { neg = 1; v = -v; }
    if (v == 0) b[n++] = '0';
    while (v > 0) { b[n++] = '0' + (v % 10); v /= 10; }
    if (neg) b[n++] = '-';
    for (int i = 0; i < n / 2; i++) 
		{
        char t = b[i]; b[i] = b[n-1-i]; b[n-1-i] = t;
    }
    HAL_UART_Transmit_DMA(&huart1, (uint8_t*)b, n);
		
}

/* 发浮点数 */
 void uart_send_float_1(float v)
{
    
    static char tx_buf[50]; 
    sprintf(tx_buf, "%.1f\n", v); // 直接转成字符串发送
    HAL_UART_Transmit_DMA(&huart1, (uint8_t*)tx_buf, strlen(tx_buf)); 
}




