#ifndef BAIFU_TIMER_INTERFACE_HPP
#define BAIFU_TIMER_INTERFACE_HPP

#include "baifu/interface.hpp"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"
#include "stm32f4xx_hal_tim.h"

#include <cstdint>
#include <functional>

namespace baifu
{
    namespace timer
    {
        /**
         * @brief PWM定时器端口相关的基类
         * @details 主要就是减少重复代码，后续会开发同步和异步的，但是好像实际上只用到了同步的
         */
        class PWMTimerPort : public baifu::PWMTimer
        {
        public:
            explicit PWMTimerPort(TIM_HandleTypeDef* htim) : htim_(htim){}

        protected:
            TIM_HandleTypeDef * htim_;
        };

        /**
         * @brief 同步更新下的PWM定时器端口类
         */
        class PWMSyncTimerPort : public PWMTimerPort
        {
        public:
            PWMSyncTimerPort(TIM_HandleTypeDef *htim, const int32_t chan_pwm[4], const int32_t chan_pwmn[4]);

            // 禁止拷贝构造和拷贝赋值
            PWMSyncTimerPort(const PWMSyncTimerPort &) = delete;
            PWMSyncTimerPort &operator=(const PWMSyncTimerPort &) = delete;

            /**
             * @brief 设定四个通道的CCR值
             * @param pulse1 通道1
             * @param pulse2 通道2
             * @param pulse3 通道3
             * @param pulse4 通道4
             */
            void setPulses(int16_t pulse1, int16_t pulse2, int16_t pulse3, int16_t pulse4) override;

            /**
             * @brief 获取计数器的值
             * @return 计数值
             */
            uint32_t getCounter() const
            {
                return __HAL_TIM_GET_COUNTER(htim_);
            }

            /**
             * @brief 设置自动重装值
             * @param arr 自动重装值
             */
            void setAutoreload(uint32_t arr)
            {
                __HAL_TIM_SET_AUTORELOAD(htim_, arr);
            }

            /**
             * @brief 当前计数值清零
             */
            void resetCounter()
            {
                __HAL_TIM_SET_COUNTER(htim_, 0);
            }

            /**
             * @brief 启动定时器中断
             * @return 启动结果
             */
            HAL_StatusTypeDef startIT()
            {
                // 先清除标志位
                __HAL_TIM_CLEAR_FLAG(htim_, TIM_FLAG_UPDATE);

                // 再启动中断
                return HAL_TIM_Base_Start_IT(htim_);
            }

            /**
             * @brief 停止中断
             * @return 状态结果
             */
            HAL_StatusTypeDef stopIT()
            {
                return HAL_TIM_Base_Stop_IT(htim_);
            }

            /**
             * @brief 回调函数
             */
            std::function<void()> timElapsedCompleteCallback;
        };

        /**
         * @brief 软件定时器句柄
         */
        struct PROC_HandleTypeDef
        {
            uint16_t timer;
            uint16_t counter = 0;
        };

        /**
         * @brief 基于周期任务的软件定时器
         */
        class ProcessAsyncTimerPort
        {
        public:
            explicit ProcessAsyncTimerPort(PROC_HandleTypeDef* proc);

            ~ProcessAsyncTimerPort();

            // 禁止拷贝构造和拷贝赋值
            ProcessAsyncTimerPort(const ProcessAsyncTimerPort &) = delete;
            ProcessAsyncTimerPort &operator=(const ProcessAsyncTimerPort &) = delete;

            // 定时完成回调函数
            std::function<void()> timElapsedCompleteCallback;

        private:
            PROC_HandleTypeDef* proc_;
        };

        /**
         * @brief 编码器处理类
         */
        class CountSyncTimerPort : public CountTimer
        {
        public:
            explicit CountSyncTimerPort(TIM_HandleTypeDef *htim);

            // 禁止拷贝赋值和拷贝构造
            CountSyncTimerPort(const CountSyncTimerPort &) = delete;
            CountSyncTimerPort &operator=(const CountSyncTimerPort &) = delete;

            /**
             * @brief 计算上次调用到本次调用之间的有符号计数增量
             */
            int32_t count() override;
        private:
            TIM_HandleTypeDef *htim_;

            int32_t last_ = 0;

            static constexpr int32_t ENC_PERIOD = 65536;

            static constexpr int32_t ENC_HALF_PERIOD = ENC_PERIOD/2;
        };
    }
}

#endif