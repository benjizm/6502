#pragma once

#include <cstdint>
#include "ram.hpp"

namespace benjizm6502 {
    struct bus {
    public:
        ram* ram;

        std::uint16_t address;
        std::uint8_t data;

        void read();
        void write();
    };
}