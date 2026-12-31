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

#include <gui_widget/frtk_grpwidget.h>
#include <gui_widget/frtk_vwin.h>
namespace FR {
    // translate the current keystroke into up/down/left/right for navigation:
    static int navkey() {
        if (!Fr_Window::spWindow)
            return 0;

        Fr_Window* win = Fr_Window::spWindow.get();
        auto& ek = win->m_sysEvents.keyB;

        // Ctrl/Alt cancel navigation (used for shortcuts)
        if (ek.ctrlDown || ek.altDown)
            return 0;

        // Tab navigation (Shift reverses direction)
        if (ek.keyDown[GLFW_KEY_TAB]) {
            return ek.shiftDown ? GLFW_KEY_LEFT : GLFW_KEY_RIGHT;
        }

        // Arrow navigation
        if (ek.keyDown[GLFW_KEY_RIGHT]) return GLFW_KEY_RIGHT;
        if (ek.keyDown[GLFW_KEY_LEFT])  return GLFW_KEY_LEFT;
        if (ek.keyDown[GLFW_KEY_UP])    return GLFW_KEY_UP;
        if (ek.keyDown[GLFW_KEY_DOWN])  return GLFW_KEY_DOWN;

        return 0;
    }

    Frtk_GrpWidget::Frtk_GrpWidget(NVGcontext* vg, float X, float Y, float W, float H, std::string lbl, BOX_TYPE b) :
        Frtk_Widget(X, Y, W, H, lbl, b), m_childFocus(NULL), m_grabbedChild(NULL) {
        m_vg = vg;
        m_wdgType = FRTK_GROUP;
        m_font.pos.x = m_x;
        m_font.pos.y = m_y;
        m_font.size.w = m_w;
        m_font.size.h = m_h;
    }
    Frtk_GrpWidget::~Frtk_GrpWidget() {
    }

    void Frtk_GrpWidget::draw() {
        if (m_visible) {
            drawBox();
            drawLabel();
            draw_children();
            draw_focus();
        }
    }
    void Frtk_GrpWidget::draw_children() {
        nvgSave(m_vg);                          // save current transform and state
        nvgTranslate(m_vg, m_x, m_y);           // shift drawing origin to parent
        for (auto it = m_children.rbegin(); it != m_children.rend(); ++it) {
            auto& wdg = *it;
            if (wdg->visible()) {
                wdg->draw();
            }
        }
        nvgRestore(m_vg);             // restore previous transform
    }

    void Frtk_GrpWidget::redraw() {
        if (m_visible) {
            draw();
        }
    }

    void Frtk_GrpWidget::drawBox() {
        if (m_visible) {
            draw_box(m_vg, m_boxType, { {m_x, m_y}, {m_w, m_h} }, m_cornerRadius, FRTK_NORMAL_BORDER,
                glmToNVG(m_color),
                glmToNVG(m_borderColor), true);
        }
    }

    void Frtk_GrpWidget::drawBox(BOX_TYPE t, glm::vec4 c) {
        if (m_visible) {
            m_color = c;
            m_boxType = t;
            drawBox();
        }
    }
    void Frtk_GrpWidget::drawBox(BOX_TYPE t, float X, float Y, float W, float H, glm::vec4 c) {
        if (m_visible) {
            m_x = X;
            m_y = Y;
            m_w = W;
            m_h = H;
            m_boxType = t;
            m_color = c;
            drawBox();
        }
    }

    int Frtk_GrpWidget::send_event(Frtk_Widget& w, int ev) {
            return w.handle(ev);
    }
    int Frtk_GrpWidget::findIndex(const std::shared_ptr<Frtk_Widget>& w) const {
        auto it = std::find(m_children.begin(), m_children.end(), w);
        if (it != m_children.end())
            return std::distance(m_children.begin(), it);
        return -1;
    }

    int Frtk_GrpWidget::getChildrenNo() {
        return m_children.size();
    }

    std::shared_ptr<Frtk_Widget> Frtk_GrpWidget::getChildAt(size_t index) {
        if (index >= 0 && index < m_children.size()) {
            return m_children.at(index);
        }
        else return nullptr;
    }

    int Frtk_GrpWidget::remove_child_at(size_t index) {
        if (index > m_children.size())
            return -1;
        auto removed = m_children[index];
        m_children.erase(m_children.begin() + index);
        // Clear keyboardOwner if it points to the removed widget
        if (g_focusedWdgt.keyboardOwner == removed.get())
            g_focusedWdgt.keyboardOwner = nullptr;
        return 0;
    }
    const std::vector<std::shared_ptr<Frtk_Widget>>& Frtk_GrpWidget::getChildren() const {
        return m_children;
    }

    int Frtk_GrpWidget::remove_child(std::shared_ptr<Frtk_Widget>& wdg) {
        auto it = std::find(m_children.begin(), m_children.end(), wdg);
        if (it != m_children.end()) {
            m_children.erase(it);
            // Clear keyboardOwner if it points to the removed widget
            if (g_focusedWdgt.keyboardOwner == wdg.get())
                g_focusedWdgt.keyboardOwner = nullptr;
            return 0;
        }
        return -1;
    }

    void Frtk_GrpWidget::remove_all() {
        // Clear keyboardOwner if any child was the keyboardOwner
        if (!m_children.empty()) {
            // Check if keyboardOwner is still in the children list
            bool found = false;
            for (auto& child : m_children) {
                if (g_focusedWdgt.keyboardOwner == child.get()) {
                    found = true;
                    break;
                }
            }
            if (found)
                g_focusedWdgt.keyboardOwner = nullptr;
        }
        m_children.clear();
    }
    void Frtk_GrpWidget::disable()
    {
        m_active = false; 
        for (auto& wdg : m_children) {
            wdg->m_active = false;
        }
    }
    void Frtk_GrpWidget::activate()
    {
        m_active = true;
        for (auto& wdg : m_children) {
            wdg->m_active = true;
        }
    }
    void Frtk_GrpWidget::addChild(std::shared_ptr<Frtk_Widget> wdg)
    {
        wdg->parent(this);
        m_children.emplace_back(std::move(wdg));
    }

    bool Frtk_GrpWidget::restore_focus() {
        if (m_childFocus && m_childFocus->parent() == this) {
            if (m_childFocus->take_focus()) {
                return true;
            }
        }
        for (auto& wdg : m_children) {
            // Skip if widget is no longer a child of this group
            if (wdg->parent() != this)
                continue;
            if (wdg->take_focus()) return true;
        }
        return false;
    }
    bool Frtk_GrpWidget::navigate_focus(int key) {
        if (m_children.empty()) return false; // nothing to navigate
        int currentIndex = -1;
        for (size_t i = 0; i < m_children.size(); i++) {
            if (m_children[i].get() == m_childFocus) {
                currentIndex = static_cast<int>(i);
                break;
            }
        }

        int startIndex = currentIndex;

        while (true) {
            // Move index based on key
            switch (key) {
            case GLFW_KEY_RIGHT:
            case GLFW_KEY_DOWN:
                currentIndex++;
                if (currentIndex >= static_cast<int>(m_children.size()))
                    currentIndex = 0; // wrap
                break;

            case GLFW_KEY_LEFT:
            case GLFW_KEY_UP:
                currentIndex--;
                if (currentIndex < 0)
                    currentIndex = static_cast<int>(m_children.size()) - 1; // wrap
                break;

            default:
                return false; // unknown key
            }

            // Came back to start -> stop
            if (currentIndex == startIndex) return false;

            Frtk_Widget* candidate = m_children[currentIndex].get();

            // If candidate is a group, recursively navigate inside it
            if (candidate->m_wdgType == FRTK_GROUP) {
                Frtk_GrpWidget* group = static_cast<Frtk_GrpWidget*>(candidate);
                Frtk_Widget* nested = group->first_focusable_widget();
                if (nested && nested->parent() == this && nested->take_focus()) {
                    m_childFocus = nested;
                    return true;
                }
            }
            else {
                // child widget -> try to focus
                // Skip if candidate is no longer a child of this group
                if (candidate->parent() == this && candidate->take_focus()) {
                    m_childFocus = candidate;
                    return true;
                }
            }
        }

        return false;
    }
    Frtk_Widget* Frtk_GrpWidget::first_focusable_widget() {
        for (auto& child : m_children) {
            Frtk_Widget* w = child.get();

            // Skip if widget is no longer a child of this group
            if (w->parent() != this)
                continue;
            if (w->can_focus()) return w;

            if (w->m_wdgType == FRTK_GROUP) {
                Frtk_GrpWidget* group = static_cast<Frtk_GrpWidget*>(w);
                Frtk_Widget* nested = group->first_focusable_widget();
                if (nested && nested->parent() == this) return nested;
            }
        }
        return nullptr;
    }

    void Frtk_GrpWidget::lose_focus() {
        // Called when widget loses focus
        // Group keeps m_savedFocus pointing to last focused child
        if (m_parent) {
            // Only set child focus if the widget is still a valid child
            if (g_focusedWdgt.prev && g_focusedWdgt.prev->parent() == this)
                m_parent->set_child_focus(g_focusedWdgt.prev);
        }
        g_focusedWdgt.prev = g_focusedWdgt.current;
        //g_focusedWdgt.current = nullptr;
        m_has_focus = false;
        for (auto& wdg : m_children) {
            wdg->lose_focus();
        }
    }
    void Frtk_GrpWidget::parent_changed()
    {
        Frtk_Widget::parent_changed();
        for (auto& c : m_children)
            c->parent_changed();
    }

    Frtk_BaseWin* Frtk_GrpWidget::getParentWindow() {
        auto parent = m_parent;
        if (parent != nullptr) {
            while (parent->parent())
                parent = parent->parent();
            return (Frtk_BaseWin*)parent;
        }
        return nullptr;
    }

    Frtk_Widget* Frtk_GrpWidget::focusedChild()
    {
        return m_childFocus;
    }

    bool Frtk_GrpWidget::set_child_focus(Frtk_Widget* w) {
        m_childFocus = w;
        return true;
    }
    void Frtk_GrpWidget::clearFocusAll()
    {
        focus(false);
        for (auto& child : m_children) {
            if (child->hasChildren()) {
                child->clearFocusAll();
            }else
            {
              child->m_has_focus=false;
            }
        }
    }

    bool Frtk_GrpWidget::hasChildren()
    {
        return (m_children.size() > 0);
    }


    dimPos_float_t Frtk_GrpWidget::mainGui() const {
        return { m_x, m_y + FRTK_WINDOWS_TITLE_HEIGHT };
    }

    Frtk_Widget* Frtk_GrpWidget::getTopMouseOverChild()
    {
        for (auto it = m_children.rbegin(); it != m_children.rend(); ++it) {
            Frtk_Widget* w = it->get();
            if (!w->visible() || !w->active() || !w->isMouse_inside())
                continue;
            if (auto* grp = dynamic_cast<Frtk_GrpWidget*>(w)) {
                if (Frtk_Widget* deep = grp->getTopMouseOverChild())
                    return deep;
            }
            return w;
        }
        return nullptr;
    }
    //Return = 1 Event consumed
    //Return = 0 or -1 Event should continue to be delivered to other widgets
    //Return = 1 Event consumed
    //Return = 0 or -1 Event should continue to be delivered to other widgets
    int Frtk_GrpWidget::handle(int ev)
    {
        // Focus events
        if (ev == FR_FOCUS) {
            // Try restoring last focused child
            if (m_childFocus && m_childFocus->take_focus())
                return 1;
            switch (navkey()) {
            case GLFW_KEY_LEFT:
            case GLFW_KEY_UP:
                for (auto it = m_children.rbegin(); it != m_children.rend(); ++it) {
                    auto& w = *it;
                    // Skip if widget is no longer a child of this group
                    if (w->parent() != this)
                        continue;
                    if (w->take_focus()) return 1;
                }
                break;

            case GLFW_KEY_RIGHT:
            case GLFW_KEY_DOWN:
            default:
                for (auto& w : m_children) {
                    // Skip if widget is no longer a child of this group
                    if (w->parent() != this)
                        continue;
                    if (w->take_focus()) return 1;
                }
                break;
            }
            return 0;
        }

        if (ev == FR_UNFOCUS) {
            if (m_childFocus && m_childFocus->parent() == this)
                m_childFocus->handle(FR_UNFOCUS);
            m_childFocus = nullptr;
            return 0;
        }

        if (ev == FR_KEYBOARD) {
            if (m_childFocus &&
                m_childFocus->active() &&
                m_childFocus->visible() &&
                m_childFocus->parent() == this)
            {
                if (m_childFocus->handle(FR_KEYBOARD))
                    return 1;
            }

            if (navigate_focus(navkey()))
                return 1;

            return 0;
        }

        if (!(m_active && m_visible))
            return 0;

        if (m_grabbedChild) {
            if (m_grabbedChild->visible() && m_grabbedChild->active())
                return m_grabbedChild->handle(ev);
            //m_grabbedChild = nullptr;
        }

        if (ev == FR_ENTER || ev == FR_MOUSE_MOVE) {
            // Find top-most active child (reverse order = topmost first)
            Frtk_Widget* actWdg = getTopMouseOverChild();
            if (actWdg != nullptr) {
                for (auto& w : m_children) {
                    if (!w->visible()) 
                        continue;

                    Frtk_Widget* newWdg = actWdg;
                    Frtk_Widget* oldWdg = g_focusedWdgt.g_underMouse;
                    if (newWdg != oldWdg) {
                        if (oldWdg && oldWdg->parent() == this) {
                            oldWdg->clear_BelowMouse();
                            send_event(*oldWdg, FR_LEAVE);
                        }
                        g_focusedWdgt.g_underMouse = newWdg;
                        if (newWdg && newWdg->parent() == this) {
                            newWdg->set_BelowMouse();
                            send_event(*newWdg, FR_ENTER);
                        }
                    }
                }
            }
        }
    

    for (auto it = m_children.rbegin(); it != m_children.rend(); ++it) {
        auto& w = *it;

        // Skip if widget is no longer a child of this group
        if (w->parent() != this)
            continue;
        if (!w->visible() || !w->active())
            continue;
        bool test_drag = (ev == FR_LEFT_DRAG_MOVE ||
            ev == FR_MIDDLE_DRAG_MOVE ||
            ev == FR_RIGHT_DRAG_MOVE ||
            ev == FR_LEFT_DRAG_PUSH ||
            ev == FR_MIDDLE_DRAG_PUSH ||
            ev == FR_RIGHT_DRAG_PUSH ||
            ev == FR_LEFT_DRAG_RELEASE ||
            ev == FR_MIDDLE_DRAG_RELEASE ||
            ev == FR_RIGHT_DRAG_RELEASE);
        if (w->isMouse_inside() || test_drag) {
            if (w->handle(ev))
                return 1;
        }
    }
    return 0;
}

bool Frtk_GrpWidget::take_focus() {
    m_has_focus = true;
    Frtk_Widget* first = first_focusable_widget();
    if (!first) return false;

    return first->take_focus();
}

void Frtk_GrpWidget::hide()
{
    if (!m_visible)
        return;  
    m_has_focus = false;
    for (auto wdg : m_children)
        wdg->hide();
}

void Frtk_GrpWidget::show()
{
    if (m_visible) 
        return;  
    m_has_focus = true;
    for (auto wdg : m_children)
        wdg->show();
}
}