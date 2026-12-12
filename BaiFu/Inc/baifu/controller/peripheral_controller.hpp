#ifndef BAIFU_PERIPHERAL_CONTROLLER_HPP
#define BAIFU_PERIPHERAL_CONTROLLER_HPP

#include "baifu/interface.hpp"
#include <cstdint>

namespace baifu
{
    namespace controller
    {
        /** @brief 封装了LED对象的操作
         *  @details 目前仅实现了LED闪烁功能，后续可以扩展其他外设的控制功能
         */
        class LedController
        {
        public:
            LedController(OutputPin &ledPin) : ledPin_(ledPin) {}
            /** @brief 控制LED闪烁
             * @param numBlinks 闪烁次数，-1表示无限循环
             * @param delayMs 高低电平持续时间（毫秒）
             */
            void blink(int16_t numBlinks, uint16_t delayMs);
        private:
            OutputPin &ledPin_;
        };
    }
}

#endif