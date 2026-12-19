#include "usart_receive.h"
extern uint8_t re_buf_A[];
extern uint8_t *dma_target;

extern	resultTypeDef Angle_result;

uint8_t re_len = 0;                // 记录实际收到了多少个字节



void UART_DMA_Init(void)
{
    /* circular DMA: starts once and never stops */
    HAL_UART_Receive_DMA(&huart1, re_buf_A, RE_BUF_SIZE);
}


//把字符串里所有字符的 ASCII 码加起来，然后只保留最低的 8 位（1 个字节）作为校验值。
int calculate_checksum(const char *data_str)
{
    int sum = 0;
    const char *p = data_str;
    while (p != NULL && *p != '\0') { sum += (unsigned char)(*p); p++; }
    return (sum & 0xFF);
}

// ============================接收解析函数=============================
 
int data_receive(char *rx_data)
{
    char *start;
    char *check_ptr;
    char *token;
    float roll = 0.0f, pitch = 0.0f;

    if (rx_data == NULL) return 0;
		
	//帧头校验
    start = strchr(rx_data, '$');
    if (start == NULL) return 0;

    check_ptr = strchr(start, '*');
    if (check_ptr != NULL)
    {
        *check_ptr = '\0';
        if (atoi(check_ptr + 1) != calculate_checksum(start + 1)) return 0;
    }
		//将读取到的数据转换为float
    token = strtok(start + 1, ",");
    if (token == NULL) return 0;
    roll = atof(token);

    token = strtok(NULL, ",");
    if (token == NULL) return 0;
    pitch = atof(token);

    Angle_result.roll  = roll;
    Angle_result.pitch = pitch;
    return 1;
}
