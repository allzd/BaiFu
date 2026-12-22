#ifndef BAIFU_PARSER_HPP
#define BAIFU_PARSER_HPP

#include "baifu/frames.hpp"
#include "definitions.hpp"
#include "utils.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <sys/types.h>

namespace baifu
{
    /**
     * @brief 将接收到的串口缓冲数据一阵一阵的解析成一个RawFrame类型数据
     */
    class FrameParser
    {
    public:
        /**
         * @brief 一帧一帧的解析到outRaw中
         * @param byte 一帧数据
         * @param outRaw 输出结果
         * @return 解析是否成功
         */
        bool push(uint8_t byte, RawFrame &outRaw)
        {
            switch (state_)
            {
                case S_WAIT_SOF:
                    // 找起始帧
                    if(byte == SOF)
                        state_ = S_TYPE;
                    break;

                case S_TYPE:
                    // 判断指令类型
                    cur_.type = byte;
                    state_ = S_LEN;
                    break;

                case S_LEN:
                    // 确定数据长度
                    cur_.len = byte;
                    // 数据长度太长，退出
                    if(cur_.len > MAX_PAYLOAD)
                    {
                        reset();
                        break;
                    }

                    idx_ = 0;
                    // 根据数据长度决定是否要跳过数据解析
                    state_ = (cur_.len == 0)? S_CRC_HI: S_PAYLOAD;
                    break;

                case S_PAYLOAD:
                    // 根据数据长度不断的放入数据
                    cur_.payload[idx_++] = byte;
                    if(idx_ >= cur_.len)
                        state_ = S_CRC_HI;
                    break;

                case S_CRC_HI:
                    // 得到CRC校验的高位
                    cur_.crc = static_cast<uint16_t>(byte) << 8;
                    state_ = S_CRC_LO;
                    break;

                case S_CRC_LO:
                    //得到CRC校验的低位
                    cur_.crc |= byte;
                    state_ = S_EOF;
                    break;

                case S_EOF:
                    // 得到帧尾数据
                    if(byte == EOF_)
                    {
                        // 进行CRC校验
                        uint8_t tmp[2+MAX_PAYLOAD];
                        tmp[0] = cur_.type;
                        tmp[1] = cur_.len;

                        std::memcpy(&tmp[2], cur_.payload, cur_.len);

                        if(crc16_ccitt(tmp, cur_.len+2) == cur_.crc)
                        {
                            outRaw = cur_;

                            reset();
                            return true;
                        }
                    }
                    reset();
                    break;
            }
            return false;
        }

    private:

        /**
         * @brief 帧处理状态
         */
        enum State
        {
            S_WAIT_SOF,
            S_TYPE,
            S_LEN,
            S_PAYLOAD,
            S_CRC_HI,
            S_CRC_LO,
            S_EOF
        };


        /**
         * @brief 处理帧时候的状态
         */
        State state_ = S_WAIT_SOF;


        /**
         * @brief 当前的帧数
         */
        RawFrame cur_{};

        /**
         * @brief 解析帧中数据的时候的计数值
         */
        uint8_t idx_ = 0;

        /**
         * @brief 设置当前帧处理为初始状态
         */
        void reset()
        {
            state_ = S_WAIT_SOF;
            idx_ = 0;
        }
    };

    /**
     * @brief 根据指令类型进行帧类型的转换
     */
    class FrameDecoder
    {
    public:
        const Frame *decode(const RawFrame &rf)
        {
            switch (rf.type)
            {
                // Ping指令
                case FT_Ping:
                {
                    if(rf.len == 0)
                        return &ping_;
                    break;
                }
                // 电机转动指令
                case FT_MotorMove:
                {
                    // 判断指令长度是否合法
                    if(rf.len != 3)
                        return nullptr;

                    // 判断电机id是否合法
                    if((rf.payload[0] > 2) || (rf.payload[0] < 1))
                        return nullptr;

                    // 获取电机id号
                    uint8_t motor_id = rf.payload[0] - 1;
                    // 获取CCR的值 - 大端模式
                    uint16_t raw = (static_cast<uint16_t>(rf.payload[1]) << 8) | rf.payload[2];

                    // 保存数据并返回
                    motorSpeed_.motor = motor_id;
                    motorSpeed_.pulse = static_cast<int16_t>(raw);
                    return &motorSpeed_;
                    break;
                }
                // 电机停转指令
                case FT_MotorStop:
                {
                    // 判断指令长度是否合法
                    if(rf.len != 2)
                        return nullptr;

                    // 判断电机id是否合法
                    if((rf.payload[0] > 2) || (rf.payload[0] < 1))
                        return nullptr;

                    // 判断刹车数据是否合法
                    if(rf.payload[1] > 1)
                        return nullptr;

                    // 保存数据并返回
                    motorStop_.motor = rf.payload[0] - 1;
                    motorStop_.brake = rf.payload[1];
                    return &motorStop_;
                    break;
                }

                // 电机查询转速指令
                case FT_EncoderGetValues:
                {
                    if(rf.len != 0)
                        return nullptr;
                    return &encoderGetValues_;
                }
            }
            return nullptr;
        }
    private:
        PingFrame ping_;
        MotorSpeedFrame motorSpeed_;
        MotorStopFrame motorStop_;
        EncoderGetValuesFrame encoderGetValues_;
    };
}

#endif