#ifndef BAIFU_ENCODER_CONTROLLER_HPP
#define BAIFU_ENCODER_CONTROLLER_HPP

#include "baifu/interface.hpp"
#include <array>
#include <cstdint>

namespace baifu
{
    namespace controller
    {
        class EncoderController
        {
        private:
            /**
             * @brief 电机和编码器数量
             */
            static constexpr uint8_t NUM_ENCODERS = 2;
            /**
             * @brief 一阶低通滤波系数
             */
            static constexpr float ALPHA = 0.2f;

        public:
            /**
             * @brief 构造函数
             * @param port 编码器对应的 TIM 接口
             * @param cpr Count Per Revolution
             * @param direction 编码器的方向，如果硬件和软件反向，调整这个也可以
             */
            EncoderController(
                const std::array<CountTimer*, NUM_ENCODERS> &ports,
                const std::array<float, NUM_ENCODERS> &cpr,
                const std::array<int8_t, NUM_ENCODERS> & directions);

            /**
             * @brief 更新states_ - 计数状态和计数速度
             */
            void sample(float dt);

            /**
             * @brief 获取指定电机的CPS
             */
            float getCPS(uint8_t id) const;

            /**
             * @brief 获取指定电机的转速
             */
            float getRPM(uint8_t id) const;

            /**
             * @brief 获取指定电机的累计编码器计数
             */
            int64_t getCounts(uint8_t id) const;

            /**
             * @brief 返回所有电机的转速值
             */
            std::array<float, NUM_ENCODERS> getRPMs() const;

        private:
            struct EncoderState
            {
                // 累计增量 - 计算位移
                int64_t counts = 0;
                // 计数速度 - Count Per Second - 计算转速
                float cps = 0.0f;
            };

            /**
             * @brief 编码器对应的 TIM 接口
             */
            std::array<CountTimer*, NUM_ENCODERS> ports_;

            /**
             * @brief 电机每转对应的 CNT 增量值
             */
            std::array<float, NUM_ENCODERS> cpr_;

            /**
             * @brief 编码器 AB 相方向
             */
            std::array<int8_t, NUM_ENCODERS> directions_;

            /**
             * @brief 编码器的状态
             */
            std::array<EncoderState, NUM_ENCODERS> states_{};

            /**
             * @brief 返回编码器状态
             */
            std::array<EncoderState, NUM_ENCODERS> snapshot() const;
        };
    }
}

#endif