#include "application.h"
#include "main.h"
#include "usart.h"

#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os2.h"


#include "stm32f4xx_hal_def.h"

#include "baifu/interface/serial_interface.hpp"
#include "baifu/interface/pin_interface.hpp"
#include "baifu/controller/peripheral_controller.hpp"

using baifu::pin::GpioOutputPin;
using baifu::controller::LedController;
using baifu::serial::UartAsyncSerialPort;


// 获取led1任务的句柄
extern "C" osThreadId_t led1TaskHandle;


/**
 * @brief LED1任务函数
 */
extern "C" void vLed1_Task(void *argument)
{
    (void) argument;

    GpioOutputPin led1(LED1_GPIO_Port, LED1_Pin);

    LedController controller1(led1);

    led1.setHigh();

    while(1)
    {
        // 等待事件组第一位的信号 - 一直等待到信号来
        uint32_t flag = osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever);

        // 一旦等待成功，则自动清除信号
        if(flag == 0x01)
        {
            controller1.blink(2, 100);
        }
    }
}

/**
 * @brief LED2任务函数
 */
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

/**
 * @brief 串口接收处理任务函数
 */
extern "C" void vCommand_Task(void *argument)
{
    (void) argument;
    static UartAsyncSerialPort serial(&huart1);

    // 定义接收事件发生后的处理逻辑 - 设置回调函数实现方式
    serial.rxEventCallback = [](uint16_t size)
    {
        // 只要有数据，就给led1一个事件组信号
        if(size>0)
        {
            osThreadFlagsSet(led1TaskHandle, 0x01);
        }

        // 重新启动下一次接收
        HAL_StatusTypeDef status = serial.receiveToIdle();

        configASSERT(status == HAL_OK);
    };

    // 启动第一次异步接收
    HAL_StatusTypeDef status = serial.receiveToIdle();

    configASSERT(status == HAL_OK);

    while(1)
    {
        osDelay(1000);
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

