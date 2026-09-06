#pragma once

namespace neuro {

    class Serial {

        public:

            virtual void Begin() = 0;

            virtual void Write(const uint8_t byte) = 0;

            virtual uint8_t Available() = 0;

            virtual uint8_t Read(uint8_t index) = 0;

            virtual void Close() = 0;
    };
}
