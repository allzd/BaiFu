#ifndef BAIFU_MOTOR_CONTROLLER_HPP
#define BAIFU_MOTOR_CONTROLLER_HPP

#include "baifu/interface.hpp"
#include <cstdint>
#include <map>

namespace baifu
{
    namespace controller
    {
        class MotorController
        {
        public:
            MotorController(PWMTimer &port):port_(port){}

            /**
             * @brief 设置PWM输出脉冲实现电机转动
             * @param motor_id 电机的id号
             * @param pulse 脉冲数值
             */
            void setSpeed(uint8_t motor_id, int16_t pulse);

            /**
             * @brief 设置PWM输出脉冲实现电机停转
             * @param motor_id 电机的id号
             * @param brake 选择滑行停止(0)或者主动刹车(1)
             */
            void stop(uint8_t motor_id, uint8_t brake);

        private:
            PWMTimer &port_;

            /**
             * @brief 定时器自动重装值，也就是最大的CCR值
             */
            static constexpr int16_t MAX_COMMAND = 16800;

            /**
             * @brief 电机对应的PWM通道值 - 最终是从这里读取数值设置
             */
            int16_t pulse_motor_[4] = {0};

            /**
             * @brief 电机id号和对应pulse_motor_的索引关系
             */
            std::map<int, std::pair<int, int>> motor2ports_ = {
                {0, {0, 1}},
                {1, {2, 3}}
            };

            /**
             * @brief 限幅脉冲值，且不能在函数中修改this对象的成员变量
             */
            int16_t clamp(int16_t pulse) const;

            /**
             * @brief 忽略电机的死区
             */
            int16_t ignore_dead_zone(int16_t pulse) const;

            /**
             * @brief 电机死区值，当前配置大概是9900的刚开始转
             */
            static constexpr int16_t MOTOR_IGNORE_PULSE = 9900;
        };
    }
}

#endif