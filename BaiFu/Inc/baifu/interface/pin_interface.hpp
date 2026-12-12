#ifndef BAIFU_PIN_INTERFACE_HPP
#define BAIFU_PIN_INTERFACE_HPP

/** @file pin_interface.hpp
 *  @brief 将GPIO接口抽象为一个类，方便在不同的硬件平台上使用
 */

#include "stm32f4xx_hal.h"
#include "baifu/interface.hpp"

namespace baifu
{
    namespace pin
    {
        /** @brief GPIO输出引脚类
         *  @details 该类封装了GPIO输出引脚的操作，继承自基类OutputPin，实现了具体的GPIO操作
         */
        class GpioOutputPin : public baifu::OutputPin
        {
        public:
            GpioOutputPin(GPIO_TypeDef *port, uint16_t pin);
            void setHigh() override;
            void setLow() override;
            void toggle() override;

        private:
            GPIO_TypeDef *port_;
            uint16_t pin_;
        };
    }
}

#endif