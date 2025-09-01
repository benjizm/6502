#include "wx/wx.h"
#include "wx/wxprec.h"
#include "emulator6502.hpp"
#include "emulatorFrame.hpp"

IMPLEMENT_APP(benjizm6502::emulator6502)

namespace benjizm6502 {
    bool emulator6502::OnInit() {
        
        emulatorFrame* frame = new emulatorFrame(this->m_topWindow, wxID_ANY, "6502 Emulator", wxDefaultPosition, wxSize(1024, 768));
        frame->Show();
        SetTopWindow(this->m_topWindow);
        return true;
    }
}