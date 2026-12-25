//
// This file is a part of the Open Source Design456App
// MIT License
//
// Copyright (c) 2026
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  Author :Mariwan Jalal    mariwan.jalal@gmail.com
//

#include <gui_widget/examples/popup_option_button_demo.h>
#include <gui_widget/frtk_popup_option_button.h>
#include <gui_widget/frtk_box.h>
#include <gui_widget/frtk_button.h>
#include <fr_core.h>
#include <fr_constants.h>

namespace FR {
    // Callback function when an option is selected
    static void onOptionSelected(Frtk_Widget& widget) {
        // Cast to PopupOptionButton to get the value
        Frtk_PopupOptionButton* popupBtn = dynamic_cast<Frtk_PopupOptionButton*>(&widget);
        if (popupBtn) {
            float value = popupBtn->getValue();
            std::string label = popupBtn->getSelectedLabel();
            FRTK_CORE_INFO("Selected: %s = %.1f mm", label.c_str(), value);
        }
    }

    std::shared_ptr<Frtk_Vwin> runPopupOptionButtonDemo() {
        // Create the main window
        auto window = std::make_shared<Frtk_Vwin>(100.0f, 50.0f, 600.0f, 500.0f,
                                                  "Popup Option Button Demo", FRTK_UP_BOX);

        // Create a group widget to hold our controls
        auto group = std::make_shared<Frtk_GrpWidget>(window->getContext(), 50.0f, 80.0f, 500.0f, 400.0f,
                                                      "Grid Size Options", FRTK_NO_BOX);
        group->parent(window.get());

        // Define the grid size options (similar to the image shown)
        std::vector<std::pair<std::string, float>> gridOptions = {
            { "Grid0.10mm", 0.1f },
            { "Grid0.50mm", 0.5f },
            { "Grid1.0mm", 1.0f },
            { "Grid2.0mm", 2.0f },
            { "Grid3.0mm", 3.0f },
            { "Grid4.0mm", 4.0f },
            { "Grid5.0mm", 5.0f },
            { "Grid6.0mm", 6.0f },
            { "Grid7.0mm", 7.0f },
            { "Grid8.0mm", 8.0f },
            { "Grid9.0mm", 9.0f },
            { "Grid10.0mm", 10.0f },
            { "Grid15.0mm", 15.0f },
            { "Grid20.0mm", 20.0f },
            { "Grid30.0mm", 30.0f },
            { "Grid40.0mm", 40.0f },
            { "Grid50.0mm", 50.0f },
            { "Grid60.0mm", 60.0f },
            { "Grid70.0mm", 70.0f },
            { "Grid80.0mm", 80.0f },
            { "Grid90.0mm", 90.0f },
            { "Grid100.0mm", 100.0f }
        };

        // Create the popup option button
        auto popupButton = std::make_shared<Frtk_PopupOptionButton>(
            window->getContext(), 50.0f, 150.0f, 200.0f, 30.0f, "Grid Size"
        );
        popupButton->parent(window.get());

        // Set the options
        popupButton->setOptions(gridOptions);

        // Set the callback
        popupButton->setCallback(onOptionSelected);

        // Add to group
        group->addChild(popupButton);

        // Add some info labels
        auto infoLabel = std::make_shared<Frtk_Box>(50.0f, 200.0f, 500.0f, 100.0f,
                                                    "Selected Grid Size", FRTK_NO_BOX);
        infoLabel->parent(window.get());
        infoLabel->bkg_color(glm::vec4(0.9f, 0.9f, 0.9f, 1.0f));

        // Add a regular button to show it works
        auto regularButton = std::make_shared<Frtk_Button>(50.0f, 320.0f, 150.0f, 40.0f,
                                                           "Regular Button", FRTK_UP_BOX);
        regularButton->parent(window.get());

        // Add a help button
        auto helpButton = std::make_shared<Frtk_Button>(220.0f, 320.0f, 100.0f, 40.0f,
                                                        "Help", FRTK_UP_BOX);
        helpButton->parent(window.get());

        // Add a reset button
        auto resetButton = std::make_shared<Frtk_Button>(340.0f, 320.0f, 100.0f, 40.0f,
                                                         "Reset", FRTK_UP_BOX);
        resetButton->parent(window.get());

        // Add to group
        group->addChild(infoLabel);
        group->addChild(regularButton);
        group->addChild(helpButton);
        group->addChild(resetButton);

        // Add group to window
        window->addChild(group);

        return window;
    }
}