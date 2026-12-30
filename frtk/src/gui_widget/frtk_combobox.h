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
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN AN CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  Author :Mariwan Jalal    mariwan.jalal@gmail.com
//

#ifndef FRTK_COMBOBOX_H
#define FRTK_COMBOBOX_H

#include <frtk.h>
#include <fr_core.h>
#include <map>
#include <gui_widget/frtk_button.h>
#include <gui_widget/frtk_listbox.h>
#include <gui_widget/frtk_draw.h>

namespace FR {
    // Popup Option Button - Shows a list of option buttons when clicked
    // Similar to the grid size selector shown in the image
    class FRTK_API Frtk_ComboBox : public Frtk_Button {
    public:
        // Constructor
        Frtk_ComboBox(NVGcontext* vg, float x, float y, float w, float h, std::string label = "Options", BOX_TYPE b = FRTK_UP_BOX);

        // Set the list of options (labels and values)
        void setOptions(const std::vector<ListboxComboBoxOption_t>& options);

        // Add an item (-1 = at the end) or remove one. An open popup is closed.
        void addItem(const ListboxComboBoxOption_t& item, int index = -1);
        bool removeItem(int index);
        int itemCount() const;

        // Get the selected value
        float getValue() const;
        void setValue(size_t ind);

        // Get the selected label
        const std::string& getSelectedLabel() const;

        // Rows shown in the popup before it scrolls (default 8)
        void maxVisibleRows(int rows);

        // Show the popup
        void showPopup();

        // Hide the popup
        void hidePopup();

        // Is the popup visible?
        bool isPopupVisible() const;

        // Enable/disable the button
        virtual void disable() override;
        virtual void activate() override;

    protected:
        virtual void draw() override;
        virtual int handle(int e) override;

    private:
        // Draw the popup window with option buttons
        void drawPopupWindow();

        // Handle popup window events
        int handlePopupEvents(int e);

        // Data members
        int m_maxVisibleRows;
        std::shared_ptr<Frtk_ListBox> m_popupList;
        std::vector<ListboxComboBoxOption_t> m_options;
        std::map<std::string, int> m_icons; // path -> NanoVG image, so each file loads once
        int loadIcon(const std::string& path);
        size_t m_selectedValue;
        bool m_popupVisible;
        bool m_isHovered;
        int m_lastPopupMouseX;
        int m_lastPopupMouseY;
        std::shared_ptr<Frtk_Vwin> m_popupWindow;
        Callback m_popupCallback;
        // Keeps a closed popup alive while one of its buttons may still be running
        std::shared_ptr<Frtk_Vwin> m_closedWindow;
    };
}

#endif // FRTK_COMBOBOX_H