#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "usart.h"
#include "gpio.h"
#include "CRCs.h"
#include "statenow.h"

static volatile uint8_t data[3];
static volatile uint8_t used = 1U;

void StartUartTask(void *argument)
{
	uint16_t a = 0U;
	
	HAL_UART_Receive_IT(&huart1, (uint8_t *)data, 3);
	for(;;)
	{
		if(used == 0U)
		{
			if ((data[0] == 0xA5U) && (data[1] <= 0xB4U) && (CRC08_Calculate((uint8_t *)data, 2U) == data[2]))
			{
				a = data[1];
				angle_com = a;
				HAL_UART_Transmit(&huart1, (uint8_t *)data, 3, 1);
			}
			used = 1U;
			HAL_UART_Receive_IT(&huart1, (uint8_t *)data, 3);
		}
		osDelay(10);
	}
	
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    

    if (huart == &huart1)
    {
        used = 0U;
    }
}
