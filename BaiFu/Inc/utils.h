#ifndef BAIFU_UTILS_H
#define BAIFU_UTILS_H

#include "definitions.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <sys/types.h>

namespace baifu
{
    /**
    * @brief 生成crc校验码
    * @param data 数据指针
    * @param len 数据大小
    * @return 返回crc校验结果
    */
    inline uint16_t crc16_ccitt(const uint8_t *data, std::size_t len)
    {
        uint16_t crc = 0xFFFF;

        for(std::size_t i=0; i<len; ++i)
        {
            crc ^= static_cast<uint16_t>(data[i]) <<8;

            for(int b=0; b<8; ++b)
            {
                if(crc & 0x8000)
                    crc = (crc << 1) ^ 0x1021;
                else
                    crc <<= 1;
            }
        }
        return crc;
    }

    /**
     * @brief 构建一帧数据
     * @param type 通信协议中的type字段
     * @param payload 原始有效载荷数据的起始地址
     * @param len 有效载荷的实际长度
     * @param out 用于存储完整数据帧的输出缓冲区地址
     * @param capacity 输出缓冲区的最大容量
     * @return 帧长度
     */
    inline std::size_t build_frame(uint8_t type,
                                const uint8_t *payload,
                                uint8_t len,
                                uint8_t *out,
                                std::size_t capacity)
    {
        // 安全性检查
        if(out == nullptr
            || len > MAX_PAYLOAD
            || capacity < static_cast<std::size_t>(len+6)
            || (len > 0 && payload == nullptr))
        {
            return 0;
        }

        out[0] = SOF;
        out[1] = type;
        out[2] = len;

        if(len>0)
            std::memcpy(&out[3], payload, len);

        uint16_t crc = crc16_ccitt(&out[1], len+2);

        out[3+len] = crc >> 8;
        out[4+len] = crc & 0xFF;
        out[5+len] = EOF_;

        return len+6;
    }
}

#endif