#ifndef BAIFU_DEFINITIONS_HPP
#define BAIFU_DEFINITIONS_HPP

#include <cstdint>

namespace baifu
{
    // 数据的帧头SOF和帧尾EOF_
    inline constexpr uint8_t SOF = 0xAA;
    inline constexpr uint8_t EOF_ = 0x55;

    // 数据长度和帧长度
    inline constexpr uint8_t MAX_PAYLOAD = 32;
    inline constexpr uint16_t BUFF_SIZE = MAX_PAYLOAD + 6;

    // 指令类型定义
    inline constexpr uint8_t PONG = 0x01;

    // 返回上位机指令定义 - 发送电机转速
    inline constexpr uint8_t RPMS = 0x02;
}

#endif