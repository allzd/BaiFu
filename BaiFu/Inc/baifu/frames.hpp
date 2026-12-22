#ifndef BAIFU_FRAMES_HPP
#define BAIFU_FRAMES_HPP

#include "definitions.hpp"
#include <cstdint>

namespace baifu
{
    /**
     * @brief 指令枚举类型
     */
    enum FrameType: uint8_t
    {
        FT_Ping = 0x01,
        FT_MotorMove = 0x02,
        FT_MotorStop = 0x03,
        FT_EncoderGetValues = 0x07
    };

    /**
     * @brief 原始数据帧 - 保存通信中提取出来的信息
     */
    struct RawFrame
    {
        uint8_t type;
        uint8_t len;
        uint8_t payload[MAX_PAYLOAD];
        uint16_t crc;
    };

    // 只是定义一下，因为FrameVisitor要用
    struct PingFrame;
    struct MotorSpeedFrame;
    struct MotorStopFrame;
    struct EncoderGetValuesFrame;

    /**
     * @brief 数据帧业务层抽象基类
     */
    struct FrameVisitor
    {
        virtual ~FrameVisitor() = default;
        virtual void visit(const PingFrame &f) = 0;
        virtual void visit(const MotorSpeedFrame &f) = 0;
        virtual void visit(const MotorStopFrame &f) = 0;
        virtual void visit(const EncoderGetValuesFrame &f) = 0;
    };

    /**
     * @brief 数据帧数据层抽象基类
     */
    struct Frame
    {
        const FrameType type;
        explicit Frame(FrameType t): type(t){}

        virtual ~Frame() = default;

        virtual void accept(FrameVisitor &v) const = 0;
    };

    /**
     * @brief Ping指令的数据帧类
     */
    struct PingFrame : public Frame
    {
        PingFrame() : Frame(FT_Ping) {}

        void accept(FrameVisitor &v) const override
        {
            v.visit(*this);
        }
    };

    /**
     * @brief 电机速度指令类
     */
    struct MotorSpeedFrame : public Frame
    {
        uint8_t motor = 0;
        int16_t pulse = 0;

        MotorSpeedFrame() : Frame(FT_MotorMove) {}

        void accept(FrameVisitor &v) const override
        {
            v.visit(*this);
        }
    };

    /**
     * @brief 电机刹车指令类
     */
    struct MotorStopFrame : public Frame
    {
        uint8_t motor = 0;
        uint8_t brake = 0;

        MotorStopFrame() : Frame(FT_MotorStop) {}

        void accept(FrameVisitor &v) const override
        {
            v.visit(*this);
        }
    };

    /**
     * @brief 查询编码器类
     */
    struct EncoderGetValuesFrame : public Frame
    {
        EncoderGetValuesFrame() : Frame(FT_EncoderGetValues) {}

        void accept(FrameVisitor &v) const override
        {
            v.visit(*this);
        }
    };
}

#endif