#include "application.h"
#include "baifu/frames.hpp"
#include "main.h"
#include "projdefs.h"
#include "stm32f4xx_hal_tim.h"
#include "usart.h"
#include "tim.h"

#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os2.h"


#include "stm32f4xx_hal_def.h"

#include "baifu/interface/serial_interface.hpp"
#include "baifu/interface/pin_interface.hpp"
#include "baifu/controller/peripheral_controller.hpp"
#include "baifu/interface/timer_interface.hpp"
#include "baifu/controller/motor_controller.hpp"
#include "baifu/controller/encoder_controller.hpp"
#include "queues.hpp"
#include "baifu/parser.hpp"
#include "baifu/visitor.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <stdint.h>
#include <sys/types.h>

#define MOTOR_BRINGUP_SELF_TEST 0

using baifu::pin::GpioOutputPin;
using baifu::controller::LedController;
using baifu::serial::UartAsyncSerialPort;
using baifu::timer::PWMSyncTimerPort;
using baifu::timer::PROC_HandleTypeDef;
using baifu::timer::ProcessAsyncTimerPort;
using baifu::controller::MotorController;
using baifu::controller::EncoderController;
using baifu::timer::CountSyncTimerPort;


// 获取led1任务的句柄
extern "C" osThreadId_t led1TaskHandle;
// 获取led2任务的句柄
extern "C" osThreadId_t led2TaskHandle;
// 获取串口发送任务的句柄
extern "C" osThreadId_t queryTaskHandle;
// 获取串口接收任务的句柄
extern "C" osThreadId_t processTaskHandle;


// 定义controller的全局指针
UartAsyncSerialPort *gUart1 = nullptr;
PWMSyncTimerPort *gMotorTimer = nullptr;
PWMSyncTimerPort *gServoTimer = nullptr;
MotorController *gMotorController = nullptr;
EncoderController *gEncoderController = nullptr;

volatile uint32_t tim7Ticks = 0;
volatile uint32_t processTimerTicks = 0;


/**
 * @brief 通过初始化函数将全局指针放出去
 */
extern "C" void AppPeripheralsInit(void)
{
    // 串口
    static UartAsyncSerialPort serial(&huart1);
    gUart1 = &serial;


    // 定时器TIM8：电机PWM
    const int32_t motor_pwm[4] = {TIM_CHANNEL_1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_4};
    const int32_t motor_pwmn[4] = {-1, -1, -1, -1};
    // 初始化控制器
    static PWMSyncTimerPort motorTimer(&htim8, motor_pwm, motor_pwmn);
    gMotorTimer = &motorTimer;


    // 定时器TIM7：普通舵机定时器
    const int32_t no_pwm[4] = {-1, -1, -1, -1};
    // 初始化控制器
    static PWMSyncTimerPort servoTimer(&htim7, no_pwm, no_pwm);
    gServoTimer = &servoTimer;


    /*
    // 测试PWM
    gMotorTimer->setPulses(8400, 4200, 0, 0);

    gServoTimer->timElapsedCompleteCallback = []()
    {
        static uint16_t count = 0;
        if(++count >= 25)
        {
            count = 0;

            osThreadFlagsSet(led1TaskHandle, 0x02);
        }
    };
    */


    // 软件定时器1：500ms周期
    static PROC_HandleTypeDef ledTimerHandle{1000};
    static ProcessAsyncTimerPort ledTimer(&ledTimerHandle);
    ledTimer.timElapsedCompleteCallback = []()
    {
        osThreadFlagsSet(led2TaskHandle, 0x01);
    };


    // 软件定时2：100ms周期
    static PROC_HandleTypeDef testTimerHandle{100};
    static ProcessAsyncTimerPort testTimer(&testTimerHandle);
    testTimer.timElapsedCompleteCallback = []()
    {
        ++processTimerTicks;
    };


    // 电机控制器
    static MotorController motorController(*gMotorTimer);
    gMotorController = &motorController;
    gMotorController->stop(0, 0);


    // 两路硬件编码器计数接口
    static CountSyncTimerPort encoderPort1(&htim2);
    static CountSyncTimerPort encoderPort2(&htim4);

    // 编码控制器
    static EncoderController encoderController({&encoderPort1, &encoderPort2}, {1540.0f, 1540.0f}, {1, 1});
    gEncoderController = &encoderController;

    // 软件定时器 - 100ms的查询
    static PROC_HandleTypeDef encoderTimerHandle{100};
    static ProcessAsyncTimerPort encoderTimer(&encoderTimerHandle);

    // 设置回调函数
    encoderTimer.timElapsedCompleteCallback = []()
    {
        static bool first = true;
        static TickType_t lastTick = 0;

        TickType_t nowTick = xTaskGetTickCount();

        // 第一次回调
        if(first)
        {
            lastTick = nowTick;
            first = false;

            gEncoderController->sample(0.0f);

            return;
        }

        // 后续的回调
        TickType_t elapsed = nowTick - lastTick;

        if(elapsed == 0)
            return;

        lastTick = nowTick;
        // 注意上面计算的elapsed的单位是Tick，而不是s，所以这里要进行单位转换
        float dt = static_cast<float>(elapsed) / configTICK_RATE_HZ;

        gEncoderController->sample(dt);
    };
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

    // 此时调度器已经启动，可以开启定时中断
    HAL_StatusTypeDef status = gServoTimer->startIT();
    configASSERT(status == HAL_OK);

    while(1)
    {
        // 等待事件组第一位的信号 - 一直等待到信号来
        // 其中第0位是UART的数据到来信号，第1位是TIM7定时满500ms信号
        uint32_t flags = osThreadFlagsWait(0x03, osFlagsWaitAny, osWaitForever);

        // 排除错误返回值
        if(flags & osFlagsError)
            continue;

        // UART接收事件
        if(flags & 0x01)
        {
            controller1.blink(2, 100);
        }

        // TIM7定时事件
        if(flags & 0x02)
        {
            led1.toggle();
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

    #if MOTOR_BRINGUP_SELF_TEST
    {
        // 正转
        for(uint32_t i=10000; i<16800; i+=68)
        {
            gMotorController->setSpeed(0, i);
            gMotorController->setSpeed(1, i);
            vTaskDelay(pdMS_TO_TICKS(100));
        }
        vTaskDelay(pdMS_TO_TICKS(1000));

        // 滑行
        gMotorController->stop(0, 0);
        gMotorController->stop(1, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // 刹车
        gMotorController->stop(0, 1);
        gMotorController->stop(1, 1);
        vTaskDelay(pdMS_TO_TICKS(100));

        // 滑行
        gMotorController->stop(0, 0);
        gMotorController->stop(1, 0);
        vTaskDelay(pdMS_TO_TICKS(100));

        // 反转
        for(uint32_t i=10000; i<16800; i+=68)
        {
            gMotorController->setSpeed(0, -i);
            gMotorController->setSpeed(1, -i);
            vTaskDelay(pdMS_TO_TICKS(100));
        }
        vTaskDelay(pdMS_TO_TICKS(1000));

        // 滑行
        gMotorController->stop(0, 0);
        gMotorController->stop(1, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // 刹车
        gMotorController->stop(0, 1);
        gMotorController->stop(1, 1);
        vTaskDelay(pdMS_TO_TICKS(100));

        // 滑行
        gMotorController->stop(0, 0);
        gMotorController->stop(1, 0);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    #endif

    while(1)
    {
        uint32_t flags = osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever);

        if(flags & osFlagsError)
            continue;

        if(flags & 0x01)
        {
            led2.toggle();
        }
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
    configASSERT(gMotorController != nullptr);
    configASSERT(gEncoderController != nullptr);

    baifu::AppVisitor visitor(*gMotorController, *gEncoderController);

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

