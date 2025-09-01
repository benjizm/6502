#include "bus.hpp"

namespace benjizm6502 {
    void bus::read() {
        data = ram->rammap[address];
    }

    void bus::write() {
        ram->rammap[address] = data;
    }
}