#include "ti_msp_dl_config.h"
#include "USART.h"
#include <stdio.h>
#include <string.h>

#define UART1_INST  UART1_INST
#define UART1_IRQN  UART1_INST_INT_IRQN
#define UART2_INST  UART_NUM_INST
#define UART2_IRQN  UART_NUM_INST_INT_IRQN


#define Receive_Pocket_Max_Len             150
#define Receive_PocketHead                 0xFD
#define Receive_PocketMiddle               0xFE
#define Receive_PocketTail                 0xFF

uint8_t Receive_Mode = 0;//接收模式：单字节或数据包
uint8_t Receive_State,Receive_GetDataState = 0;//数据包状态变量,接收状态变量
DataType Receive_Byte,Receive_Buffer[1];//接收单字节数据；缓冲数据
DataType Receive_PocketData[Receive_Pocket_Max_Len] = {0};//接收包数据数组
uint8_t Receive_Pocket_Index = 0;//接收指向


void Serial_Init(void)
{
	//调试串口
	//NVIC_ClearPendingIRQ(UART_DEBUG_INST_INT_IRQN);
	//NVIC_EnableIRQ(UART_DEBUG_INST_INT_IRQN); //使能调试中断
	
    delay_cycles(4000000);
}




void Serial_ChangeMode(Serial_Mode Mode)
{
	Receive_Mode = (uint8_t)Mode;
}

void Serial_SendByte(UART_Regs *uart, DataType Byte)
{
	DL_UART_Main_transmitData(uart, Byte);
}

void Serial_SendString(UART_Regs *uart, char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//遍历字符数组（字符串），遇到字符串结束标志位后停止
	{
		Serial_SendByte(uart, String[i]);		//依次调用Serial_SendByte发送每个字节数据
	}
}

void Serial_SendArray(UART_Regs *uart, DataType* ArrayData,uint16_t Length)
{
	uint16_t i = 0;
	for(i = 0;i < Length;i ++)
	{
		Serial_SendByte(uart, ArrayData[i]);
	}
}

void Serial_SendPocket(UART_Regs *uart, DataType* PocketData)
{
	Serial_SendByte(uart, Receive_PocketHead);
	Serial_SendArray(uart, PocketData,Receive_Pocket_Index);
	Serial_SendByte(uart, Receive_PocketMiddle);
	Serial_SendByte(uart, Receive_PocketTail);
}

//单字节数据
DataType Serial_ReceiveByte(void)
{
	Receive_Byte = Receive_Buffer[0];
	Receive_GetDataState = 0;
	return Receive_Byte;
}
//数据包数据
void Serial_ReceivePocket(uint8_t *PocketArray)
{
	uint8_t i = 0;
	Receive_GetDataState = 0;
	for (i = 0; Receive_PocketData[i] != '\0'; i ++)
	{
		PocketArray[i] = Receive_PocketData[i];
	}
}

//数据包接收状态
uint8_t Serial_GetDataState(void)
{
	return Receive_GetDataState;
}

//数据包长度
uint8_t Serial_GetPocketLength(void)
{
	return Receive_Pocket_Index;
}


// //串口服务例程
// void UART1_INST_IRQHandler(void)
// {
// 	//获取接收标志位
// 	switch(DL_UART_Main_getPendingInterrupt(UART1_INST))
//     {
//         case DL_UART_MAIN_IIDX_RX:
//         {
//             switch(Receive_Mode)
//             {
//                 case Byte:
//                 {
//                     Receive_Buffer[0] = DL_UART_Main_receiveData(UART1_INST);
//                     Receive_GetDataState = 1;
//                 }
//                 break;
//                 case Pocket:
//                 {
//                     Receive_Buffer[0] = DL_UART_Main_receiveData(UART1_INST);
                    
//                     if(Receive_State == 0)
//                     {
//                         if (Receive_Buffer[0] == Receive_PocketHead)
//                         {
//                             Receive_Pocket_Index = 0;
//                             Receive_State = 1;
//                         }
//                     }
//                     else if(Receive_State == 1)
//                     {
//                         if(Receive_Buffer[0] == Receive_PocketMiddle)
//                             Receive_State = 2;
//                         else
//                         {
//                             Receive_PocketData[Receive_Pocket_Index] = Receive_Buffer[0];
//                             Receive_Pocket_Index++;
//                         }
//                         if(Receive_Pocket_Index >= Receive_Pocket_Max_Len)
//                         {
//                             Receive_PocketData[Receive_Pocket_Index] = '\0';
//                             Receive_State = 0;
//                         }
//                     }
//                     else if(Receive_State == 2)
//                     {
//                         if(Receive_Buffer[0] == Receive_PocketTail)
//                         {
//                             Receive_PocketData[Receive_Pocket_Index] = '\0';
//                             Receive_State = 0;
//                             Receive_GetDataState = 1;
//                         }
//                     } 
//                 }
//                 break;
//             }
//         }
//         break;
        
//         default:
//         break;
//     }
	
// }


/************************/
#if !defined(__MICROLIB)
//不使用微库的话就需要添加下面的函数
#if (__ARMCLIB_VERSION <= 6000000)
//如果编译器是AC5  就定义下面这个结构体
struct __FILE
{
        int handle;
};
#endif
FILE __stdout;
//定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
        x = x;
}
#endif

//调试串口PA10,PA11串口重定向
int fputc(int c, FILE* stream)
{
	DL_UART_Main_transmitDataBlocking(UART_DEBUG_INST, c);
    return c;
}
int fputs(const char* restrict s, FILE* restrict stream)
{
    uint16_t i, len;
    len = strlen(s);
    for(i=0; i<len; i++)
    {
        DL_UART_Main_transmitDataBlocking(UART_DEBUG_INST, s[i]);
    }
    return len;
}
int puts(const char *_ptr)
{
        int count = fputs(_ptr,stdout);
        count +=fputs("\n",stdout);
        return count;
}
/************************/