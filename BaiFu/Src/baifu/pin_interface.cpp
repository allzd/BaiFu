#include "baifu/interface/pin_interface.hpp"

namespace baifu
{
    namespace pin
    {
        GpioOutputPin::GpioOutputPin(GPIO_TypeDef *port, uint16_t pin)
            : port_(port), pin_(pin)
        {
        }

        void GpioOutputPin::setHigh()
        {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_SET);
        }

        void GpioOutputPin::setLow()
        {
            HAL_GPIO_WritePin(port_, pin_, GPIO_PIN_RESET);
        }

        void GpioOutputPin::toggle()
        {
            HAL_GPIO_TogglePin(port_, pin_);
        }
    }
}