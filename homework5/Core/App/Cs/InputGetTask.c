#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "adc.h"
#include "statenow.h"

volatile ModeState mode = MODE_LESS;
volatile uint16_t angle_hand = 90U;
volatile uint16_t angle_com = 90U;

void StartInputGetTask(void *argument)
{
	uint8_t btime = 0U;
	uint8_t ispressed = 0U;
	
	for(;;)
	{
		if(HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET)
		{
			btime++;
			if(btime >= 3U && HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET && ispressed == 0U)
			{
				ispressed = 1U;
				switch (mode)
				{
						case MODE_LESS:
							mode = MODE_HAND;
							break;

						case MODE_HAND:
							mode = MODE_COM;
							break;

						case MODE_COM:
						default:
							mode = MODE_LESS;
							break;
				}
				
				btime = 0U;
			}
			
		}
		else if(HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_SET)
		{
			btime = 0U;
			ispressed = 0U;
		}
		
		if(mode == MODE_HAND)
		{
			uint16_t value = HAL_ADC_GetValue(&hadc1);
			uint16_t a = 0U;
			a = (value * 180U + 2047U) / 4095U;
			if(a >= 180U)
			{
				a = 180U;
			}
			
			angle_hand = a;
		}
		osDelay(10);
	}
}
