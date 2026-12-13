#include "application.h"
#include "baifu/frames.hpp"
#include "main.h"
#include "usart.h"

#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os2.h"


#include "stm32f4xx_hal_def.h"

#include "baifu/interface/serial_interface.hpp"
#include "baifu/interface/pin_interface.hpp"
#include "baifu/controller/peripheral_controller.hpp"
#include "queues.hpp"
#include "baifu/parser.hpp"
#include "baifu/visitor.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <sys/types.h>

using baifu::pin::GpioOutputPin;
using baifu::controller::LedController;
using baifu::serial::UartAsyncSerialPort;


// 获取led1任务的句柄
extern "C" osThreadId_t led1TaskHandle;
// 获取串口发送任务的句柄
extern "C" osThreadId_t queryTaskHandle;
// 获取串口接收任务的句柄
extern "C" osThreadId_t processTaskHandle;

// 定义一个全局指针
UartAsyncSerialPort *gUart1 = nullptr;


/**
 * @brief 通过初始化函数将全局指针放出去
 */
extern "C" void AppPeripheralsInit(void)
{
    static UartAsyncSerialPort serial(&huart1);
    gUart1 = &serial;
}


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
 * @brief 串口接收处理任务
 * @details 不断通过队列将接收到的串口缓冲区的数据放到队列中去
 */
extern "C" void vCommand_Task(void *argument)
{
    (void) argument;

    // 串口完成一次数据缓冲区的保存之后的回调函数
    gUart1->rxEventCallback = [](uint16_t size)
    {
        Message m{};

        // 数据长度合规
        if(size > 0 && size <= sizeof(m.data))
        {
            // 保存数据
            m.size = size;
            std::memcpy(m.data, gUart1->getData(), size);
            // 将数据放到队列中
            osStatus_t status = osMessageQueuePut(processQueue, &m, 0, 0);

            // 成功把数据放到队列中，给led1一个事件组信号
            if(status == osOK)
            {
                osThreadFlagsSet(led1TaskHandle, 0x01);
            }
        }
        // 重新启动下一次接收
        HAL_StatusTypeDef status = gUart1->receiveToIdle();
        configASSERT(status == HAL_OK);
    };
    // 启动第一次异步接收
    HAL_StatusTypeDef status = gUart1->receiveToIdle();
    configASSERT(status == HAL_OK);

    while (1)
    {
        osDelay(1000);
    }
}


/**
 * @brief 接收到的串口数据解析任务
 * @details 将队列中接收到的数据进行解析，并执行相关的app业务逻辑
 */
extern "C" void vProcess_Task(void *argument)
{
    (void) argument;

    baifu::FrameParser parser;
    baifu::FrameDecoder decoder;
    baifu::AppVisitor visitor;

    Message m{};

    while(1)
    {
        if(osMessageQueueGet(processQueue, &m, nullptr, osWaitForever) == osOK)
        {
            baifu::RawFrame rf{};

            for(uint16_t i=0; i<m.size; i++)
            {
                if(parser.push(m.data[i], rf))
                {
                    const baifu::Frame *f = decoder.decode(rf);
                    if(f != nullptr)
                    {
                        f->accept(visitor);
                    }
                }
            }
        }
    }
}

/**
 * @brief 串口发送任务
 * @details 将queryQueue队列中的数据进行发送
 */
extern "C" void vQuery_Task(void *argument)
{
    (void) argument;

    gUart1->txCompleteCallback = []()
    {
        osThreadFlagsSet(queryTaskHandle, 0x01);
    };

    Message m{};

    while(1)
    {
        // 等待发送数据的到来
        if(osMessageQueueGet(queryQueue, &m, nullptr, osWaitForever) == osOK)
        {
            int status = gUart1->transmit(m.data, m.size);

            configASSERT(status == HAL_OK);

            // 等待发送完成
            uint32_t flags = osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever);
            configASSERT(flags == 0x01);
        }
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

