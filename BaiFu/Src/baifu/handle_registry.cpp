#include "baifu/registry/handle_registry.hpp"
#include "baifu/interface/timer_interface.hpp"

#include "FreeRTOS.h"
#include "portmacro.h"
#include "projdefs.h"
#include "task.h"
#include <cstdint>

using baifu::registry::HandleRegistry;
using baifu::timer::PROC_HandleTypeDef;
using  baifu::timer::ProcessAsyncTimerPort;

using ProcessTimerRegistry = HandleRegistry<ProcessAsyncTimerPort, PROC_HandleTypeDef>;


extern "C" void v2Process_Task(void *argument)
{
    (void) argument;

    // 获取软件定时器注册表的引用
    auto &registry = ProcessTimerRegistry::registry();

    // 保存上一次系统节拍
    TickType_t lastTick = xTaskGetTickCount();

    while(1)
    {
        vTaskDelay(pdMS_TO_TICKS(1));

        TickType_t nowTick = xTaskGetTickCount();

        // 计算实际系统经过的系统节拍
        TickType_t elapsed = nowTick - lastTick;
        lastTick = nowTick;

        // 遍历所有软件定时器
        for(auto &[handler, controller]:registry)
        {
            // 定时尚未结束
            if(elapsed < handler->counter)
            {
                handler->counter -= elapsed;
                continue;
            }

            // 计算超时时间
            uint32_t overdue = elapsed - handler->counter;

            // 重新装载 - 如果超时时间超过一个基本的定时周期则跳过一次定时周期，保留原来的计时相位
            handler->counter = handler->timer - overdue % handler->timer;

            // 执行定时完成回调
            if(controller && controller->timElapsedCompleteCallback)
            {
                controller->timElapsedCompleteCallback();
            }
        }
    }
}