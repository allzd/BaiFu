#include "baifu/controller/encoder_controller.hpp"

#include "FreeRTOS.h"
#include "FreeRTOSConfig.h"
#include "task.h"
#include <array>
#include <cstdint>
#include <sys/types.h>

namespace baifu
{
    namespace controller
    {
        EncoderController::EncoderController(const std::array<CountTimer*, NUM_ENCODERS> &ports,
                const std::array<float, NUM_ENCODERS> &cpr,
                const std::array<int8_t, NUM_ENCODERS> & directions
        ):  ports_(ports),
            cpr_(cpr),
            directions_(directions)
        {
            for(uint8_t i=0; i<NUM_ENCODERS; i++)
            {
                configASSERT(ports_[i] != nullptr);
                configASSERT(cpr_[i] > 0.0f);

                configASSERT(directions_[i] == 1 || directions_[i] == -1);
            }
        }

        void EncoderController::sample(float dt)
        {
            // CNT增量
            int32_t diff[NUM_ENCODERS]{};
            // CPS值
            float rawCPS[NUM_ENCODERS]{};

            // 读取对应的 CNT 增量值
            for(uint8_t i=0; i<NUM_ENCODERS; ++i)
            {
                // 方向修改
                diff[i] = ports_[i]->count() * directions_[i];
                // 计算 CPS
                if(dt > 0.0f)
                {
                    rawCPS[i] = static_cast<float>(diff[i]) / dt;
                }
            }

            // 进入临界区 - 使下列任务具有原子性
            taskENTER_CRITICAL();

            // 迁移数据
            for(uint8_t i=0; i<NUM_ENCODERS; ++i)
            {
                // 累计增量值
                states_[i].counts += diff[i];

                if(dt > 0.0f)
                {
                    // 低通滤波
                    states_[i].cps = (1.0f - ALPHA) * states_[i].cps + ALPHA * rawCPS[i];
                }
            }

            // 退出临界区
            taskEXIT_CRITICAL();
        }

        std::array<EncoderController::EncoderState, EncoderController::NUM_ENCODERS>
        EncoderController::snapshot() const
        {
            taskENTER_CRITICAL();

            auto result = states_;

            taskEXIT_CRITICAL();

            return result;
        }

        float EncoderController::getCPS(uint8_t id) const
        {
            if(id >= NUM_ENCODERS)
                return 0.0f;

            return snapshot()[id].cps;
        }

        float EncoderController::getRPM(uint8_t id) const
        {
            if(id >= NUM_ENCODERS)
                return 0.0f;

            return getCPS(id) * 60.0f / cpr_[id];
        }

        int64_t EncoderController::getCounts(uint8_t id) const
        {
            if(id >= NUM_ENCODERS)
                return 0;

            return snapshot()[id].counts;
        }

        std::array<float, EncoderController::NUM_ENCODERS>
        EncoderController::getRPMs() const
        {
            auto data = snapshot();

            std::array<float, NUM_ENCODERS> rpms{};

            for(uint8_t i=0; i<NUM_ENCODERS; ++i)
            {
                rpms[i] = data[i].cps * 60.0f / cpr_[i];
            }
            return rpms;
        }
    }
}