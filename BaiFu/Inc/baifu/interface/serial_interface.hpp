#ifndef BAIFU_SERIAL_INTERFACE_HPP
#define BAIFU_SERIAL_INTERFACE_HPP

#include "baifu/interface.hpp"
#include "stm32f4xx_hal.h"
#include "definitions.hpp"

#include <cstdint>
#include <functional>

namespace baifu
{
    namespace serial
    {
        class UartAsyncSerialPort : public baifu::AsyncSerialPort
        {
        public:
            // 相当于告诉编译器：不要自作主张地调用这个构造函数，除非我明确要求构造这个对象。
            explicit UartAsyncSerialPort(UART_HandleTypeDef *huart);

            // 禁止copy构造和copy赋值
            UartAsyncSerialPort(const UartAsyncSerialPort &) = delete;
            UartAsyncSerialPort &operator=(const UartAsyncSerialPort &) = delete;

            /**
             * @brief 发送数据
             * @param data 指向要发送的数据的指针
             * @param size 要发送的数据的大小
             * @return 返回HAL库的状态码，表示发送操作是否成功
             */
            int transmit(const uint8_t *data, uint16_t size) override;

            /**
             * @brief 接收数据
             * @return 返回HAL库的状态码，表示接收操作是否成功
             */
            HAL_StatusTypeDef receiveToIdle();

            /**
             * @brief 获取接收到的数据
             * @return 返回指向接收到的数据的指针
             */
            uint8_t *getData();

            /**
             * @brief 设置发送完成回调函数 - 外部设置
             */
            std::function<void()> txCompleteCallback;
            /**
             * @brief 设置接收事件回调函数 - 外部设置
             */
            std::function<void(uint16_t)> rxEventCallback;

        private:
            /**
             * @brief UART句柄
             */
            UART_HandleTypeDef *huart_;

            /**
             * @brief 接收缓冲区大小
             */
            static constexpr uint16_t bufferSize_ = baifu::BUFF_SIZE;

            /**
             * @brief 接收缓冲区
             */
            uint8_t receiveBuffer_[bufferSize_];
        };
    }
}

#endif