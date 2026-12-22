#ifndef BAIFU_HANDLE_REGISTRY_HPP
#define BAIFU_HANDLE_REGISTRY_HPP

#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_def.h"
#include "stm32f4xx_hal_tim.h"
#include "stm32f4xx_hal_uart.h"
#include <cstdint>
#include <type_traits>
#include <unordered_map>

namespace baifu
{
    namespace registry
    {
        template <typename Controller, typename HandleType>
        /** @brief 控制器句柄注册表
         *  @details 该类用于在HAL库中注册控制器的回调函数，并将硬件句柄与控制器实例进行映射
         */
        class HandleRegistry
        {
        public:
            /** @brief 获取共享得映射表
             *  @param handle 外设的句柄
             *  @param instance 控制器实例
             */
            static std::unordered_map<HandleType*, Controller*> &registry()
            {
                static std::unordered_map<HandleType *, Controller *> reg;
                return reg;
            }

            /** @brief 根据硬件句柄查找控制器对象
             *  @param handle 外设的句柄
             *  @return 控制器实例指针，如果未找到则返回nullptr
             */
            static Controller* from(HandleType* handle)
            {
                auto &reg = registry();
                auto it = reg.find(handle);

                return (it == reg.end()) ? nullptr : it->second;
            }

            /** @brief 向HAL库注册不同控制器的回调函数
             *  @param h 外设的句柄，如串口或定时器
             *  @return HAL状态类型
             */
            static HAL_StatusTypeDef registerCallbacks(HandleType* h)
            {
                // 根据外设区分编译不同的类
                if constexpr (std::is_same_v<HandleType, UART_HandleTypeDef>)
                {
                    HAL_StatusTypeDef status;
                    // 注册发送回调函数 - 发送完成回调
                    status = HAL_UART_RegisterCallback(h, HAL_UART_TX_COMPLETE_CB_ID, &HandleRegistry::C_TxCplt);

                    if(status != HAL_OK)
                        return status;
                    
                    // 注册接收回调函数 - 接收事件回调
                    return HAL_UART_RegisterRxEventCallback(h, &HandleRegistry::C_RxEvent);
                }

                else if constexpr (std::is_same_v<HandleType, TIM_HandleTypeDef>)
                {
                    // 注册定时器回调函数 - 定时器周期结束回调
                    return HAL_TIM_RegisterCallback(h, HAL_TIM_PERIOD_ELAPSED_CB_ID, &HandleRegistry::C_TimPeriodElapsed);
                }

                else
                {
                    return HAL_ERROR;
                }
            }

        private:
            /** @brief 将发送完成事件转发给控制器
             *  @param h UART句柄
             */
            static void C_TxCplt(HandleType* h)
            {
                auto *inst = from(h);

                if(inst && inst->txCompleteCallback)
                {
                    inst->txCompleteCallback();
                }
            }

            /** @brief 将接收事件转发给控制器
             *  @param h UART句柄
             *  @param size 接收到的数据大小
             */
            static void C_RxEvent(HandleType* h, uint16_t size)
            {
                auto *inst = from(h);

                if(inst && inst->rxEventCallback)
                {
                    inst->rxEventCallback(size);
                }
            }

            static void C_TimPeriodElapsed(HandleType *h)
            {
                auto *inst = from(h);

                if(inst && inst->timElapsedCompleteCallback)
                {
                    inst->timElapsedCompleteCallback();
                }
            }
        };
    }
}


#endif