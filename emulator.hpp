#pragma once

#include <string>
#include "cpu.hpp"
#include "bus.hpp"

namespace benjizm6502 {
    struct emulator {
    public:
        void init();
        void load(std::string rompath);
        void step();
        void unload();

        cpu* cpu;
        bus* bus;
        ram* ram;
    };
}