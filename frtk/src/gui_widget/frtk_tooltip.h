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

#ifndef FRTK_TOOLTIP_H
#define FRTK_TOOLTIP_H

#include <fr_core.h>
#include <frtk.h>

namespace FR::frtk_tooltip {
    constexpr double DELAY = 0.5; // seconds the mouse must stay before it shows

    struct TollTipState {
        const void* owner = nullptr;
        std::string text;
        float x = 0.0f, y = 0.0f;
        double since = 0.0;
        bool wanted = false;      // set again on every frame while hovering
    };
    inline TollTipState  state;

    // Call from a widget's draw() while the mouse is over it (window coordinates)
    inline void request(const void* owner, const std::string& text, float x, float y)
    {
        if (state.owner != owner) {
            state.owner = owner;
            state.since = glfwGetTime();
        }
        state.text = text;
        state.x = x;
        state.y = y;
        state.wanted = true;
    }

    // Call once per frame, after all windows are drawn and before nvgEndFrame
    inline void draw(NVGcontext* vg, float screenW, float screenH)
    {
        if (!state.wanted) {
            state.owner = nullptr; // mouse left: restart the delay next time
            return;
        }
        state.wanted = false;
        if (glfwGetTime() - state.since < DELAY)
            return;

        const float pad = 6.0f;
        nvgSave(vg);
        nvgResetTransform(vg);
        nvgResetScissor(vg);
        nvgFontSize(vg, 16.0f);
        nvgFontFace(vg, "sans");
        nvgFontBlur(vg, 0.0f);
        nvgTextAlign(vg, NVG_ALIGN_LEFT | NVG_ALIGN_TOP);

        float bounds[4];
        nvgTextBounds(vg, 0.0f, 0.0f, state.text.c_str(), nullptr, bounds);
        const float w = bounds[2] - bounds[0] + 2 * pad;
        const float h = bounds[3] - bounds[1] + 2 * pad;
        // Keep it on screen
        const float x = std::max(0.0f, std::min(state.x, screenW - w));
        const float y = std::max(0.0f, std::min(state.y, screenH - h));

        nvgBeginPath(vg);
        nvgRoundedRect(vg, x, y, w, h, 3.0f);
        nvgFillColor(vg, nvgRGBAf(1.0f, 1.0f, 0.75f, 1.0f)); // light yellow
        nvgFill(vg);
        nvgStrokeColor(vg, nvgRGBAf(0.0f, 0.0f, 0.0f, 0.5f));
        nvgStrokeWidth(vg, 1.0f);
        nvgStroke(vg);

        nvgFillColor(vg, nvgRGBAf(0.0f, 0.0f, 0.0f, 1.0f));
        nvgText(vg, x + pad, y + pad, state.text.c_str(), nullptr);
        nvgRestore(vg);
    }
}

#endif // FRTK_TOOLTIP_H
