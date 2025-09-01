#pragma once

#include <cstdint>

namespace benjizm6502 {
    struct ram {
    public:
        std::uint8_t rammap[0x8000];
    };
}