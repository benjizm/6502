#pragma once

#include "wx/wx.h"

namespace benjizm6502
{
    struct emulator6502 : public wxApp
    {
    public:
        bool OnInit() override;
    };
}

DECLARE_APP(benjizm6502::emulator6502);