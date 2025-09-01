#include "cpu.hpp"

namespace benjizm6502 {
    cpu::cpu() {
        inst[0x69] = { "ADC", &cpu::ADC, &cpu::IMM, 2 };
        inst[0x65] = { "ADC", &cpu::ADC, &cpu::ZPG, 3 };
        inst[0x75] = { "ADC", &cpu::ADC, &cpu::ZPX, 4 };
        inst[0x6d] = { "ADC", &cpu::ADC, &cpu::ABS, 4 };
        inst[0x7d] = { "ADC", &cpu::ADC, &cpu::ABX, 4 };
        inst[0x79] = { "ADC", &cpu::ADC, &cpu::ABY, 4 };
        inst[0x61] = { "ADC", &cpu::ADC, &cpu::IZX, 6 };
        inst[0x71] = { "ADC", &cpu::ADC, &cpu::IZY, 5 };

        inst[0x29] = { "AND", &cpu::AND, &cpu::IMM, 2 };
        inst[0x25] = { "AND", &cpu::AND, &cpu::ZPG, 3 };
        inst[0x35] = { "AND", &cpu::AND, &cpu::ZPX, 4 };
        inst[0x2d] = { "AND", &cpu::AND, &cpu::ABS, 4 };
        inst[0x3d] = { "AND", &cpu::AND, &cpu::ABX, 4 };
        inst[0x39] = { "AND", &cpu::AND, &cpu::ABY, 4 };
        inst[0x21] = { "AND", &cpu::AND, &cpu::IZX, 6 };
        inst[0x31] = { "AND", &cpu::AND, &cpu::IZY, 5 };

        inst[0x0a] = { "ASL", &cpu::ASL, &cpu::ACC, 2 };
        inst[0x06] = { "ASL", &cpu::ASL, &cpu::ZPG, 5 };
        inst[0x16] = { "ASL", &cpu::ASL, &cpu::ZPX, 6 };
        inst[0x0e] = { "ASL", &cpu::ASL, &cpu::ABS, 6 };
        inst[0x1e] = { "ASL", &cpu::ASL, &cpu::ABX, 7 };

        inst[0x90] = { "BCC", &cpu::BCC, &cpu::REL, 2 };

        inst[0xb0] = { "BCS", &cpu::BCS, &cpu::REL, 2 };

        inst[0xf0] = { "BEQ", &cpu::BEQ, &cpu::REL, 2 };

        inst[0x24] = { "BIT", &cpu::BIT, &cpu::ZPG, 3 };
        inst[0x2c] = { "BIT", &cpu::BIT, &cpu::ABS, 4 };

        inst[0x30] = { "BMI", &cpu::BMI, &cpu::REL, 2 };

        inst[0xd0] = { "BNE", &cpu::BNE, &cpu::REL, 2 };

        inst[0x10] = { "BPL", &cpu::BPL, &cpu::REL, 2 };

        inst[0x00] = { "BRK", &cpu::BRK, &cpu::IMP, 7 };

        inst[0x50] = { "BVC", &cpu::BVC, &cpu::REL, 2 };

        inst[0x70] = { "BVS", &cpu::BVS, &cpu::REL, 2 };

        inst[0x18] = { "CLC", &cpu::CLC, &cpu::IMP, 2 };

        inst[0xd8] = { "CLD", &cpu::CLD, &cpu::IMP, 2 };

        inst[0x58] = { "CLI", &cpu::CLI, &cpu::IMP, 2 };

        inst[0xb8] = { "CLV", &cpu::CLV, &cpu::IMP, 2 };

        inst[0xc9] = { "CMP", &cpu::CMP, &cpu::IMM, 2 };
        inst[0xc5] = { "CMP", &cpu::CMP, &cpu::ZPG, 3 };
        inst[0xd5] = { "CMP", &cpu::CMP, &cpu::ZPX, 4 };
        inst[0xcd] = { "CMP", &cpu::CMP, &cpu::ABS, 4 };
        inst[0xdd] = { "CMP", &cpu::CMP, &cpu::ABX, 4 };
        inst[0xd9] = { "CMP", &cpu::CMP, &cpu::ABY, 4 };
        inst[0xc1] = { "CMP", &cpu::CMP, &cpu::IZX, 6 };
        inst[0xd1] = { "CMP", &cpu::CMP, &cpu::IZY, 5 };

        inst[0xe0] = { "CPX", &cpu::CPX, &cpu::IMM, 2 };
        inst[0xe4] = { "CPX", &cpu::CPX, &cpu::ZPG, 3 };
        inst[0xec] = { "CPX", &cpu::CPX, &cpu::ABS, 4 };

        inst[0xc0] = { "CPY", &cpu::CPY, &cpu::IMM, 2 };
        inst[0xc4] = { "CPY", &cpu::CPY, &cpu::ZPG, 3 };
        inst[0xcc] = { "CPY", &cpu::CPY, &cpu::ABS, 4 };

        inst[0xc6] = { "DEC", &cpu::DEC, &cpu::ZPG, 5 };
        inst[0xd6] = { "DEC", &cpu::DEC, &cpu::ZPX, 6 };
        inst[0xce] = { "DEC", &cpu::DEC, &cpu::ABS, 6 };
        inst[0xde] = { "DEC", &cpu::DEC, &cpu::ABX, 7 };

        inst[0xca] = { "DEX", &cpu::DEX, &cpu::IMP, 2 };

        inst[0x88] = { "DEY", &cpu::DEY, &cpu::IMP, 2 };

        inst[0x49] = { "EOR", &cpu::EOR, &cpu::IMM, 2 };
        inst[0x45] = { "EOR", &cpu::EOR, &cpu::ZPG, 3 };
        inst[0x55] = { "EOR", &cpu::EOR, &cpu::ZPX, 4 };
        inst[0x4d] = { "EOR", &cpu::EOR, &cpu::ABS, 4 };
        inst[0x5d] = { "EOR", &cpu::EOR, &cpu::ABX, 4 };
        inst[0x59] = { "EOR", &cpu::EOR, &cpu::ABY, 4 };
        inst[0x41] = { "EOR", &cpu::EOR, &cpu::IZX, 6 };
        inst[0x51] = { "EOR", &cpu::EOR, &cpu::IZY, 5 };

        inst[0xe6] = { "INC", &cpu::INC, &cpu::ZPG, 5 };
        inst[0xf6] = { "INC", &cpu::INC, &cpu::ZPX, 6 };
        inst[0xee] = { "INC", &cpu::INC, &cpu::ABS, 6 };
        inst[0xfe] = { "INC", &cpu::INC, &cpu::ABX, 7 };

        inst[0xe8] = { "INX", &cpu::INX, &cpu::IMP, 2 };

        inst[0xc8] = { "INY", &cpu::INY, &cpu::IMP, 2 };

        inst[0x4c] = { "JMP", &cpu::JMP, &cpu::ABS, 3 };
        inst[0x6c] = { "JMP", &cpu::JMP, &cpu::IND, 5 };

        inst[0x20] = { "JSR", &cpu::JSR, &cpu::ABS, 6 };

        inst[0xa9] = { "LDA", &cpu::LDA, &cpu::IMM, 2 };
        inst[0xa5] = { "LDA", &cpu::LDA, &cpu::ZPG, 3 };
        inst[0xb5] = { "LDA", &cpu::LDA, &cpu::ZPX, 4 };
        inst[0xad] = { "LDA", &cpu::LDA, &cpu::ABS, 4 };
        inst[0xbd] = { "LDA", &cpu::LDA, &cpu::ABX, 4 };
        inst[0xb9] = { "LDA", &cpu::LDA, &cpu::ABY, 4 };
        inst[0xa1] = { "LDA", &cpu::LDA, &cpu::IZX, 6 };
        inst[0xb1] = { "LDA", &cpu::LDA, &cpu::IZY, 5 };

        inst[0xa2] = { "LDX", &cpu::LDX, &cpu::IMM, 2 };
        inst[0xa6] = { "LDX", &cpu::LDX, &cpu::ZPG, 3 };
        inst[0xb6] = { "LDX", &cpu::LDX, &cpu::ZPY, 4 };
        inst[0xae] = { "LDX", &cpu::LDX, &cpu::ABS, 4 };
        inst[0xbe] = { "LDX", &cpu::LDX, &cpu::ABY, 4 };

        inst[0xa0] = { "LDY", &cpu::LDY, &cpu::IMM, 2 };
        inst[0xa4] = { "LDY", &cpu::LDY, &cpu::ZPG, 3 };
        inst[0xb4] = { "LDY", &cpu::LDY, &cpu::ZPX, 4 };
        inst[0xac] = { "LDY", &cpu::LDY, &cpu::ABS, 4 };
        inst[0xbc] = { "LDY", &cpu::LDY, &cpu::ABX, 4 };

        inst[0x4a] = { "LSR", &cpu::LSR, &cpu::ACC, 2 };
        inst[0x46] = { "LSR", &cpu::LSR, &cpu::ZPG, 5 };
        inst[0x56] = { "LSR", &cpu::LSR, &cpu::ZPX, 6 };
        inst[0x4e] = { "LSR", &cpu::LSR, &cpu::ABS, 6 };
        inst[0x5e] = { "LSR", &cpu::LSR, &cpu::ABX, 7 };

        inst[0xea] = { "NOP", &cpu::NOP, &cpu::IMP, 2 };

        inst[0x09] = { "ORA", &cpu::ORA, &cpu::IMM, 2 };
        inst[0x05] = { "ORA", &cpu::ORA, &cpu::ZPG, 3 };
        inst[0x15] = { "ORA", &cpu::ORA, &cpu::ZPX, 4 };
        inst[0x0d] = { "ORA", &cpu::ORA, &cpu::ABS, 4 };
        inst[0x1d] = { "ORA", &cpu::ORA, &cpu::ABX, 4 };
        inst[0x19] = { "ORA", &cpu::ORA, &cpu::ABY, 4 };
        inst[0x01] = { "ORA", &cpu::ORA, &cpu::IZX, 6 };
        inst[0x11] = { "ORA", &cpu::ORA, &cpu::IZY, 5 };

        inst[0x48] = { "PHA", &cpu::PHA, &cpu::IMP, 3 };

        inst[0x08] = { "PHP", &cpu::PHP, &cpu::IMP, 3 };

        inst[0x68] = { "PLA", &cpu::PLA, &cpu::IMP, 4 };

        inst[0x28] = { "PLP", &cpu::PLP, &cpu::IMP, 4 };

        inst[0x2a] = { "ROL", &cpu::ROL, &cpu::ACC, 2 };
        inst[0x26] = { "ROL", &cpu::ROL, &cpu::ZPG, 5 };
        inst[0x36] = { "ROL", &cpu::ROL, &cpu::ZPX, 6 };
        inst[0x2e] = { "ROL", &cpu::ROL, &cpu::ABS, 6 };
        inst[0x3e] = { "ROL", &cpu::ROL, &cpu::ABX, 7 };

        inst[0x6a] = { "ROR", &cpu::ROR, &cpu::ACC, 2 };
        inst[0x66] = { "ROR", &cpu::ROR, &cpu::ZPG, 5 };
        inst[0x76] = { "ROR", &cpu::ROR, &cpu::ZPX, 6 };
        inst[0x6e] = { "ROR", &cpu::ROR, &cpu::ABS, 6 };
        inst[0x7e] = { "ROR", &cpu::ROR, &cpu::ABX, 7 };

        inst[0x40] = { "RTI", &cpu::RTI, &cpu::IMP, 6 };

        inst[0x60] = { "RTS", &cpu::RTS, &cpu::IMP, 6 };

        inst[0xe9] = { "SBC", &cpu::SBC, &cpu::IMM, 2 };
        inst[0xe5] = { "SBC", &cpu::SBC, &cpu::ZPG, 3 };
        inst[0xf5] = { "SBC", &cpu::SBC, &cpu::ZPX, 4 };
        inst[0xed] = { "SBC", &cpu::SBC, &cpu::ABS, 4 };
        inst[0xfd] = { "SBC", &cpu::SBC, &cpu::ABX, 4 };
        inst[0xf9] = { "SBC", &cpu::SBC, &cpu::ABY, 4 };
        inst[0xe1] = { "SBC", &cpu::SBC, &cpu::IZX, 6 };
        inst[0xf1] = { "SBC", &cpu::SBC, &cpu::IZY, 5 };

        inst[0x38] = { "SEC", &cpu::SEC, &cpu::IMP, 2 };

        inst[0xf8] = { "SED", &cpu::SED, &cpu::IMP, 2 };

        inst[0x78] = { "SEI", &cpu::SEI, &cpu::IMP, 2 };

        inst[0x85] = { "STA", &cpu::STA, &cpu::ZPG, 3 };
        inst[0x95] = { "STA", &cpu::STA, &cpu::ZPX, 4 };
        inst[0x8d] = { "STA", &cpu::STA, &cpu::ABS, 4 };
        inst[0x9d] = { "STA", &cpu::STA, &cpu::ABX, 5 };
        inst[0x99] = { "STA", &cpu::STA, &cpu::ABY, 5 };
        inst[0x81] = { "STA", &cpu::STA, &cpu::IZX, 6 };
        inst[0x91] = { "STA", &cpu::STA, &cpu::IZY, 6 };

        inst[0x86] = { "STX", &cpu::STX, &cpu::ZPG, 3 };
        inst[0x96] = { "STX", &cpu::STX, &cpu::ZPY, 4 };
        inst[0x8e] = { "STX", &cpu::STX, &cpu::ABS, 4 };

        inst[0x84] = { "STY", &cpu::STY, &cpu::ZPG, 3 };
        inst[0x94] = { "STY", &cpu::STY, &cpu::ZPX, 4 };
        inst[0x8c] = { "STY", &cpu::STY, &cpu::ABS, 4 };

        inst[0xaa] = { "TAX", &cpu::TAX, &cpu::IMP, 2 };

        inst[0xa8] = { "TAY", &cpu::TAY, &cpu::IMP, 2 };

        inst[0xba] = { "TSX", &cpu::TSX, &cpu::IMP, 2 };

        inst[0x8a] = { "TXA", &cpu::TXA, &cpu::IMP, 2 };

        inst[0x9a] = { "TXS", &cpu::TXS, &cpu::IMP, 2 };

        inst[0x98] = { "TYA", &cpu::TYA, &cpu::IMP, 2 };

        for (int i = 0; i < 256; i++) {
            if (inst[i].cycles == 0) {
                inst[i] = { "ILLEGAL", &cpu::ILLEGAL, &cpu::IMP, 0 };
            }
        }
    }

    cpu::~cpu() {

    }

    std::uint8_t cpu::read(std::uint16_t address) {
        bus->address = address;
        bus->read();
        return bus->data;
    }

    void cpu::write(std::uint16_t address, std::uint8_t value)
    {
        bus->data = value;
        bus->address = address;
        bus->write();
    }

    void cpu::next() {
        if (cycles == 0)
        {
            std::uint8_t opcode = read(pc);
            pc++;
            current = inst[opcode];

            cycles += (this->*current.addressmode)();
            cycles += (this->*current.op)();
        }
        else
        {
            cycles--;
        }
    }

    void cpu::reset() {
        a = 0;
        x = 0;
        y = 0;

        pf = 0;
        sp = 0;

        std::uint16_t lsb = (std::uint16_t)read(0xfffc);
        std::uint16_t msb = (std::uint16_t)read(0xfffd);

        pc = (msb << 8) | lsb;
    }

    void cpu::fetch() {
        if (current.addressmode == &cpu::ACC)
            fetched = a;
        else
            fetched = read(address);
    }

    std::uint8_t cpu::getFlag(std::uint8_t flag) {
        std::uint8_t set = flag & pf;
        if (set > 0)
            return 1;
        else
            return 0;
    }

    void cpu::setFlag(std::uint8_t flag, bool value) {
        if (value)
            pf |= flag;
        else
            pf &= ~flag;
    }

    // addressing modes
    std::uint8_t cpu::IMP() {
        return 0;
    }

    std::uint8_t cpu::IMM() {
        address = pc;
        pc++;
        return 0;
    }

    std::uint8_t cpu::ACC() {
        return 0; // just read accumulator if addressing mode is ACC
    }

    std::uint8_t cpu::ZPG() {
        address = 0x0000 & pc;
        pc++;
        return 0;
    }

    std::uint8_t cpu::ZPX() {
        std::uint8_t lsb = pc + x;
        pc++;
        pc++;
        address = 0x00ff & lsb;
        return 0;
    }

    std::uint8_t cpu::ZPY() {
        std::uint8_t lsb = pc + y;
        pc++;
        address = 0x00ff & lsb;
        return 0;
    }

    std::uint8_t cpu::IZX() {
        std::uint16_t r = read(pc);
        pc++;

        std::uint16_t lsbaddr = (r + (std::uint16_t)x) & 0x00ff;
        std::uint16_t msbaddr = (r + (std::uint16_t)x + 1) & 0x00ff;

        std::uint16_t lsb = read(lsbaddr);
        std::uint16_t msb = read(msbaddr);

        address = (msb << 8) | lsb;
        return 0;
    }

    std::uint8_t cpu::IZY() {
        std::uint16_t r = read(pc);
        pc++;

        std::uint16_t lsbaddr = (r) & 0x00ff;
        std::uint16_t msbaddr = (r + 1) & 0x00ff;

        std::uint16_t lsb = read(lsbaddr);
        std::uint16_t msb = read(msbaddr);

        address = (msb << 8) | lsb;
        address += y;

        // check for crossing page boundary
        if ((address & 0xff00) != (msb << 8))
            return 1;
        else
            return 0;
    }

    std::uint8_t cpu::ABS() {
        std::uint16_t lsb = read(pc);
        pc++;
        std::uint16_t msb = read(pc);
        pc++;

        address = (msb << 8) | lsb;
        return 0;
    }

    std::uint8_t cpu::ABX() {
        std::uint16_t lsb = read(pc);
        pc++;
        std::uint16_t msb = read(pc);
        pc++;

        address = (msb << 8) | lsb;
        address += x;

        // check for crossing page boundary
        if ((address & 0xff00) != (msb << 8))
            return 1;
        else
            return 0;
    }

    std::uint8_t cpu::ABY() {
        std::uint16_t lsb = read(pc);
        pc++;
        std::uint16_t msb = read(pc);
        pc++;

        address = (msb << 8) | lsb;
        address += y;

        // check for crossing page boundary
        if ((address & 0xff00) != (msb << 8))
            return 1;
        else
            return 0;
    }

    std::uint8_t cpu::IND() {
        std::uint16_t lsb = read(pc);
        pc++;
        std::uint16_t msb = read(pc);
        pc++;

        std::uint16_t truelsbptr = (msb << 8) | lsb;
        uint16_t truemsbptr = ((msb << 8) | lsb) + 1;

        std::uint16_t truelsb = read(truelsbptr);
        std::uint16_t truemsb = read(truemsbptr);

        address = (truemsb << 8) | truelsb;
        return 0;
    }

    std::uint8_t cpu::REL() {
        std::int8_t offset = read(pc); // cast to signed to handle negative
        pc++;

        if (offset < 0)
            address = 0xff00 | (std::uint16_t)offset;
        else
            address = (std::uint16_t)offset;
        
        return 0;
    }

    std::uint8_t cpu::ADC() {
        fetch();

        std::int8_t temp = a + fetched + getFlag(C);
        if (a >= 0 && fetched >= 0 && temp < 0)
        {
            setFlag(V, true);
            setFlag(C, true);
        }

        if (a < 0 && fetched < 0 && temp >= 0)
            setFlag(V, true);

        if (temp < 0)
            setFlag(N, true);
        
        if (temp == 0)
            setFlag(Z, true);

        a = (std::uint8_t)temp;
        return 0;
    }

    std::uint8_t cpu::AND() {
        fetch();

        a = a & fetched;
        if (a == 0)
            setFlag(Z, true);

        if ((a & 0b10000000) > 0)
            setFlag(N, true);
        
        return 0;
    }

    std::uint8_t cpu::ASL() {
        fetch();

        if ((fetched & 0b10000000) > 0)
            setFlag(C, true);
        else
            setFlag(C, false);

        a = fetched << 2;
        a &= 0b11111110;

        if ((fetched & 0b10000000) > 0)
            setFlag(N, true);

        if (a == 0)
            setFlag(Z, true);

        return 0;
    }

    std::uint8_t cpu::BCC() {
        std::uint8_t cycles = 0;

        if (getFlag(C) == 0)
        {
            cycles++;
            std::uint16_t temp = pc + address;

            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BCS() {
        std::uint8_t cycles = 0;

        if (getFlag(C) == 1)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BEQ() {
        std::uint8_t cycles = 0;

        if (getFlag(Z) == 1)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BIT() {
        fetch();

        std::uint8_t temp = a & fetched;
        if (temp == 0)
            setFlag(Z, true);

        if ((temp & 0b100000000) > 0)
            setFlag(N, true);

        if ((temp & 0b010000000) > 0)
            setFlag(V, true);

        return 0;
    }

    std::uint8_t cpu::BMI() {
        std::uint8_t cycles = 0;

        if (getFlag(N) == 1)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BNE() {
        std::uint8_t cycles = 0;

        if (getFlag(Z) == 0)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BPL() {
        std::uint8_t cycles = 0;

        if (getFlag(N) == 0)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BRK() {
        pc++; // there is an unused byte in brk
        std::uint8_t msb = (std::uint8_t)(pc >> 8);
        write(0x0100 + sp, msb);
        sp--;
        std::uint8_t lsb = (std::uint8_t)(pc & 0x00ff);
        write(0x0100 + sp, lsb);
        sp--;
        setFlag(B, true);
        write(0x0100 + sp, pf);
        sp--;
        std::uint8_t tlsb = read(0xfffe);
        std::uint16_t tmsb = read(0xffff);
        pc = (tmsb << 8) | tlsb; 

        return 0;
    }

    std::uint8_t cpu::BVC() {
        std::uint8_t cycles = 0;

        if (getFlag(V) == 0)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::BVS() {
        std::uint8_t cycles = 0;

        if (getFlag(V) == 1)
        {
            cycles++;
            std::uint16_t temp = pc + address;
            
            if ((temp & 0xff00) != (pc & 0xff00))
                cycles++;

            pc = temp;
        }

        return cycles;
    }

    std::uint8_t cpu::CLC() {
        setFlag(C, false);
        return 0;
    }

    std::uint8_t cpu::CLD() {
        setFlag(D, false);
        return 0;
    }

    std::uint8_t cpu::CLI() {
        setFlag(I, false);
        return 0;
    }

    std::uint8_t cpu::CLV() {
        setFlag(V, false);
        return 0;
    }

    std::uint8_t cpu::CMP() {
        fetch();

        if (a >= fetched)
            setFlag(C, true);

        if (a == fetched)
            setFlag(Z, true);

        if ((fetched & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::CPX() {
        fetch();

        if (x >= fetched)
            setFlag(C, true);

        if (x == fetched)
            setFlag(Z, true);

        if ((fetched & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::CPY() {
        fetch();

        if (y >= fetched)
            setFlag(C, true);

        if (y == fetched)
            setFlag(Z, true);

        if ((fetched & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::DEC() {
        fetch();

        std::uint8_t temp = fetched - 1;
        if (temp == 0)
            setFlag(Z, true);

        if ((temp & 0b10000000) > 0)
            setFlag(N, true);

        write(address, temp);
        return 0;
    }

    std::uint8_t cpu::DEX() {
        x--;
        if (x == 0)
            setFlag(Z, true);

        if ((x & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::DEY() {
        y--;
        if (y == 0)
            setFlag(Z, true);

        if ((y & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::EOR() {
        fetch();

        std::uint8_t temp = a ^ fetched;
        if (a == 0)
            setFlag(Z, true);

        if ((temp & 0b10000000) > 0)
        setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::INC() {
        fetch();

        std::uint8_t temp = fetched + 1;
        if (temp == 0)
            setFlag(Z, true);

        if ((temp & 0b10000000) > 0)
            setFlag(N, true);

        write(address, temp);
        return 0;
    }

    std::uint8_t cpu::INX() {
        x++;
        if (x == 0)
            setFlag(Z, true);

        if ((x & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::INY() {
        y++;
        if (y == 0)
            setFlag(Z, true);

        if ((y & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::JMP() {
        pc = address;

        return 0;
    }

    std::uint8_t cpu::JSR() {
        pc--;

        write(0x0100 + sp, (pc >> 8) & 0x00FF);
        sp--;
        write(0x0100 + sp, pc & 0x00FF);
        sp--;

        pc = address;

        return 0;
    }

    std::uint8_t cpu::LDA() {
        fetch();

        a = fetched;

        if (a == 0)
            setFlag(Z, true);

        if ((a & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::LDX() {
        fetch();

        x = fetched;

        if (x == 0)
            setFlag(Z, true);

        if ((x & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::LDY() {
        fetch();

        y = fetched;

        if (y == 0)
            setFlag(Z, true);

        if ((y & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::LSR() {
        fetch();

        std::uint8_t temp = fetched;
        temp = temp >> 2;

        std::uint8_t carry = temp & 0b00000001;
        if (carry == 1)
            setFlag(C, true);
        else
            setFlag(C, false);

        // N flag never set

        if (current.addressmode == &cpu::ACC)
            a = temp;
        else
            write(address, temp);

        return 0;
    }

    std::uint8_t cpu::NOP() {
        return 0;
    }

    std::uint8_t cpu::ORA() {
        fetch();

        a = a | fetched;

        if (a == 0)
            setFlag(Z, true);

        if ((a & 0b1000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::PHA() {
        write(0x0100 + sp, a);
        sp--;
        return 0;
    }

    std::uint8_t cpu::PHP() {
        write(0x0100 + sp, pf);
        sp--;
        return 0;
    }

    std::uint8_t cpu::PLA() {
        sp++;
        a = read(0x0100 + sp);
        return 0;
    }

    std::uint8_t cpu::PLP() {
        sp++;
        pf = read(0x0100 + sp);
        return 0;
    }

    std::uint8_t cpu::ROL() {
        fetch();

        std::uint8_t oldC = getFlag(C);

        if ((fetched & 0b10000000) > 0)
            setFlag(C, true);
        else
            setFlag(C, false);

        
        std::uint8_t temp = fetched << 1;
        temp += oldC;

        if ((temp & 0b10000000) > 0)
            setFlag(N, true);

        if (current.addressmode == &cpu::ACC)
            a = temp;
        else
            write(address, temp);

        return 0;
    }

    std::uint8_t cpu::ROR() {
        fetch();

        std::uint8_t oldC = getFlag(C);

        if ((fetched & 0b00000001) > 0)
            setFlag(C, true);
        else
            setFlag(C, false);

        
        std::uint8_t temp = fetched >> 1;
        temp += (oldC << 7);

        if ((temp & 0b10000000) > 0)
            setFlag(N, true);

        if (current.addressmode == &cpu::ACC)
            a = temp;
        else
            write(address, temp);

        return 0;
    }

    std::uint8_t cpu::RTI() {
        sp++;
        pf = read(0x0100 + sp);

        sp++;
        std::uint8_t msb = read(sp);
        sp++;
        std::uint8_t lsb = read(sp);

        pc = (((std::uint16_t)msb) << 8) | (std::uint16_t)lsb;

        return 0;
    }

    std::uint8_t cpu::RTS() {
        sp++;
        std::uint8_t msb = read(sp);
        sp++;
        std::uint8_t lsb = read(sp);

        pc = (((std::uint16_t)msb) << 8) | (std::uint16_t)lsb;

        return 0;
    }

    std::uint8_t cpu::SBC() {
        fetch();

        std::int8_t temp = a - fetched - (1 - getFlag(C));
        if (a < 0 && fetched < 0 && temp >= 0)
        {
            setFlag(V, true);
            setFlag(C, false);
        }

        if (a >= 0 && fetched >= 0 && temp < 0)
            setFlag(V, true);

        if (temp < 0)
            setFlag(N, true);
        
        if (temp == 0)
            setFlag(Z, true);

        a = (std::uint8_t)temp;
        return 0;
    }

    std::uint8_t cpu::SEC() {
        setFlag(C, true);
        return 0;
    }

    std::uint8_t cpu::SED() {
        setFlag(D, true);
        return 0;
    }

    std::uint8_t cpu::SEI() {
        setFlag(I, true);
        return 0;
    }

    std::uint8_t cpu::STA() {
        write(address, a);
        return 0;
    }

    std::uint8_t cpu::STX() {
        write(address, x);
        return 0;
    }

    std::uint8_t cpu::STY() {
        write(address, y);
        return 0;
    }

    std::uint8_t cpu::TAX() {
        x = a;
        if (x == 0)
            setFlag(Z, true);

        if ((x & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::TAY() {
        y = a;
        if (y == 0)
            setFlag(Z, true);

        if ((y & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::TSX() {
        x = sp;
        if (x == 0)
            setFlag(Z, true);

        if ((x & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::TXA() {
        a = x;
        if (a == 0)
            setFlag(Z, true);

        if ((a & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::TXS() {
        sp = x;
        return 0;
    }

    std::uint8_t cpu::TYA() {
        a = y;
        if (a == 0)
            setFlag(Z, true);

        if ((a & 0b10000000) > 0)
            setFlag(N, true);

        return 0;
    }

    std::uint8_t cpu::ILLEGAL() {
        return BRK();
    }
}