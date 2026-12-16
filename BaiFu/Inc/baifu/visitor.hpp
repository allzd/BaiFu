#ifndef BAIFU_VISITOR_HPP
#define BAIFU_VISITOR_HPP

#include "baifu/frames.hpp"
#include "cmsis_os2.h"
#include "definitions.hpp"
#include "utils.h"
#include "queues.hpp"
#include <cstdint>
#include <sys/types.h>

namespace baifu
{
    struct AppVisitor : public FrameVisitor
    {
        void visit(const PingFrame &) override
        {
            Message m{};

            const uint8_t payload[] = {'O', 'K', '!'};

            m.size = build_frame(PONG, payload, sizeof(payload), m.data, sizeof(m.data));

            osMessageQueuePut(queryQueue, &m, 0, osWaitForever);
        }
    };
}

#endif