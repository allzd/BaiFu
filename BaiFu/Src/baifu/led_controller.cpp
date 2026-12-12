#include "baifu/controller/peripheral_controller.hpp"
#include "stm32f4xx_hal.h"

namespace baifu
{
    namespace controller
    {
        void LedController::blink(int16_t numBlinks, uint16_t delayMs)
        {
            if(numBlinks > 0)
            {
                for(int16_t i=0; i<numBlinks; ++i)
                {
                    ledPin_.toggle();
                    HAL_Delay(delayMs);
                }
            }
            else if(numBlinks == -1)
            {
                while(true)
                {
                    ledPin_.toggle();
                    HAL_Delay(delayMs);
                }
            }
        }
    }
}