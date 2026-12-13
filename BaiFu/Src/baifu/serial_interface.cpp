#include "baifu/interface/serial_interface.hpp"
#include "baifu/registry/handle_registry.hpp"

#include "FreeRTOS.h"
#include "task.h"

namespace baifu
{
    namespace serial
    {
        using baifu::registry::HandleRegistry;

        using UartRegistry = HandleRegistry<UartAsyncSerialPort, UART_HandleTypeDef>;

        UartAsyncSerialPort::UartAsyncSerialPort(UART_HandleTypeDef *huart)
            : huart_(huart)
        {
            // 建立硬件句柄与当前对象的关联
            auto result = UartRegistry::registry().emplace(huart_, this);

            configASSERT(result.second); // 确保插入成功

            HAL_StatusTypeDef status = UartRegistry::registerCallbacks(huart_);

            configASSERT(status == HAL_OK); // 确保注册回调成功
        }

        int UartAsyncSerialPort::transmit(const uint8_t *data, uint16_t size)
        {
            // 返回 HAL_OK 不代表发送完成，只代表成功启动发送。
            // 发送完成的信号由回调函数通知
            // HAL_UART_Transmit_IT是HAL的串口中断发送函数
            return HAL_UART_Transmit_IT(huart_, data, size);
        }

        HAL_StatusTypeDef UartAsyncSerialPort::receiveToIdle()
        {
            // HAL_UARTEx_ReceiveToIdle_IT是HAL的串口空闲等待接收函数
            // 即在接收到数据后，等待一段时间，如果没有新的数据到来，则认为接收完成
            // 或者当缓冲区接收满了之后，也任务接收完成
            // 接收完成后进入回调函数，对应回调的时候会说明数据和对应的长度
            return HAL_UARTEx_ReceiveToIdle_IT(huart_, receiveBuffer_, bufferSize_);
        }

        uint8_t *UartAsyncSerialPort::getData()
        {
            return receiveBuffer_;
        }
    }
}