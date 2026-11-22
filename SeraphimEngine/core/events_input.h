
#pragma once

#include "events.h"

namespace SeraphimEngine::Events::Input
{

    class Up : public Event
    {
        public:

            Up()
            {}

            static EventType GetStaticType() { return EventType::InputUp; }
            virtual EventType GetEventType() const override { return GetStaticType(); }
            virtual const char* GetName() const override { return "InputUp"; }

    };

    class Down : public Event
    {
        public:

            Down()
            {}

            static EventType GetStaticType() { return EventType::InputDown; }
            virtual EventType GetEventType() const override { return GetStaticType(); }
            virtual const char* GetName() const override { return "InputDown"; }

    };

    class Left : public Event
    {
        public:

            Left()
            {}

            static EventType GetStaticType() { return EventType::InputLeft; }
            virtual EventType GetEventType() const override { return GetStaticType(); }
            virtual const char* GetName() const override { return "InputLeft"; }

    };

    class Right : public Event
    {
        public:

            Right()
            {}

            static EventType GetStaticType() { return EventType::InputRight; }
            virtual EventType GetEventType() const override { return GetStaticType(); }
            virtual const char* GetName() const override { return "InputRight"; }

    };

}