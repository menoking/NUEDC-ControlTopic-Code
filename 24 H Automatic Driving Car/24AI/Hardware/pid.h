#ifndef   __PID_H__
#define   __PID_H__

#include "stdint.h"

#define Integration_Max        1000
#define Output_Max             1000

typedef struct
{
	float Kp;
	float Ki;
	float Kd;
	
	float Error;
	float Error_Last;
	float Error_Last_Last;
	float Error_Integration;
	
	float Output;
}PID_Parameter;

void PID_SetParameter(float Kp,float Ki,float Kd,PID_Parameter *PIDPr);
float PID_Position(float ActualValue,float TargetValue,PID_Parameter *PIDPr);//位置式
float PID_Incremental(float ActualValue, float TargetValue, PID_Parameter *PIDPr);//增量式
float PID_Calculate(float Measure,  float Target,PID_Parameter *pid);

#endif
