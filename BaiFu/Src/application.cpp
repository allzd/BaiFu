#include "application.h"
#include "main.h"


void AppLoop(void)
{
    HAL_GPIO_TogglePin(LED1_GPIO_Port, LED2_Pin);
    HAL_Delay(500);
}