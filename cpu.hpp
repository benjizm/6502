#pragma once

#include <string>
#include <cstdint>
#include "bus.hpp"

namespace benjizm6502 {

    // flags
    #define C 0b00000001 // carry
    #define Z 0b00000010 // zero
    #define I 0b00000100 // interrupt disable
    #define D 0b00001000 // decimal
    #define B 0b00010000 // b flag
    #define U 0b00100000 // unused
    #define V 0b01000000 // overflow
    #define N 0b10000000 // negative

    struct cpu {
    public:
        cpu();
        ~cpu();

        // bus
        bus* bus;

        // registers
        std::uint8_t a; // accumulator
        std::uint8_t x, y; // index registers
        std::uint8_t pf; // processor flags
        std::uint8_t sp; // stack pointer
        std::uint16_t pc; // program counter

        struct instruction {
        public:
            std::string name;
            std::uint8_t (benjizm6502::cpu::*op)(void);
            std::uint8_t (benjizm6502::cpu::*addressmode)(void);
            std::uint8_t cycles;
        };

        instruction inst[256];
        instruction current;

        std::uint8_t cycles;

        // do next instruction
        void next();
        void reset();
    private:
        std::uint16_t address; // address created from addressing mode
        std::uint8_t fetched;
        
        void fetch();
        std::uint8_t read(std::uint16_t address);
        void write(std::uint16_t address, std::uint8_t value);
        std::uint8_t getFlag(std::uint8_t flag);
        void setFlag(std::uint8_t flag, bool value);

        // opcodes (can return extra cycles if needed)
        std::uint8_t ADC();
        std::uint8_t AND();
        std::uint8_t ASL();
        std::uint8_t BIT();
        std::uint8_t BRK();
        std::uint8_t CMP();
        std::uint8_t CPX();
        std::uint8_t CPY();
        std::uint8_t DEC();
        std::uint8_t EOR();
        std::uint8_t INC();
        std::uint8_t IMP();
        std::uint8_t JSR();
        std::uint8_t LDA();
        std::uint8_t LDX();
        std::uint8_t LDY();
        std::uint8_t LSR();
        std::uint8_t NOP();
        std::uint8_t ORA();
        std::uint8_t ROL();
        std::uint8_t ROR();
        std::uint8_t RTI();
        std::uint8_t RTS();
        std::uint8_t SBC();
        std::uint8_t STA();
        std::uint8_t STX();
        std::uint8_t STY();
        std::uint8_t TAX();
        std::uint8_t TXA();
        std::uint8_t DEX();
        std::uint8_t INX();
        std::uint8_t TAY();
        std::uint8_t TYA();
        std::uint8_t DEY();
        std::uint8_t INY();
        std::uint8_t CLC();
        std::uint8_t SEC();
        std::uint8_t CLI();
        std::uint8_t SEI();
        std::uint8_t CLV();
        std::uint8_t CLD();
        std::uint8_t SED();
        std::uint8_t BCC();
        std::uint8_t BCS();
        std::uint8_t BEQ();
        std::uint8_t BMI();
        std::uint8_t BNE();
        std::uint8_t BPL();
        std::uint8_t BVC();
        std::uint8_t BVS();
        std::uint8_t JMP();
        std::uint8_t PHA();
        std::uint8_t PHP();
        std::uint8_t PLA();
        std::uint8_t PLP();
        std::uint8_t TSX();
        std::uint8_t TXS();

        // unused opcode
        std::uint8_t ILLEGAL();

        // addressing modes (can return extra cycles if needed)
        std::uint8_t IMM(); // immediate
        std::uint8_t ACC(); // accumulator
        std::uint8_t ZPG(); // zero page
        std::uint8_t ZPX(); // zero page x offset
        std::uint8_t ZPY(); // zero page y offset
        std::uint8_t IZX(); // indexed indirect
        std::uint8_t IZY(); // indirect indexed
        std::uint8_t ABS(); // absolute
        std::uint8_t ABX(); // absolute x offset
        std::uint8_t ABY(); // absolute y offset
        std::uint8_t IND(); // indirect
        std::uint8_t REL(); // relative
    };
}