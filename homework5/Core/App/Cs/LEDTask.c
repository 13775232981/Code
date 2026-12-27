#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "statenow.h"

void StartLEDTask(void *argument)
{
	ModeState modeled = MODE_LESS;
	ModeState modenow = MODE_LESS;
	uint32_t t = 0U;
	uint32_t now = 0U;
	t = osKernelGetTickCount();
	
	for(;;)
	{
		now = osKernelGetTickCount();
		modenow = mode;
		
		if(modenow != modeled)
		{
			modeled = modenow;
			t = now;
		
		}
		if(modeled == MODE_LESS && (now - t) >= 500U)
		{
			HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
			t = now;
		}
		else if(modeled == MODE_HAND)
		{
			HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
			
		}
		else if(modeled == MODE_COM && (now - t) >= 100U)
		{
			HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
			t = now;
		}
		
		
		osDelay(10);
	}
}
