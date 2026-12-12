#include "application.h"
#include "main.h"
#include "baifu/interface/pin_interface.hpp"
#include "baifu/controller/peripheral_controller.hpp"

using baifu::pin::GpioOutputPin;
using baifu::controller::LedController;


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
