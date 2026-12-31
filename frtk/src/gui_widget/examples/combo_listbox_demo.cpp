//
// This file is a part of the Open Source Design456App
// MIT License
//
// Copyright (c) 2027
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

#include <gui_widget/examples/combo_listbox_demo.h>
#include <gui_widget/frtk_combobox.h>
#include <gui_widget/frtk_listbox.h>
#include <gui_widget/frtk_box.h>
#include <gui_widget/frtk_button.h>
#include <fr_core.h>
#include <fr_constants.h>

namespace FR {
    // Callback function when an option is selected
    static void cb_OptionSelected(Frtk_Widget& widget) {
        // Cast to PopupOptionButton to get the value
        Frtk_ComboBox* popupBtn = dynamic_cast<Frtk_ComboBox*>(&widget);
        if (popupBtn) {
            float value = popupBtn->getValue();
            std::string label = popupBtn->getSelectedLabel();
            FRTK_CORE_INFO("Selected: %s = %.1f mm", label.c_str(), value);
        }
    }

    std::shared_ptr<Frtk_Vwin> runCombo_Listbox_Demo() {
        // Create the main window
        auto window = std::make_shared<Frtk_Vwin>(600.0f, 160.0f, 600.0f, 500.0f, "ListBox & ComboBox Demo", FRTK_UP_BOX);

        // Create a group widget to hold our controls
        auto group = std::make_shared<Frtk_GrpWidget>(window->getContext(), 50.0f, 80.0f, 500.0f, 300.0f, "Grid Size Options", FRTK_DOWN_FRAME);
        group->lblAlign(NVG_ALIGN_TOP_CENTER);
        group->parent(window.get());

        // Define the grid size options (similar to the image shown)
        std::vector< ListboxComboBoxOption_t> gridOptions = {
            { "0.10mm", 0.1f    ,iconPath + "32x32/GridSizePointOne.png" },
            { "0.50mm", 0.5f    ,iconPath + "32x32/GridSizePointFive.png" },
            { "1.0mm", 1.0f     ,iconPath + "32x32/GridSizeOne.png" },
            { "2.0mm", 2.0f     ,iconPath + "32x32/GridSizeTwo.png" },
            { "3.0mm", 3.0f     ,iconPath + "32x32/GridSizeThree.png" },
            { "4.0mm", 4.0f     ,iconPath + "32x32/GridSizeFour.png" },
            { "5.0mm", 5.0f     ,iconPath + "32x32/GridSizeFive.png" },
            { "6.0mm", 6.0f     ,iconPath + "32x32/GridSizeSix.png" },
            { "7.0mm", 7.0f     ,iconPath + "32x32/GridSizeSeven.png" },
            { "8.0mm", 8.0f     ,iconPath + "32x32/GridSizeEight.png" },
            { "9.0mm", 9.0f     ,iconPath + "32x32/GridSizeNine.png" },
            { "10.0mm", 10.0f   ,iconPath + "32x32/GridSizeTen.png" },
            { "15.0mm", 15.0f   ,iconPath + "32x32/GridSizeFifteen.png" },
            { "20.0mm", 20.0f   ,iconPath + "32x32/GridSizeTwenty.png" },
            { "30.0mm", 30.0f   ,iconPath + "32x32/GridSizeThirty.png" },
            { "40.0mm", 40.0f   ,iconPath + "32x32/GridSizeForty.png" },
            { "50.0mm", 50.0f   ,iconPath + "32x32/GridSizeFifty.png" },
            { "60.0mm", 60.0f   ,iconPath + "32x32/GridSizeSixty.png" },
            { "70.0mm", 70.0f   ,iconPath + "32x32/GridSizeSeventy.png" },
            { "80.0mm", 80.0f   ,iconPath + "32x32/GridSizeEighty.png" },
            { "90.0mm", 90.0f   ,iconPath + "32x32/GridSizeNinety.png" },
            { "100.0mm", 100.0f ,iconPath + "32x32/GridSizeOneHundred.png" }
        };

        // Create the popup option button
        auto comboButton = std::make_shared<Frtk_ComboBox>(window->getContext(), 50.0f, 50.0f, 200.0f, 30.0f, "ComboBox");
        auto listbox = std::make_shared<Frtk_ListBox>(window->getContext(), 50.0f, 100.0f, 200.0f, 150.0f, "ListBox");
        comboButton->parent(window.get());
        listbox->parent(window.get());

        // Set the options
        comboButton->setOptions(gridOptions);
        listbox->setOptions(gridOptions);

        // Set the callback
        comboButton->set_callback(cb_OptionSelected);
        listbox->set_callback(cb_OptionSelected);

        // Add to group
        group->addChild(comboButton);
        group->addChild(listbox);
        group->m_linkTofrtkWindow = window.get();

        // Add group to window
        window->addChild(group);
        return window;
    }
}