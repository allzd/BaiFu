#include "baifu/controller/motor_controller.hpp"
#include <cstdint>

namespace baifu
{
    namespace controller
    {
        int16_t MotorController::ignore_dead_zone(int16_t pulse) const
        {
            if((0 < pulse) && (pulse < MOTOR_IGNORE_PULSE))
                return MOTOR_IGNORE_PULSE;

            if((0 > pulse) && (pulse > -MOTOR_IGNORE_PULSE))
                return -MOTOR_IGNORE_PULSE;

            return pulse;
        }

        int16_t MotorController::clamp(int16_t pulse) const
        {
            if(pulse > MAX_COMMAND)
                return MAX_COMMAND;

            if(pulse < -MAX_COMMAND)
                return -MAX_COMMAND;

            return pulse;
        }

        void MotorController::setSpeed(uint8_t motor_id, int16_t pulse)
        {

            // 忽略死区
            pulse = ignore_dead_zone(pulse);
            // 限幅
            pulse = clamp(pulse);

            // 当前仅支持两个电机
            if(motor_id >= 2)
                return;

            // 根据id号获取要修改的PWM通道
            const auto &pair = motor2ports_[motor_id];

            // 修改通道值
            if(pulse >= 0)
            {
                pulse_motor_[pair.first] = pulse;
                pulse_motor_[pair.second] = 0;
            }
            else
            {
                pulse_motor_[pair.first] = 0;
                pulse_motor_[pair.second] = -pulse;
            }

            port_.setPulses(pulse_motor_[0], pulse_motor_[1], pulse_motor_[2], pulse_motor_[3]);
        }

        void MotorController::stop(uint8_t motor_id, uint8_t brake)
        {
            if(motor_id >= 2)
                return;

            // 根据id号获取要修改的PWM通道
            const auto &pair = motor2ports_[motor_id];

            // 主动刹车
            if(brake > 0)
            {
                pulse_motor_[pair.first] = MAX_COMMAND;
                pulse_motor_[pair.second] = MAX_COMMAND;
            }
            // 滑行停止
            else
            {
                pulse_motor_[pair.first] = 0;
                pulse_motor_[pair.second] = 0;
            }

            port_.setPulses(pulse_motor_[0], pulse_motor_[1], pulse_motor_[2], pulse_motor_[3]);
        }
    }
}