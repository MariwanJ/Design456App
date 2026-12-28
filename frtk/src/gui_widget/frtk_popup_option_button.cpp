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
// LIABILITY, WHETHER IN AN CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  Author :Mariwan Jalal    mariwan.jalal@gmail.com
//

#include <gui_widget/frtk_popup_option_button.h>
#include <frtk.h>
#include <fr_core.h>
#include <fr_constants.h>
#include <gui_widget/frtk_Window.h>
namespace FR {
    static void cb_Selected(Frtk_PopupOptionButton& w, size_t index) {
        // Cast to PopupOptionButton to get the value
        FRTK_CORE_INFO("index ={}", index);
        w.setValue(index);
        w.label(w.getSelectedLabel());
    }

    // Constructor
    Frtk_PopupOptionButton::Frtk_PopupOptionButton(NVGcontext* vg, float x, float y, float w, float h, std::string label, BOX_TYPE b)
        : Frtk_Button(vg, x, y, w, h, label, b),
        m_optionBTNheight(22.0f),
        m_selectedValue(0),
        m_popupVisible(false),
        m_isHovered(false),
        m_lastPopupMouseX(0),
        m_lastPopupMouseY(0),
        m_popupWindow(nullptr)
    {
        FRTK_CORE_APP_ASSERT(vg != NULL);
        m_wdgType = FRTK_POPUP_OPTION_BUTTON;
        m_color = glm::vec4(FR_LIGHT_GRAY);
        m_bkg_color = glm::vec4(FR_WHITE);
        m_cantake_focus = true;
        m_popupVisible = false;
    }

    // Destructor
    Frtk_PopupOptionButton::~Frtk_PopupOptionButton()
    {
    }

    // Set the list of options
    void Frtk_PopupOptionButton::setOptions(const std::vector<std::pair<std::string, float>>& options)
    {
        m_options = options;
        m_label = options.at(0).first;
    }

    // Get the selected value
    float Frtk_PopupOptionButton::getValue() const
    {
        return m_selectedValue;
    }

    void Frtk_PopupOptionButton::setValue(size_t ind)
    {
        m_selectedValue = ind;
    }

    // Get the selected label
    const std::string& Frtk_PopupOptionButton::getSelectedLabel() const
    {
        return m_options.at(m_selectedValue).first;
    }

    // Set a callback
    void Frtk_PopupOptionButton::setCallback(Callback cb)
    {
        m_popupCallback = cb;
    }

    // Show the popup
    void Frtk_PopupOptionButton::showPopup()
    {
        if (m_popupWindow == nullptr) {
            // Create popup window - this is a virtual window that shares the main window's context
            float m_optionBTNheight = 22.0f;
            float startY = 2.0f;
            float optionW = 100.0f; // Leave some padding
            float optionX = 4.0f;

            m_popupWindow = std::make_shared<Frtk_Vwin>(absX(), absY(), m_w, (m_options.size() + 2) * m_optionBTNheight + startY + FRTK_WINDOWS_TITLE_HEIGHT, "", FRTK_UP_BOX);
            m_popupWindow->hasHeader(false);
            // Add the virtual window to the main window's GrpWidget
            if (m_linkTofrtkWindow != nullptr) {
                m_linkTofrtkWindow->m_linkToMainWindow->addChild(m_popupWindow);
            }
            else
                return;

            // create and add option buttons to the popup window
            for (size_t i = 0; i < m_options.size(); i++) {
                // Create option button using the main window's context (shared by popup)
                // The popup window shares the main window's context, so we use the main window's context
                auto optionButton = std::make_shared<Frtk_Button>(m_linkTofrtkWindow->getContext(),
                                                                  optionX,
                                                                  startY + i * m_optionBTNheight,
                                                                  optionW,
                                                                  m_optionBTNheight,
                                                                  m_options[i].first,
                                                                  FRTK_FLAT_BOX);

                // Send the index to the callback so it can show correct value on the label.
                optionButton->set_callback([this, i](Frtk_Widget& w) { cb_Selected(*this, i);});

                // Add the option button to the popup window
                m_popupWindow->addChild(optionButton);
            }
        }
        m_popupVisible = true;
    }

    // Hide the popup
    void Frtk_PopupOptionButton::hidePopup()
    {
        if (m_popupWindow) {
            m_popupWindow->hide();
            if (m_linkTofrtkWindow != nullptr) {
                /// remove it
                m_linkTofrtkWindow->m_linkToMainWindow->removeChild(m_popupWindow);
            }
        }
        m_popupWindow = nullptr;
        m_popupVisible = false;
    }

    // Is the popup visible?
    bool Frtk_PopupOptionButton::isPopupVisible() const
    {
        return m_popupVisible;
    }

    // Enable/disable the button
    void Frtk_PopupOptionButton::disable()
    {
        m_active = false;
        m_popupVisible = false;
        if (m_popupWindow) {
            m_popupWindow->hide();
        }
    }

    void Frtk_PopupOptionButton::activate()
    {
        m_active = true;
    }

    // Draw the widget
    void Frtk_PopupOptionButton::draw()
    {
        if (!m_visible)
            return;
        m_label = m_options.at(m_selectedValue).second;
        Frtk_Button::draw();

        // Draw popup indicator (small arrow)

        if (m_popupVisible) {
            float arrowX = m_x + m_w - 11.0f;
            float arrowY = m_y + m_h - 4.0f;

            // Draw arrow pointing up
            nvgBeginPath(m_vg);
            nvgMoveTo(m_vg, arrowX - 8.0f, arrowY);
            nvgLineTo(m_vg, arrowX, arrowY - 16.0f);
            nvgLineTo(m_vg, arrowX + 8.0f, arrowY);
            nvgFillColor(m_vg, glmToNVG(m_borderColor));
            nvgFill(m_vg);
        }
    }
    // Handle events
    int Frtk_PopupOptionButton::handle(int e)
    {
        if (!m_active || !m_visible)
            return 0;

        if (e == FR_LEFT_PUSH) {
            if (m_popupVisible) {
                // Hide popup on click
                hidePopup();
                // Execute callback
                if (m_popupCallback) {
                    do_callback();
                }
            }
            else {
                // Show popup
                showPopup();
            }
            return 1;
        }

        return 0;
    }

    // Handle popup window events
    int Frtk_PopupOptionButton::handlePopupEvents(int e)
    {
        if (e == FR_LEFT_PUSH) {
            // Hide popup on click
            hidePopup();
            // Execute callback
            if (m_popupCallback) {
                m_popupCallback((Frtk_Widget&)*this);
            }
            return 1;
        }
        return 0;
    }

    // Draw the popup window
    void Frtk_PopupOptionButton::drawPopupWindow()
    {
        // The popup window is drawn by its own draw() method in Frtk_Window
        // This method is only called for visual effects on the main window
        (void)m_popupVisible;
        (void)m_popupWindow;
    }

}