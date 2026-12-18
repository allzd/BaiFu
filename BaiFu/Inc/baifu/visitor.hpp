#ifndef BAIFU_VISITOR_HPP
#define BAIFU_VISITOR_HPP

#include "baifu/frames.hpp"
#include "baifu/controller/motor_controller.hpp"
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
        explicit AppVisitor(controller::MotorController &motor) : motor_(motor){}

        void visit(const PingFrame &) override
        {
            Message m{};

            const uint8_t payload[] = {'O', 'K', '!'};

            m.size = build_frame(PONG, payload, sizeof(payload), m.data, sizeof(m.data));

            osMessageQueuePut(queryQueue, &m, 0, osWaitForever);
        }

        void visit(const MotorSpeedFrame &f) override
        {
            motor_.setSpeed(f.motor, f.pulse);
        }

        void visit(const MotorStopFrame &f) override
        {
            motor_.stop(f.motor, f.brake);
        }

    private:
        controller::MotorController &motor_;
    };
}

#endif