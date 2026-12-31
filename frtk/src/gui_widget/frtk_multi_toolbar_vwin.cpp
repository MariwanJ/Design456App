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
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
//  Author :Mariwan Jalal    mariwan.jalal@gmail.com
//

#include <gui_widget/frtk_multi_toolbar_vwin.h>
#include <gui_widget/frtk_toggle_button.h>
#include <gui_widget/frtk_Toggle_light_button.h>
#include <gui_widget/frtk_Toggle_round_button.h>
#include <gui_widget/frtk_check_button.h>
#include <gui_widget/frtk_switch_button.h>
#include <gui_widget/frtk_light_button.h>
#include <gui_widget/frtk_round_button.h>

namespace FR {
#define DOCKING_BTN_SIZE FRTK_TOOLBAR_BUTTON_HEGHT/2
    Frtk_MultiToolBarVwin::Frtk_MultiToolBarVwin(float X, float Y, float W, float H, std::string lbl,
                                                 const std::vector<toolbBTN_t>& tools, bool horizontal, BOX_TYPE b, WIDGTYPE btnType) :
        Frtk_ToolBarVwin(X, Y, W, H, lbl, tools, horizontal, b, btnType)
    {
        m_boxType = b;
        init();
        m_wdgType = FRTK_TOOLBARWIN;
        if (m_horizontal)
            m_dockingSize = { { 0.0,0.0 },{ FRTK_TOOLBAR_BUTTON_HEGHT,FRTK_MULTI_TOOLBAR_HEIGHT } };
        else
            m_dockingSize = { { 0.0,0.0 },{ FRTK_MULTI_TOOLBAR_HEIGHT,FRTK_TOOLBAR_BUTTON_HEGHT } };
        //Create the buttons
        addButton(tools);
        m_linkTofrtkWindow = this;
    }
    void Frtk_MultiToolBarVwin::addButton(const std::vector<toolbBTN_t>& btns)
    {
        Dim_float_t btnDim;

        if (m_horizontal)
            btnDim = { { DOCKING_BTN_SIZE + 1.f, 0.f },
                      { m_dockingSize.size.w, m_dockingSize.size.h } };
        else
            btnDim = { { 0.f, FRTK_TOOLBAR_BUTTON_HEGHT + 1.f },
                       { m_dockingSize.size.w, m_dockingSize.size.h } };

        constexpr int maxRows = 3;

        const float startX = btnDim.pos.x;
        const float startY = btnDim.pos.y;
        const float rightEdge = m_w - m_padding;

        float x = startX;
        float y = startY;

        int currentRow = 0;

        // First button is selected by default.
        bool first = true;

        for (const auto& item : btns)
        {



            // Horizontal toolbar: move to the next row if the button
            // would exceed the available width.
            if (m_horizontal)
            {
                if (x + item.size.w > rightEdge && x > startX)
                {
                    ++currentRow;

                    // Do not create buttons beyond the third row.
                    if (currentRow >= maxRows)
                    {
                        FRTK_CORE_APP_ASSERT(false);
                        break;
                    }

                    x = startX;
                    y += item.size.h + m_padding;
                }
            }

            std::shared_ptr<Frtk_Button> btn;
            switch (m_buttonsType)
            {
            case FRTK_LIGHT_BUTTON:
                btn = std::make_shared<Frtk_Light_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            case FRTK_SWITCH_BUTTON:
                btn = std::make_shared<Frtk_Switch_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            case FRTK_TOGGLE_BUTTON:
                btn = std::make_shared<Frtk_Toggle_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            case FRTK_CHECK_BUTTON:
                btn = std::make_shared<Frtk_Check_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            case FRTK_ROUND_BUTTON:
                btn = std::make_shared<Frtk_Round_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            case FRTK_TOGGLE_ROUND_BUTTON:
                btn = std::make_shared<Frtk_Toggle_Round_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            case FRTK_TOGGLE_LIGHT_BUTTON:
                btn = std::make_shared<Frtk_Toggle_Light_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;

            default:
                btn = std::make_shared<Frtk_ToolBar_Button>(
                    m_vg, x, y + m_padding,
                    item.size.w, item.size.h, item.lbl);
                break;
            }

            btn->name(item.name);

            if (first)
            {
                btn->value(1);
                first = false;
            }

            btn->boxType(item.boxType);
            btn->tooltips(item.tooltips);
            btn->wdgImage(item.icon);
            btn->cellStyle(FR_IMG_LEFT_TO_TEXT);
            btn->set_callback(item.callback_);

            addChild(btn);

            // Advance the position for the next button.
            if (m_horizontal)
            {
                x += item.size.w + m_padding;
            }
            else
            {
                // Vertical toolbar: retain the original one-column layout.
                y += item.size.h + m_padding;
            }
        }
    }
}