#include "cmsis_os2.h"
#include "main.h"
#include "queues.hpp"


// 待处理消息队列
osMessageQueueId_t processQueue;
// 查询类消息队列
osMessageQueueId_t queryQueue;

extern "C" void AppQueuesInit(void)
{
    processQueue = osMessageQueueNew(8, sizeof(Message), nullptr);

    queryQueue = osMessageQueueNew(8, sizeof(Message), nullptr);

    if(processQueue == nullptr || queryQueue == nullptr)
    {
        Error_Handler();
    }
}