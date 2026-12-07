#pragma once

#include <initializer_list>
#include "DisplayScreen.h"
#include "DisplayLabel.h"

// a DisplayScreen with its labels

class DisplayPage : public DisplayScreen {
    public:
        DisplayPage(int rot, std::initializer_list<DisplayLabel*> labels) : DisplayScreen(rot) {
            labelCount = labels.size();
            this->labels = new DisplayLabel*[labelCount];

            int i = 0;
            for (const auto& label : labels) {
                this->labels[i++] = label;
            }

        };
        void Begin(DisplayPanel *panel, bool activate = true) {
            DisplayScreen::Begin(panel, activate);
            for (int i = 0; i < labelCount; i++) {
                labels[i]->AddToParentDisplay(this);
            }
        }
    private:
        DisplayLabel **labels;
        int labelCount;
};
