#ifndef BAIFU_VISITOR_HPP
#define BAIFU_VISITOR_HPP

#include "baifu/frames.hpp"
#include "baifu/controller/motor_controller.hpp"
#include "baifu/controller/encoder_controller.hpp"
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
        explicit AppVisitor(controller::MotorController &motor,
                            controller::EncoderController &encoder)
        : motor_(motor), encoder_(encoder)
        {}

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

        void visit(const EncoderGetValuesFrame &f) override
        {
            (void)f;

            auto rmps = encoder_.getRPMs();

            static_assert(sizeof(float) == 4);

            Message m{};

            m.size = build_frame(RPMS, reinterpret_cast<const uint8_t *>(rmps.data()), 2*sizeof(float), m.data, sizeof(m.data));

            osMessageQueuePut(queryQueue, &m, 0, osWaitForever);
        }


    private:
        controller::MotorController &motor_;
        controller::EncoderController &encoder_;
    };
}

#endif