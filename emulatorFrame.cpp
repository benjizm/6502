#include <string>
#include <sstream>
#include <iomanip>
#include "emulatorFrame.hpp"
#include "emulator.hpp"

namespace benjizm6502 {
    emulatorFrame::emulatorFrame(wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style) : wxFrame(parent, id, title, pos, size, style)
    {
        initFrame();

        emulator = new benjizm6502::emulator();
        emulator->init();
        emulator->load("test.rom");

        paintEmulator();
    }

    emulatorFrame::~emulatorFrame()
    {
        delete emulator;
    }

    void emulatorFrame::initFrame() {
        SetSizeHints(wxDefaultSize, wxDefaultSize);

        wxGridSizer* mainGridSizer = new wxGridSizer(0, 3, 0, 0);

        wxBoxSizer* gridBox = new wxBoxSizer(wxVERTICAL);

        memoryText = new wxStaticText(this, wxID_ANY, wxT("Memory"), wxDefaultPosition, wxDefaultSize, 0);
        memoryText->Wrap(-1);
        gridBox->Add(memoryText, 0, wxALL, 5);

        memoryGrid = new wxGrid(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0);

        // Grid
        memoryGrid->CreateGrid(2048, 16);
        memoryGrid->EnableEditing(false);
        memoryGrid->EnableGridLines(true);
        memoryGrid->EnableDragGridSize(false);
        
        for (int i = 0; i < 16; i++) {
            std::stringstream ss;
            ss << std::hex << i; // int decimal_value
            std::string res(ss.str());
            memoryGrid->SetColLabelValue(i, res);
        }

        for (int i = 0; i < 2048; i++) {
            std::stringstream ss;
            ss << std::setfill('0') << std::setw(3) << std::hex << i << '0'; // int decimal_value
            std::string res(ss.str());
            memoryGrid->SetRowLabelValue(i, res);
        }
        //memoryGrid->SetMargins(1, 0);

        // Columns
        memoryGrid->AutoSizeColumns();
        memoryGrid->EnableDragColMove(false);
        memoryGrid->EnableDragColSize(false);
        // memoryGrid->SetColLabelSize(wxGRID_AUTOSIZE);
        // memoryGrid->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

        // Rows
        memoryGrid->EnableDragRowSize(false);
        memoryGrid->SetRowLabelSize(wxGRID_AUTOSIZE);
        // memoryGrid->SetRowLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

        // Label Appearance

        // Cell Defaults
        memoryGrid->SetDefaultCellTextColour(wxColour(255, 255, 255));
        memoryGrid->SetDefaultCellAlignment(wxALIGN_LEFT, wxALIGN_TOP);
        memoryGrid->SetDefaultCellFont(wxFont(13, wxFONTFAMILY_TELETYPE, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier New")));
        gridBox->Add(memoryGrid, 0, wxEXPAND, 5);

        mainGridSizer->Add(gridBox, 1, wxEXPAND, 5);

        wxBoxSizer* regSizer = new wxBoxSizer(wxVERTICAL);

        accText = new wxStaticText(this, wxID_ANY, wxT("ACC"), wxDefaultPosition, wxDefaultSize, 0);
        accText->Wrap(-1);
        regSizer->Add(accText, 0, wxALL, 5);

        xText = new wxStaticText(this, wxID_ANY, wxT("X"), wxDefaultPosition, wxDefaultSize, 0);
        xText->Wrap(-1);
        regSizer->Add(xText, 0, wxALL, 5);

        yText = new wxStaticText(this, wxID_ANY, wxT("Y"), wxDefaultPosition, wxDefaultSize, 0);
        yText->Wrap(-1);
        regSizer->Add(yText, 0, wxALL, 5);

        currentInst = new wxStaticText(this, wxID_ANY, wxT("Current Instruction"), wxDefaultPosition, wxDefaultSize, 0);
        currentInst->Wrap(-1);
        regSizer->Add(currentInst, 0, wxALL, 5);

        mainGridSizer->Add(regSizer, 1, wxEXPAND, 5);

        wxBoxSizer* flagsSizer = new wxBoxSizer(wxVERTICAL);

        flagsLabel = new wxStaticText(this, wxID_ANY, wxT("FLAGS"), wxDefaultPosition, wxDefaultSize, 0);
        flagsLabel->Wrap(-1);
        flagsSizer->Add(flagsLabel, 0, wxALL, 5);

        flagsText = new wxStaticText(this, wxID_ANY, wxT("00000000"), wxDefaultPosition, wxDefaultSize, 0);
        flagsText->Wrap(-1);
        flagsSizer->Add(flagsText, 0, wxALL, 5);

        pcText = new wxStaticText(this, wxID_ANY, wxT("PC"), wxDefaultPosition, wxDefaultSize, 0);
        pcText->Wrap(-1);
        flagsSizer->Add(pcText, 0, wxALL, 5);

        flagsSizer->Add(0, 0, 1, wxEXPAND, 5);

        resetButton = new wxButton(this, wxID_ANY, wxT("Reset CPU"), wxDefaultPosition, wxDefaultSize, 0);
        resetButton->Bind(wxEVT_BUTTON, &benjizm6502::emulatorFrame::onResetButtonClicked, this);
        flagsSizer->Add(resetButton, 0, wxALIGN_RIGHT|wxALL, 5);

        cpuStepButton = new wxButton(this, wxID_ANY, wxT("Step CPU"), wxDefaultPosition, wxDefaultSize, 0);
        cpuStepButton->Bind(wxEVT_BUTTON, &benjizm6502::emulatorFrame::onCpuStepButtonClicked, this);
        flagsSizer->Add(cpuStepButton, 0, wxALIGN_RIGHT|wxALL, 5);


        mainGridSizer->Add(flagsSizer, 1, wxEXPAND, 5);


        SetSizer(mainGridSizer);
        Layout();

        Centre(wxBOTH);
    }

    void emulatorFrame::paintEmulator() {
        // read memory
        for (int i = 0; i < 0x8000; i++) {
            std::uint8_t col = (i & 0b0000000000001111);
            std::uint16_t row = (i & 0b1111111111110000);
            row = (row >> 4);
            std::uint8_t val = emulator->ram->rammap[i];
            memoryGrid->SetCellValue(row, col, wxString::Format(wxT("%02x"), val));
        }

        memoryGrid->AutoSizeColumns();

        accText->SetLabelText(wxString("ACC: " + intToHex((uint16_t)emulator->cpu->a)));
        xText->SetLabelText(wxString("X: " + intToHex((uint16_t)emulator->cpu->x)));
        yText->SetLabelText(wxString("Y: " + intToHex((uint16_t)emulator->cpu->y)));

        pcText->SetLabelText(wxString("PC: " + intToHex(emulator->cpu->pc)));
        flagsText->SetLabelText(wxString(intToBin(emulator->cpu->pf)));

        currentInst->SetLabelText(wxString("Current Instruction: " + emulator->cpu->current.name));
    }

    void emulatorFrame::onResetButtonClicked(wxCommandEvent& event) {
        emulator->load("test.rom");
        paintEmulator();
    }

    void emulatorFrame::onCpuStepButtonClicked(wxCommandEvent& event) {
        emulator->step();
        paintEmulator();
    }

    template<typename T>
    std::string emulatorFrame::intToHex(T i) {
        std::ostringstream stream;
        stream << std::setfill('0') << std::setw(sizeof(T) * 2) << std::hex << i;
        return stream.str();
    }

    std::string emulatorFrame::intToBin(std::uint8_t i) {
        std::ostringstream stream;
        stream << std::setfill('0') << std::setw(sizeof(std::uint8_t) * 8) << std::bitset<8>(i);
        return stream.str();
    }
}