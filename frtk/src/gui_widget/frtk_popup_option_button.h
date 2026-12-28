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

#ifndef FRTK_POPUP_OPTION_BUTTON_H
#define FRTK_POPUP_OPTION_BUTTON_H

#include <frtk.h>
#include <gui_widget/frtk_button.h>
#include <gui_widget/frtk_draw.h>

namespace FR {
    // Popup Option Button - Shows a list of option buttons when clicked
    // Similar to the grid size selector shown in the image
    class FRTK_API Frtk_PopupOptionButton : public Frtk_Button {
    public:
        // Constructor
        Frtk_PopupOptionButton(NVGcontext* vg, float x, float y, float w, float h, std::string label = "Options", BOX_TYPE b = FRTK_UP_BOX);

        virtual  ~Frtk_PopupOptionButton();

        // Set the list of options (labels and values)
        void setOptions(const std::vector<std::pair<std::string, float>>& options);

        // Get the selected value
        float getValue() const;
        void setValue(size_t ind);

        // Get the selected label
        const std::string& getSelectedLabel() const;

        // Set a callback when an option is selected
        void setCallback(Callback cb);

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
//        virtual void drawLabel() override;

    private:
        // Draw the popup window with option buttons
        void drawPopupWindow();

        // Draw a single option button
        void drawOptionButton(NVGcontext* vg, float x, float y, float w, float h,
                              const std::string& label, float value, bool isSelected, bool isHovered);

        // Handle popup window events
        int handlePopupEvents(int e);

        // Data members
        float m_optionBTNheight;
        std::vector<std::pair<std::string, float>> m_options;
        size_t m_selectedValue;
        bool m_popupVisible;
        bool m_isHovered;
        int m_lastPopupMouseX;
        int m_lastPopupMouseY;
        std::shared_ptr<Frtk_Vwin> m_popupWindow;
        Callback m_popupCallback;
    };
}

#endif // FRTK_POPUP_OPTION_BUTTON_H