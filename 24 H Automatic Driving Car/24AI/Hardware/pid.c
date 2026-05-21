#include "pid.h"

void PID_SetParameter(float Kp,float Ki,float Kd,PID_Parameter *PIDPr)
{
	PIDPr->Kp = Kp;
	PIDPr->Ki = Ki;
	PIDPr->Kd = Kd;
}

float PID_Position(float ActualValue,float TargetValue,PID_Parameter *PIDPr)
{
	PIDPr->Error_Last = PIDPr->Error;
	PIDPr->Error = TargetValue - ActualValue;
	
	PIDPr->Error_Integration += PIDPr->Error;
	
	if(PIDPr->Error_Integration > Integration_Max)PIDPr->Error_Integration = Integration_Max;
	if(PIDPr->Error_Integration < -Integration_Max)PIDPr->Error_Integration = -Integration_Max;

	
	PIDPr->Output = PIDPr->Kp * PIDPr->Error +PIDPr->Kd * (PIDPr->Error - PIDPr->Error_Last)+PIDPr->Ki * PIDPr->Error_Integration;
	
	if(PIDPr->Output > Output_Max)PIDPr->Output = Output_Max;
	if(PIDPr->Output < -Output_Max)PIDPr->Output = -Output_Max;
	
	return PIDPr->Output;
}

float PID_Incremental(float ActualValue, float TargetValue, PID_Parameter *PIDPr)
{
    PIDPr->Error = TargetValue - ActualValue;
    
    // 计算比例项
    float P_Output = PIDPr->Kp * (PIDPr->Error - PIDPr->Error_Last);
    
    // 计算微分项，注意防止微分kick（可选）
    float D_Output = PIDPr->Kd * (PIDPr->Error - 2*PIDPr->Error_Last + PIDPr->Error_Last_Last); 
	
	//积分项
	float I_Output = PIDPr->Ki * PIDPr->Error;
    
    // 总输出为各部分之和
    float Output_Increment = P_Output + D_Output + I_Output;
    
    // 输出限幅
    PIDPr->Output += Output_Increment; // 这里是增量累加到输出上
	
    if(PIDPr->Output > Output_Max) PIDPr->Output = Output_Max;
    if(PIDPr->Output < -Output_Max) PIDPr->Output = -Output_Max;
	
	// 更新上次误差值
	PIDPr->Error_Last_Last = PIDPr->Error_Last;
    PIDPr->Error_Last = PIDPr->Error;
	
	
    return PIDPr->Output;
}


float PID_Calculate(float Measure,float Target,PID_Parameter *pid)
{
    float KpOut,KiOut,KdOut;
	pid->Error = Target - Measure;//计算当前误差 

    KpOut = pid->Kp * (pid->Error);//比例计算，Kp*当前误差
    KiOut += pid->Ki * (pid->Error);//积分计算，Ki*误差累加值
	if(KiOut > Integration_Max)KiOut = Integration_Max;
	if(KiOut < -Integration_Max)KiOut = -Integration_Max;
    KdOut = pid->Kd * (pid->Error - pid->Error_Last);//微分计算，Kd*(当前误差-上一次误差)

    pid->Output = KpOut + KiOut + KdOut;//PID计算

    if(pid->Output > Output_Max) pid->Output = Output_Max;
    if(pid->Output < -Output_Max) pid->Output = -Output_Max;

	pid->Error_Last_Last = pid->Error_Last;
	pid->Error_Last = pid->Error;

    return pid->Output;
}


