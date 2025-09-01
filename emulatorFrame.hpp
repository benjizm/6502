#pragma once

#include "wx/wx.h"
#include "wx/grid.h"
#include "emulator.hpp"

namespace benjizm6502 {
    struct emulatorFrame : public wxFrame {
    protected:
		wxGrid* memoryGrid;
        wxStaticText* memoryText;
		wxStaticText* accText;
		wxStaticText* xText;
		wxStaticText* yText;
		wxStaticText* flagsLabel;
		wxStaticText* flagsText;
		wxStaticText* pcText;
		wxStaticText* currentInst;
		wxButton* resetButton;
		wxButton* cpuStepButton;

	public:
		emulatorFrame(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize(600, 400), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL);
		~emulatorFrame();

	private:
		emulator* emulator;

		void initFrame();
		void paintEmulator();
		void onCpuStepButtonClicked(wxCommandEvent& event);
		void onResetButtonClicked(wxCommandEvent& event);

		template<typename T>
		std::string intToHex(T i);
		std::string intToBin(std::uint8_t i);
    };
}