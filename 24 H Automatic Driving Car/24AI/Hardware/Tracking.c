#include "Tracking.h"

uint8_t Sensor_Value[8];
uint16_t Sensor_Value_Twelve[12];
float Gray_Weight,Gray_Weight_Last;

//灯亮浅色255低电平
//灯灭深色0高电平
uint16_t Tracks_Sensor_GetEightValue(void)
{
	uint16_t State = 0x00;
	
    Sensor_Value[0] = (DL_GPIO_readPins(Gray_Sensor3_PORT,Gray_Sensor3_PIN) > 0 ? 1 : 0);
    Sensor_Value[1] = (DL_GPIO_readPins(Gray_Sensor4_PORT,Gray_Sensor4_PIN) > 0 ? 1 : 0);
    Sensor_Value[2] = (DL_GPIO_readPins(Gray_Sensor5_PORT,Gray_Sensor5_PIN) > 0 ? 1 : 0);
    Sensor_Value[3] = (DL_GPIO_readPins(Gray_Sensor6_PORT,Gray_Sensor6_PIN) > 0 ? 1 : 0);
    Sensor_Value[4] = (DL_GPIO_readPins(Gray_Sensor7_PORT,Gray_Sensor7_PIN) > 0 ? 1 : 0);
    Sensor_Value[5] = (DL_GPIO_readPins(Gray_Sensor8_PORT,Gray_Sensor8_PIN) > 0 ? 1 : 0);
    Sensor_Value[6] = (DL_GPIO_readPins(Gray_Sensor9_PORT,Gray_Sensor9_PIN) > 0 ? 1 : 0);
    Sensor_Value[7] = (DL_GPIO_readPins(Gray_Sensor10_PORT,Gray_Sensor10_PIN) > 0 ? 1 : 0);
	
	State |= Sensor_Value[0] | (Sensor_Value[1] << 1) | (Sensor_Value[2] << 2) \
	| (Sensor_Value[3] << 3) | (Sensor_Value[4] << 4) | (Sensor_Value[5] << 5) \
    | (Sensor_Value[6] << 6) | (Sensor_Value[7] << 7);
	
	return State;
}


int Track_SumEight(uint16_t Gray_State)
{
    int Sum = 0 ;
    for(int i=0;i<8;i++)
	{
		if((Gray_State>>i)&0x01) Sum++;
	}
    return Sum;
}

float Tracks_GrayJudgementEight(uint16_t Gray_State)
{
	//+右扫线右转，-左扫线左转
	switch(Gray_State)
	{
        case 0x01:Gray_Weight = 7;break;
        case 0x03:Gray_Weight = 6;break;

        case 0x02:Gray_Weight = 5;break;
		case 0x06:Gray_Weight = 4;break;
		case 0x04:Gray_Weight = 3;break;
        case 0x0c:Gray_Weight = 2;break;

		case 0x08:Gray_Weight = 1;break;
        case 0x18:Gray_Weight = 0;break;
        case 0x10:Gray_Weight = -1;break;

		case 0x30:Gray_Weight = -2;break;
        case 0x20:Gray_Weight = -3;break;
        case 0x60:Gray_Weight = -4;break;
        case 0x40:Gray_Weight = -5;break;
        case 0xC0:Gray_Weight = -6;break;
        case 0x80:Gray_Weight = -7;break;
		
		default:
			Gray_Weight = Gray_Weight_Last;
	}
	Gray_Weight_Last = Gray_Weight;
	return Gray_Weight;
}


uint16_t Tracks_Sensor_GetTwelveValue(void)
{
	uint16_t State = 0x00;
	
    Sensor_Value_Twelve[0] = (DL_GPIO_readPins(Gray_Sensor1_PORT,Gray_Sensor1_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[1] = (DL_GPIO_readPins(Gray_Sensor2_PORT,Gray_Sensor2_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[2] = (DL_GPIO_readPins(Gray_Sensor3_PORT,Gray_Sensor3_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[3] = (DL_GPIO_readPins(Gray_Sensor4_PORT,Gray_Sensor4_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[4] = (DL_GPIO_readPins(Gray_Sensor5_PORT,Gray_Sensor5_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[5] = (DL_GPIO_readPins(Gray_Sensor6_PORT,Gray_Sensor6_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[6] = (DL_GPIO_readPins(Gray_Sensor7_PORT,Gray_Sensor7_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[7] = (DL_GPIO_readPins(Gray_Sensor8_PORT,Gray_Sensor8_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[8] = (DL_GPIO_readPins(Gray_Sensor9_PORT,Gray_Sensor9_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[9] = (DL_GPIO_readPins(Gray_Sensor10_PORT,Gray_Sensor10_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[10] = (DL_GPIO_readPins(Gray_Sensor11_PORT,Gray_Sensor11_PIN) > 0 ? 1 : 0);
    Sensor_Value_Twelve[11] = (DL_GPIO_readPins(Gray_Sensor12_PORT,Gray_Sensor12_PIN) > 0 ? 1 : 0);

	
	State |= Sensor_Value_Twelve[0] | (Sensor_Value_Twelve[1] << 1) | (Sensor_Value_Twelve[2] << 2) \
	| (Sensor_Value_Twelve[3] << 3) | (Sensor_Value_Twelve[4] << 4) | (Sensor_Value_Twelve[5] << 5) \
    | (Sensor_Value_Twelve[6] << 6) | (Sensor_Value_Twelve[7] << 7) | (Sensor_Value_Twelve[8] << 8) \
    | (Sensor_Value_Twelve[9] << 9) | (Sensor_Value_Twelve[10] << 10) | (Sensor_Value_Twelve[11] << 11);
	
	return State;
}


int Track_SumTwelve(uint16_t Gray_State)
{
    int Sum = 0 ;
    for(int i=0;i<12;i++)
	{
		if((Gray_State>>i)&0x01) Sum++;
	}
    return Sum;
}

float Tracks_GrayJudgementTwelve(uint16_t Gray_State)
{
	//+右扫线右转，-左扫线左转
	switch(Gray_State)
	{
        case 0x01:Gray_Weight = 16;break;
        case 0x03:Gray_Weight = 15;break;
        case 0x02:Gray_Weight = 14;break;
        case 0x07:Gray_Weight = 13;break;
		case 0x06:Gray_Weight = 12;break;
		case 0x04:Gray_Weight = 11;break;
        case 0x0E:Gray_Weight = 10;break;
        case 0x0C:Gray_Weight = 9;break;
		case 0x08:Gray_Weight = 8;break;
        case 0x1C:Gray_Weight = 7;break;
        case 0x18:Gray_Weight = 6;break;
        case 0x10:Gray_Weight = 5;break;
        case 0x38:Gray_Weight = 4;break;
		case 0x30:Gray_Weight = 3;break;
        case 0x70:Gray_Weight = 2;break;

        case 0x20:Gray_Weight = 1;break;
        case 0x60:Gray_Weight = 0;break;
        case 0x40:Gray_Weight = -1;break;

        case 0xE0:Gray_Weight = -2;break;
        case 0xC0:Gray_Weight = -3;break;
        case 0x80:Gray_Weight = -4;break;
        case 0x1C0:Gray_Weight = -5;break;
        case 0x180:Gray_Weight = -6;break;
        case 0x100:Gray_Weight = -7;break;
        case 0x380:Gray_Weight = -8;break;
        case 0x300:Gray_Weight = -9;break;
        case 0x200:Gray_Weight = -10;break;
        case 0x700:Gray_Weight = -11;break;
        case 0x600:Gray_Weight = -12;break;
        case 0x400:Gray_Weight = -13;break;
        case 0xE00:Gray_Weight = -14;break;
        case 0xC00:Gray_Weight = -15;break;
        case 0x800:Gray_Weight = -16;break;
		
		default:
			Gray_Weight = Gray_Weight_Last;
	}
	Gray_Weight_Last = Gray_Weight;
	return Gray_Weight;
}


