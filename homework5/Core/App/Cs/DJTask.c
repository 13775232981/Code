#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "tim.h"
#include "gpio.h"
#include "CRCs.h"
#include "statenow.h"

void StartDJTask(void *argument)
{
	ModeState statedj = MODE_LESS;
	ModeState statenow = MODE_LESS;
	uint16_t angle = 90U;
	uint16_t lasta = 90U;
	uint16_t ccr = 150U;
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, 150);
	for(;;)
	{
		statenow = mode;
		if(statenow != statedj)
		{
			statedj = statenow;
		}
		
		if(statedj == MODE_LESS)
		{
			angle = 90U;
			ccr = 150U;
			
		}
		else if(statedj == MODE_HAND)
		{
			angle = angle_hand;
			ccr = 50U + (angle * 200U / 180U);
			
		}
		else if(statedj == MODE_COM)
		{
			angle = angle_com;
			ccr = 50U + (angle * 200U / 180U);
		}
		
		
		if(lasta > angle)
		{
			if(lasta - angle > 10U)
			{
				lasta = lasta - 10U;
			}
			else
			{
				lasta = angle;
			}
		}
		else if(lasta < angle)
		{
			if(angle - lasta > 10U)
			{
				lasta = lasta + 10U;
			}
			else
			{
				lasta = angle;
			}
		}
		ccr = 50U + (lasta * 200U / 180U);
		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_3, ccr);
		osDelay(20);
	}
}
