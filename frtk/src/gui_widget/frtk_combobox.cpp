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

#include <frtk.h>
#include <fr_core.h>
#include <fr_constants.h>
#include <fr_window.h>
#include <algorithm>
#include <gui_widget/frtk_Window.h>
#include <gui_widget/frtk_combobox.h>

namespace FR {
    static const glm::vec4 HOVER_COLOR(0.75f, 0.87f, 1.0f, 1.0f);

    // Draws an icon at the left side of a button (0 = no icon)
    static void drawIcon(NVGcontext* vg, int image, float x, float y, float h, float alpha) {
        if (image == 0)
            return;
        const float size = h - 6.0f;
        NVGpaint paint = nvgImagePattern(vg, x + 4.0f, y + 3.0f, size, size, 0.0f, image, alpha);
        nvgBeginPath(vg);
        nvgRect(vg, x + 4.0f, y + 3.0f, size, size);
        nvgFillPaint(vg, paint);
        nvgFill(vg);
    }

    // The popup window and its list, without the blue focus outline
    template <class Base>
    class NoFocusOutline : public Base {
    public:
        using Base::Base;
        void draw_focus() override {}
        void draw_focus(BOX_TYPE, float, float, float, float) override {}
        void draw_focus(BOX_TYPE, float, float, float, float, glm::vec4) override {}
    };

    static void cb_Selected(Frtk_ComboBox& w, size_t index) {
        w.setValue(index);
        w.label(w.getSelectedLabel());
        w.hidePopup();
    }

    Frtk_ComboBox::Frtk_ComboBox(NVGcontext* vg, float x, float y, float w, float h, std::string label, BOX_TYPE b)
        : Frtk_Button(vg, x, y, w, h, label, b),
        m_maxVisibleRows(8),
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

    // Set the list of options
    void Frtk_ComboBox::setOptions(const std::vector<ListboxComboBoxOption_t >& options)
    {
        hidePopup();
        // Free the icons of the old list
        for (const auto& icon : m_icons)
            if (icon.second != 0)
                nvgDeleteImage(m_vg, icon.second);
        m_icons.clear();

        m_options = options;
        m_selectedValue = 0;
        m_label = m_options.empty() ? "" : m_options[0].label;
    }

    int Frtk_ComboBox::loadIcon(const std::string& path)
    {
        if (path.empty())
            return 0;
        auto found = m_icons.find(path);
        if (found != m_icons.end())
            return found->second;
        int image = nvgCreateImage(m_vg, path.c_str(), 0); // 0 if it cannot be loaded
        m_icons[path] = image;
        return image;
    }

    void Frtk_ComboBox::addItem(const ListboxComboBoxOption_t& item, int index)
    {
        hidePopup(); // rebuilt with the new items next time it opens
        if (index < 0 || index > itemCount())
            index = itemCount();
        // Keep the same item selected
        if (!m_options.empty() && static_cast<size_t>(index) <= m_selectedValue)
            m_selectedValue++;
        m_options.insert(m_options.begin() + index, item);
    }

    bool Frtk_ComboBox::removeItem(int index)
    {
        if (index < 0 || index >= itemCount())
            return false;
        hidePopup();
        m_options.erase(m_options.begin() + index);
        // If the selected item was removed, the next one (or the last) is selected
        if (static_cast<size_t>(index) < m_selectedValue ||
            (m_selectedValue > 0 && m_selectedValue >= m_options.size()))
            m_selectedValue--;
        return true;
    }

    int Frtk_ComboBox::itemCount() const
    {
        return static_cast<int>(m_options.size());
    }

    // Get the index of selected value
    float Frtk_ComboBox::getValue() const
    {
        return m_selectedValue;
    }
    // Set the index of selected value
    void Frtk_ComboBox::setValue(size_t ind)
    {
        if (ind < m_options.size())
            m_selectedValue = ind;
    }

    // Get the selected label
    const std::string& Frtk_ComboBox::getSelectedLabel() const
    {
        static const std::string empty;
        return m_options.empty() ? empty : m_options[m_selectedValue].label;
    }

    void Frtk_ComboBox::maxVisibleRows(int rows)
    {
        if (rows > 0) {
            hidePopup();
            m_maxVisibleRows = rows;
        }
    }

    void Frtk_ComboBox::showPopup()
    {
        if (m_popupWindow != nullptr || m_options.empty() || m_linkTofrtkWindow == nullptr)
            return;

        const float margin = 2.0f;
        const float rows = static_cast<float>(std::min(itemCount(), m_maxVisibleRows));
        const float listH = rows * m_h + 6.0f; // 6 = the list box padding
        const float popupH = listH + 2 * margin;

        // Below the button, or above it if there is no room below
        float popupY = absY() + m_h;
        if (popupY + popupH > static_cast<float>(m_mainWindow->h()) && absY() >= popupH)
            popupY = absY() - popupH;

        m_popupWindow = std::make_shared<NoFocusOutline<Frtk_Vwin>>(absX(), popupY, m_w, popupH, "", FRTK_UP_BOX);
        m_popupWindow->hasHeader(false);
        // The content area was laid out below a title bar. With the header hidden,
        // move it up by FRTK_WINDOWS_TITLE_HEIGHT and give it the full height.
        m_popupWindow->m_guiWindow->position(absX(), popupY);
        m_popupWindow->m_guiWindow->size(m_w, popupH);
        m_linkTofrtkWindow->m_linkToMainWindow->addChild(m_popupWindow);

        m_popupList = std::make_shared<NoFocusOutline<Frtk_ListBox>>(m_linkTofrtkWindow->getContext(),
                                                     margin, margin, m_w - 2 * margin, listH);
        m_popupList->rowHeight(m_h);
        m_popupList->setOptions(m_options);
        m_popupList->setSelected(static_cast<int>(m_selectedValue)); // scrolls to it
        m_popupList->set_click_callback([this](int index) { cb_Selected(*this, index); });
        m_popupWindow->addChild(m_popupList);
        m_popupVisible = true;
    }

    void Frtk_ComboBox::hidePopup()
    {
        if (m_popupWindow) {
            // Do not leave the framework pointing at the closed popup
            if (g_focusedWdgt.keyboardOwner == m_popupWindow.get())
                g_focusedWdgt.keyboardOwner = nullptr;
            if (g_focusedWdgt.current == m_popupList.get())
                g_focusedWdgt.current = nullptr;
            if (g_focusedWdgt.prev == m_popupList.get())
                g_focusedWdgt.prev = nullptr;

            m_popupList->clear(); // frees its icons
            m_popupList = nullptr;

            m_popupWindow->hide();
            if (m_linkTofrtkWindow != nullptr) {
                /// remove it
                m_linkTofrtkWindow->m_linkToMainWindow->removeChild(m_popupWindow);
            }
            m_closedWindow = std::move(m_popupWindow);
        }
        m_popupWindow = nullptr;
        m_popupVisible = false;
    }

    bool Frtk_ComboBox::isPopupVisible() const
    {
        return m_popupVisible;
    }

    void Frtk_ComboBox::disable()
    {
        hidePopup();
        m_active = false;
    }

    void Frtk_ComboBox::activate()
    {
        m_active = true;
    }

    void Frtk_ComboBox::draw()
    {
        if (!m_visible)
            return;
        m_label = getSelectedLabel();
        const glm::vec4 normal = m_color;
        if (m_active && isMouse_inside())
            m_color = HOVER_COLOR; // mouse-over
        Frtk_Button::draw();
        m_color = normal;

        // Draw popup indicator (engraved arrow)
        float arrowX = m_x + m_w - 13.0f;

        if (m_popupVisible)
        {
            // Arrow pointing up
            float arrowY = m_y + m_h - 5.0f;

            nvgBeginPath(m_vg);
            nvgMoveTo(m_vg, arrowX - 5.0f, arrowY);
            nvgLineTo(m_vg, arrowX, arrowY - 5.0f);
            nvgLineTo(m_vg, arrowX + 5.0f, arrowY);

            // Dark engraved shadow
            nvgStrokeColor(m_vg, nvgRGBAf(0.0f, 0.0f, 0.0f, 0.509f));
            nvgStrokeWidth(m_vg, 2.5f);
            nvgLineCap(m_vg, NVG_ROUND);
            nvgLineJoin(m_vg, NVG_ROUND);
            nvgStroke(m_vg);

            // Highlighted inner edge
            nvgBeginPath(m_vg);
            nvgMoveTo(m_vg, arrowX - 5.0f, arrowY - 1.0f);
            nvgLineTo(m_vg, arrowX, arrowY - 6.0f);
            nvgLineTo(m_vg, arrowX + 5.0f, arrowY - 1.0f);

            nvgStrokeColor(m_vg, glmToNVG(m_borderColor));
            nvgStrokeWidth(m_vg, 1.2f);
            nvgStroke(m_vg);
        }
        else
        {
            // Arrow pointing down
            float arrowY = m_y + m_h - 19.0f;

            nvgBeginPath(m_vg);
            nvgMoveTo(m_vg, arrowX - 5.0f, arrowY);
            nvgLineTo(m_vg, arrowX, arrowY + 5.0f);
            nvgLineTo(m_vg, arrowX + 5.0f, arrowY);

            // Dark engraved shadow
            nvgStrokeColor(m_vg, nvgRGBAf(0.0f, 0.0f, 0.0f, 0.509f));
            nvgStrokeWidth(m_vg, 2.5f);
            nvgLineCap(m_vg, NVG_ROUND);
            nvgLineJoin(m_vg, NVG_ROUND);
            nvgStroke(m_vg);

            // Highlighted inner edge
            nvgBeginPath(m_vg);
            nvgMoveTo(m_vg, arrowX - 5.0f, arrowY + 1.0f);
            nvgLineTo(m_vg, arrowX, arrowY + 6.0f);
            nvgLineTo(m_vg, arrowX + 5.0f, arrowY + 1.0f);

            nvgStrokeColor(m_vg, glmToNVG(m_borderColor));
            nvgStrokeWidth(m_vg, 1.2f);
            nvgStroke(m_vg);
        }

        if (m_IconTexture != 0) {
            drawImage();//Dimensions are already calculated using style
        }
        else {
            applyStyle(); //We still need to apply style
        }
        drawLabel();
        if (!m_options.empty())
            drawIcon(m_vg, loadIcon(m_options[m_selectedValue].iconPath), m_x, m_y, m_h, m_active ? 1.0f : 0.5f);
        draw_focus();
        draw_tooltips();
    }
    // Handle events
    int Frtk_ComboBox::handle(int e)
    {
        if (!m_active || !m_visible)
            return 0;

        if (e == FR_LEFT_PUSH) {
            if (m_popupVisible) {
                // Hide popup on click
                hidePopup();
                // Execute callback
                do_callback();
            }
            else {
                // Show popup
                showPopup();
                do_callback();
            }
            return 1;
        }
        return 0;
    }

    // Handle popup window events
    int Frtk_ComboBox::handlePopupEvents(int e)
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

}