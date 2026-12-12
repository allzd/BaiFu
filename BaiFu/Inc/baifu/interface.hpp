#ifndef BAIFU_INTERFACE_HPP
#define BAIFU_INTERFACE_HPP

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
}

#endif