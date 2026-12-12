#include "baifu/controller/peripheral_controller.hpp"
#include "FreeRTOS.h"
#include "task.h"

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
                    vTaskDelay(pdMS_TO_TICKS(delayMs));
                }
            }
            else if(numBlinks == -1)
            {
                while(true)
                {
                    ledPin_.toggle();
                    vTaskDelay(pdMS_TO_TICKS(delayMs));
                }
            }
        }
    }
}