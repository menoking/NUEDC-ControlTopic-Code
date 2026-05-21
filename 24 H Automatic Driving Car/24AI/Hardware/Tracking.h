#ifndef   __TRACKING_H__
#define   __TRACKING_H__

#include "ti_msp_dl_config.h"
#include <stdbool.h>
#include "stdint.h"

uint16_t Tracks_Sensor_GetEightValue(void);
int Track_SumEight(uint16_t Gray_State);
float Tracks_GrayJudgementEight(uint16_t Gray_State);

uint16_t Tracks_Sensor_GetTwelveValue(void);
int Track_SumTwelve(uint16_t Gray_State);
float Tracks_GrayJudgementTwelve(uint16_t Gray_State);


#endif
