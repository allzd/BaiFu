#ifndef BAIFU_QUEUES_HPP
#define BAIFU_QUEUES_HPP

#include <cstdint>
#include "definitions.hpp"
#include "cmsis_os2.h"

struct Message
{
    uint16_t size;
    uint8_t data[baifu::BUFF_SIZE];
};


extern osMessageQueueId_t processQueue;
extern osMessageQueueId_t queryQueue;

#endif