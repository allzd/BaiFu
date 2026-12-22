#ifndef BAIFU_INTERFACE_HPP
#define BAIFU_INTERFACE_HPP

#include <cstdint>
#include <sys/types.h>

namespace baifu
{
    /** @brief 输出引脚基类
     *  @details 该类定义了输出引脚的基本操作接口，具体的实现由派生类完成
     */
    class OutputPin
    {
    public:
        virtual void setHigh() = 0;
        virtual void setLow() = 0;
        virtual void toggle() = 0;

        virtual ~OutputPin() = default;
    };


    /** @brief 异步串口基类
     *  @details 该类定义了异步串口的基本操作接口，具体的实现由派生类完成
     */
    class AsyncSerialPort
    {
    public:
        virtual int transmit(const uint8_t *data, uint16_t size) = 0;
        virtual ~AsyncSerialPort() = default;
    };

    /**
     * @brief 定时器基类
     */
    class Timer
    {
    public:
        virtual ~Timer() = default;
    };

    /**
     * @brief PWM输出基类
     */
    class PWMTimer : public Timer
    {
    public:
        virtual void setPulses(int16_t pulse1, int16_t pulse2, int16_t pulse3, int16_t pulse4) = 0;
    };

    /**
     * @brief 编码器接口基类
     */
    class CountTimer : public Timer
    {
    public:
        virtual int32_t count() = 0;
    };
}

#endif