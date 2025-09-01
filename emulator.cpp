#include <iostream>
#include <fstream>
#include <cstdint>
#include <vector>
#include "emulator.hpp"

namespace benjizm6502 {
    void emulator::init() {
        // create new cpu, ram and bus
        cpu = new benjizm6502::cpu();
        ram = new benjizm6502::ram();
        bus = new benjizm6502::bus();
        bus->ram = ram;
        cpu->bus = bus;
    }

    void emulator::load(std::string rompath) {
        std::ifstream stream(rompath, std::ios::binary);

        std::vector<std::uint8_t> bytes(
         (std::istreambuf_iterator<char>(stream)),
         (std::istreambuf_iterator<char>()));

        stream.close();

        // load rom to ram
        for (std::uint16_t i = 0x0000; i < bytes.size(); i++) {
            bus->address = i;
            bus->data = bytes[i];
            bus->write();
        }

        // reset cpu
        cpu->reset();
    }

    void emulator::step() {
        cpu->next();
    }

    // void emulator::paint() {
    //     std::cout << "\x1B[2J\x1B[H";

    //     std::cout << "   ";
    //     for (std::uint16_t i = 0x00; i < 0x100; i++) {
    //         std::cout << std::hex << i << ' ';
    //     }
    //     std::cout << '\n';

    //     for (std::uint16_t msb = 0x0000; msb < 0x0080; msb++) {
    //         std::cout << std::hex << msb << ' ';
    //         for (std::uint16_t lsb = 0x0000; lsb < 0x100; lsb++) {
    //             std::uint16_t addr = (msb << 8) | lsb;
    //             std::cout << std::hex << ram->rammap[addr] << ' ';
    //         }
    //         std::cout << '\n';
    //     }

    //     std::cout << "A: " << +cpu->a << '\n';
    //     std::cout << "X: " << +cpu->x << '\n';
    //     std::cout << "Y: " << +cpu->y << '\n';
    //     std::cout << "PC: " << cpu->pc << '\n';
    //     std::cout << "SP: " << +cpu->sp << '\n';

    //     std::cout << "FLAGS:\nNVUBDIZC\n";
    //     std::cout << std::bitset<8>(cpu->pf) << '\n';

    //     std::cout << "OPCODE: " << cpu->current.name << '\n';
    //     std::cout << "CYCLES REMAINING: " << +cpu->cycles;
    // }

    void emulator::unload() {
        delete cpu;
        delete ram;
        delete bus;
    }
}