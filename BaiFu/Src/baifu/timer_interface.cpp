#include "baifu/interface/timer_interface.hpp"
#include "FreeRTOSConfig.h"
#include "baifu/registry/handle_registry.hpp"

#include "FreeRTOS.h"
#include "stm32_hal_legacy.h"
#include "stm32f4xx_hal_def.h"
#include "stm32f4xx_hal_tim.h"
#include "stm32f4xx_hal_tim_ex.h"
#include "task.h"
#include <cstdint>

namespace baifu
{
    namespace timer
    {
        using baifu::registry::HandleRegistry;

        using TimerRegistry = HandleRegistry<PWMSyncTimerPort, TIM_HandleTypeDef>;

        PWMSyncTimerPort::PWMSyncTimerPort(TIM_HandleTypeDef *htim, const int32_t chan_pwm[4], const int32_t chan_pwmn[4])
            : PWMTimerPort(htim)
        {
            // 注册外设句柄和控制器到句柄处理对象中
            auto result = TimerRegistry::registry().emplace(htim_, this);
            configASSERT(result.second);

            // 注册回调函数
            HAL_StatusTypeDef status = TimerRegistry::registerCallbacks(htim);
            configASSERT(status == HAL_OK);

            // 根据设置启动PWM定时器
            for(uint8_t i=0; i<4; ++i)
            {
                if(chan_pwm[i] != -1)
                {
                    status = HAL_TIM_PWM_Start(htim_, chan_pwm[i]);
                    configASSERT(status == HAL_OK);
                }

                if(chan_pwmn[i] != -1)
                {
                    status = HAL_TIMEx_PWMN_Start(htim_, chan_pwmn[i]);
                    configASSERT(status == HAL_OK);
                }
            }
        }

        void PWMSyncTimerPort::setPulses(int16_t pulse1, int16_t pulse2, int16_t pulse3, int16_t pulse4)
        {
            uint32_t arr = __HAL_TIM_GET_AUTORELOAD(htim_);

            // 限幅输出
            auto clamp = [arr](int16_t pulse) -> uint32_t
            {
                if(pulse < 0)
                    return 0;

                uint32_t value = static_cast<uint32_t>(pulse);

                return value > arr ? arr+1 : value;
            };

            __HAL_TIM_SET_COMPARE(htim_, TIM_CHANNEL_1, clamp(pulse1));
            __HAL_TIM_SET_COMPARE(htim_, TIM_CHANNEL_2, clamp(pulse2));
            __HAL_TIM_SET_COMPARE(htim_, TIM_CHANNEL_3, clamp(pulse3));
            __HAL_TIM_SET_COMPARE(htim_, TIM_CHANNEL_4, clamp(pulse4));
        }


        using ProcessTimerRegistry = HandleRegistry<ProcessAsyncTimerPort, PROC_HandleTypeDef>;
        ProcessAsyncTimerPort::ProcessAsyncTimerPort(PROC_HandleTypeDef *proc):proc_(proc)
        {
            configASSERT(proc_ != nullptr);
            configASSERT(proc_->timer > 0);

            // 初始化剩余计数时间
            proc_->counter = proc_->timer;

            // 注册软件定时器对象
            auto result = ProcessTimerRegistry::registry().emplace(proc_, this);
            configASSERT(result.second);
        }

        ProcessAsyncTimerPort::~ProcessAsyncTimerPort()
        {
            ProcessTimerRegistry::registry().erase(proc_);
        }


        CountSyncTimerPort::CountSyncTimerPort(TIM_HandleTypeDef *htim) : htim_(htim)
        {
            configASSERT(htim != nullptr);

            configASSERT(__HAL_TIM_GET_AUTORELOAD(htim_) == 65535);

            __HAL_TIM_SET_COUNTER(htim_, 0);

            HAL_StatusTypeDef status = HAL_TIM_Encoder_Start(htim_, TIM_CHANNEL_ALL);

            configASSERT(status == HAL_OK);
        }

        int32_t CountSyncTimerPort::count()
        {
            int32_t now = __HAL_TIM_GET_COUNTER(htim_);

            int32_t diff = now - last_;


            // 这里做了一个假设 - 两次采样之间，编码器的实际净计数增量的绝对值一定小于半个计数周期
            // 这里是用来判断反转(计数值减小)溢出的
            if(diff > ENC_HALF_PERIOD)
            {
                diff -= ENC_PERIOD;
            }
            // 这里是用来判断正转(计数值增大)溢出的
            if(diff < -ENC_HALF_PERIOD)
            {
                diff += ENC_PERIOD;
            }

            last_ = now;
            return diff;
        }
    }
}