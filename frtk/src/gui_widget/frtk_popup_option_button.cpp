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

    // Constructor
    Frtk_PopupOptionButton::Frtk_PopupOptionButton(NVGcontext* vg, float x, float y, float w, float h, std::string label, BOX_TYPE b)
        : Frtk_Button(vg, x, y, w, h, label, b),
          m_selectedValue(0.0f),
          m_selectedLabel(""),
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
        if (m_popupWindow) {
            delete m_popupWindow;
            m_popupWindow = nullptr;
        }
    }

    // Set the list of options
    void Frtk_PopupOptionButton::setOptions(const std::vector<std::pair<std::string, float>>& options)
    {
        m_options = options;
        if (m_options.empty()) {
            m_selectedValue = 0.0f;
            m_selectedLabel = "";
        } else {
            // Find the selected value in the options
            for (const auto& opt : m_options) {
                if (std::abs(opt.second - m_selectedValue) < 0.001f) {
                    m_selectedLabel = opt.first;
                    break;
                }
            }
            if (m_selectedLabel.empty()) {
                m_selectedLabel = m_options[0].first;
                m_selectedValue = m_options[0].second;
            }
        }
    }

    // Get the selected value
    float Frtk_PopupOptionButton::getValue() const
    {
        return m_selectedValue;
    }

    // Get the selected label
    const std::string& Frtk_PopupOptionButton::getSelectedLabel() const
    {
        return m_selectedLabel;
    }

    // Set a callback
    void Frtk_PopupOptionButton::setCallback(Callback cb)
    {
        m_popupCallback = cb;
    }

    // Helper to cast Widget to PopupOptionButton for callback
    Frtk_PopupOptionButton& Frtk_PopupOptionButton::getThis() { return *this; }

    // Show the popup
    void Frtk_PopupOptionButton::showPopup()
    {
        if (m_popupWindow == nullptr) {
            // Create popup window
            int popupX = static_cast<int>(m_x + m_w);
            int popupY = static_cast<int>(m_y - 150); // Position above the button

            m_popupWindow = new Frtk_Window(popupX, popupY, 120, 200, "Options", FRTK_ROUND_UP_BOX);
            m_popupWindow->setlinkToMain(m_linkToMainWindow.get());

            // Show the popup window first to initialize its context
            m_popupWindow->show();

            // Now create and add option buttons to the popup window
            float optionHeight = 22.0f;
            float startY = popupY + 10.0f;
            float optionW = 100.0f; // Leave some padding

            for (size_t i = 0; i < m_options.size(); i++) {
                float optionX = popupX + 10.0f;
                float optionY = startY + i * optionHeight;
                float optionW_actual = optionW;
                float optionH = optionHeight;

                // Check if this option is selected
                bool isSelected = (std::abs(m_options[i].second - m_selectedValue) < 0.001f);

                // Create and add option button to popup window using the popup window's context
                auto optionButton = std::make_shared<Frtk_Button>( m_popupWindow->getContext(), optionX, optionY, optionW_actual, optionH, m_options[i].first, FRTK_NO_BOX );
                optionButton->value(isSelected ? 1 : 0);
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
        }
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
        if (!m_visible) return;

        // Draw background
        drawFilledRect(m_vg, { { m_x, m_y }, { m_w, m_h } }, 0.0f, FRTK_THIN_BORDER, glmToNVG(m_bkg_color), glmToNVG(glm::vec4(FR_DARK_SHADOW)), true);

        // Draw border
        drawLineWithState(m_vg, { { m_x, m_y }, { m_w, m_h } }, FRTK_THIN_BORDER, glmToNVG(m_borderColor), glmToNVG(glm::vec4(FR_DARK_SHADOW)), true);

        // Draw label
        drawLabel();

        // Draw focus indicator
        draw_focus();

        // Draw popup window if visible
        drawPopupWindow();

        // Draw popup indicator (small arrow)
        if (m_popupVisible) {
            float arrowX = m_x + m_w * 0.5f - 3.0f;
            float arrowY = m_y + m_h - 4.0f;

            // Draw arrow pointing up
            nvgBeginPath(m_vg);
            nvgMoveTo(m_vg, arrowX - 2.0f, arrowY);
            nvgLineTo(m_vg, arrowX, arrowY - 4.0f);
            nvgLineTo(m_vg, arrowX + 2.0f, arrowY);
            nvgFillColor(m_vg, glmToNVG(m_borderColor));
            nvgFill(m_vg);
        }
    }

    // Draw the label
    void Frtk_PopupOptionButton::drawLabel()
    {
        // Draw the selected value - use the font settings from applyStyle()
        std::string displayValue = m_selectedLabel;
        if (displayValue.empty()) {
            displayValue = "Select";
        }

        // Draw text centered on the button using the font settings already set by applyStyle()
        nvgText(m_vg, m_x + m_w * 0.5f, m_y + m_h * 0.5f, displayValue.c_str(), nullptr);
    }

    // Handle events
    int Frtk_PopupOptionButton::handle(int e)
    {
        if (!m_active || !m_visible) return 0;

        if (e == FR_LEFT_PUSH) {
            if (m_popupVisible) {
                // Hide popup on click
                hidePopup();
                // Execute callback
                if (m_popupCallback) {
                    m_popupCallback((Frtk_Widget&)*this);
                }
            } else {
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

    // Draw a single option button
    void Frtk_PopupOptionButton::drawOptionButton(NVGcontext* vg, float x, float y, float w, float h,
                                                  const std::string& label, float value, bool isSelected, bool isHovered)
    {
        // Background color - use darker colors to be visible on light gray popup
        NVGcolor bgColor;
        if (isSelected) {
            bgColor = nvgRGBAf(0.7f, 0.7f, 0.7f, 1.0f); // Darker gray for selected
        } else if (isHovered) {
            bgColor = nvgRGBAf(0.65f, 0.65f, 0.65f, 1.0f); // Even darker for hover
        } else {
            bgColor = nvgRGBAf(0.6f, 0.6f, 0.6f, 1.0f); // Dark gray for normal
        }

        // Draw background
        drawFilledRect(vg, { { x, y }, { w, h } }, 0.0f, FRTK_NO_BORDER,
                       bgColor, nvgRGBAf(0.0f, 0.0f, 0.0f, 0.0f), true);

        // Draw border if not selected
        if (!isSelected) {
            drawLineWithState(vg, { { x, y }, { w, h } }, FRTK_EXTRA_THIN_BORDER,
                             nvgRGBAf(0.2f, 0.2f, 0.2f, 1.0f), nvgRGBAf(0.0f, 0.0f, 0.0f, 0.0f), true);
        }

        // Draw text
        nvgFontSize(vg, 11.0f);
        nvgFontFace(vg, "DejaVu Sans");
        nvgTextAlign(vg, NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);
        nvgFillColor(vg, nvgRGBAf(0.0f, 0.0f, 0.0f, 1.0f));
        float bounds[4];
        nvgText(vg, x + 5.0f, y + h * 0.5f, label.c_str(), nullptr);
        nvgTextBounds(vg, x + 5.0f, y + h * 0.5f, label.c_str(), nullptr, bounds);
        float textWidth = bounds[2] - bounds[0];
        float textX = x + 5.0f;
        float textY = y + h * 0.5f;

        // Draw text again to ensure it renders
        nvgText(vg, textX, textY, label.c_str(), nullptr);

        // Draw value indicator (color bar)
        if (!label.empty()) {
            float barX = textX + textWidth + 5.0f;
            float barW = 12.0f;
            float barH = h - 4.0f;

            // Draw color bar based on value
            float barY = y + (h - barH) * 0.5f;

            // Map value to color (from the image, it seems to use a gradient)
            float normalizedValue = std::min(1.0f, std::max(0.0f, value / 100.0f));

            // Gradient from light to dark based on value
            NVGcolor barColor;
            barColor.r = 0.5f + normalizedValue * 0.5f;
            barColor.g = 0.5f + normalizedValue * 0.5f;
            barColor.b = 0.5f + normalizedValue * 0.5f;
            barColor.a = 1.0f;

            drawFilledRect(vg, { { barX, barY }, { barW, barH } }, 0.0f, FRTK_NO_BORDER,
                           barColor, nvgRGBAf(0.0f, 0.0f, 0.0f, 0.0f), false);
        }
    }

}