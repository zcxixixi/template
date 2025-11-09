#include <main.h>
#include "vofa.h"
#include "ENCODER.h"
#include "tim.h"

void Float_to_Byte(float f, unsigned char byte[])
{
	FloatLongType fl;
	fl.fdata = f;
	byte[0] = (unsigned char)fl.ldata;
	byte[1] = (unsigned char)(fl.ldata >> 8);
	byte[2] = (unsigned char)(fl.ldata >> 16);
	byte[3] = (unsigned char)(fl.ldata >> 24);
}

void Send_Data(UART_HandleTypeDef *huart, float f)
{
	unsigned char byte[4] = {0};

	Float_to_Byte(f, byte);
	HAL_UART_Transmit(huart, (uint8_t *)&byte[0], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
	HAL_UART_Transmit(huart, (uint8_t *)&byte[1], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
	HAL_UART_Transmit(huart, (uint8_t *)&byte[2], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
	HAL_UART_Transmit(huart, (uint8_t *)&byte[3], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
}

void Send_Tail(UART_HandleTypeDef *huart)
{
	unsigned char byte[4] = {0x00, 0x00, 0x80, 0x7f};

	HAL_UART_Transmit(huart, (uint8_t *)&byte[0], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
	HAL_UART_Transmit(huart, (uint8_t *)&byte[1], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
	HAL_UART_Transmit(huart, (uint8_t *)&byte[2], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
	HAL_UART_Transmit(huart, (uint8_t *)&byte[3], 1, 0xffff);
	while (HAL_UART_GetState(huart) == HAL_UART_STATE_BUSY_TX)
		;
}
// Add Send_Date

void vodka_JustFloat_send(UART_HandleTypeDef *huart)
{
	
	//Send_Data(huart, (float)kp);
	Send_Tail(huart);
}
	
extern uint8_t dat;
#define RXSTRSIZE 256		  // 最大接收字节数
extern uint8_t rx_string[RXSTRSIZE]; // 接收字符串数组
extern uint8_t rx_cnt;			  // 接收字符串计数
extern uint8_t rx_buff;			  // 接收缓存
extern uint8_t RxBuff;
extern unsigned char shujv[12];
extern int vofa_i, vofa_I;
extern float vofa_float;

void Vofa_Receive()
{
			// 以下是串口接收中断业务代码
		if (rx_cnt++ >= RXSTRSIZE - 1) // 溢出判断
		{
			rx_cnt = 0;
			memset(rx_string, 0x00, sizeof(rx_string));
		}
		else
		{
			dat = rx_buff; // 接收数据转存

			shujv[vofa_I++] = dat;

			if (dat == 0x0a)
			{
				int i;
				for(i = 1;i<vofa_I;i++)
				{
					if(shujv[i] == 0x2E)
					{
						break;
					}
				}
				if(i != vofa_I)
				{
				int j;
				for(vofa_i = 2, vofa_float = 0; vofa_i < i; vofa_i++)
					vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');
				
				for(j = vofa_i+1;j<=vofa_I-2;j++)
				{
					vofa_float =vofa_float+ (shujv[j]-'0')*0.1;
				}
				}
				else if(i == vofa_I)
				{
					for(vofa_i = 2, vofa_float = 0; vofa_i < vofa_I-1; vofa_i++)
						vofa_float = 10 * vofa_float + (shujv[vofa_i] - '0');
				}
				vofa_I = 0;
				if (shujv[1] == 0x3A)
				{
					switch (shujv[0])
					{
					// case 'S':my_dat.biaozhi =  shujv[2]  ; break;
					case 'p':
						kp=vofa_float;
						break;
					}
				}
			}
			memset(rx_string, 0x00, sizeof(rx_string)); // 清空接收字符串
			rx_cnt = 0;									// 清空计数器
		}

}

/**example**/
// while(1)
// {
// 	vodka_JustFloat_send(&huart1);
// }


//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//{
//	uint8_t dat;
//	if (huart->Instance == huart2.Instance)
//	{
//	}

//	HAL_UART_Receive_IT(&huart1, (uint8_t *)&rx_buff, 1);  // 再开启接收中断，若去掉只能接收一次
//}
