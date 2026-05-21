#ifndef   __USART_H__
#define   __USART_H__

#include <stdint.h>

#define DataType                           uint8_t

typedef enum
{
	Byte = 0,
	Pocket
}Serial_Mode;

void Serial_Init(void);

//改变模式
void Serial_ChangeMode(Serial_Mode Mode);
//发送字节
void Serial_SendByte(UART_Regs *uart, DataType Byte);
//发送字符串
void Serial_SendString(UART_Regs *uart, char *String);
//发送数组
void Serial_SendArray(UART_Regs *uart, DataType* ArrayData,uint16_t Length);
//发送数据包
void Serial_SendPocket(UART_Regs *uart, DataType* PocketData);
//单字节数据
DataType Serial_ReceiveByte(void);
//数据包数据
void Serial_ReceivePocket(uint8_t *PocketArray);
//接收数据状态，成功为1，失败为0
uint8_t Serial_GetDataState(void);
//数据包长度
uint8_t Serial_GetPocketLength(void);

#endif
