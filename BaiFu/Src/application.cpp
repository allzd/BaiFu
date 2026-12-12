#include "application.h"
#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os2.h"

#include "baifu/interface/pin_interface.hpp"
#include "baifu/controller/peripheral_controller.hpp"

using baifu::pin::GpioOutputPin;
using baifu::controller::LedController;


extern "C" void vLed1_Task(void *argument)
{
    (void) argument;

    GpioOutputPin led1(LED1_GPIO_Port, LED1_Pin);

    LedController controller1(led1);

    led1.setHigh();

    while(1)
    {
        controller1.blink(6, 100);
    }
}


extern "C" void vLed2_Task(void *argument)
{
    (void) argument;

    GpioOutputPin led2(LED2_GPIO_Port, LED2_Pin);

    LedController controller2(led2);

    led2.setHigh();

    while(1)
    {
        controller2.blink(4, 500);
    }
}


void AppLoop(void)
{
    GpioOutputPin led1(LED1_GPIO_Port, LED1_Pin);
    GpioOutputPin led2(LED2_GPIO_Port, LED2_Pin);

    LedController controller1(led1);
    LedController controller2(led2);

    led1.setHigh();
    led2.setHigh();

    controller1.blink(6, 100);
    controller2.blink(4, 500);
}

