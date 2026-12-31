#include <frtk.h>
#include <fr_core.h>
#include <fr_constants.h>
#include <fr_window.h>
#include <gui_widget/frtk_window.h>
#include <gui_widget/frtk_listbox.h>
#include <algorithm>

namespace FR {
    static const float PADDING = 3.0f;    // space between the border and the rows
    static const float BAR_WIDTH = 10.0f; // scrollbar width

    Frtk_ListBox::Frtk_ListBox(NVGcontext* vg, float x, float y, float w, float h, std::string label,
                               FRTK_LISTBOX_TYPE type, BOX_TYPE b)
        : Frtk_Box(vg, x, y, w, h, label, b),
        m_type(type),
        m_rowHeight(22.0f),
        m_scroll(0.0f),
        m_current(-1),
        m_anchor(-1),
        m_hovered(-1),
        m_thumbDrag(false),
        m_grabOffset(0.0f)
    {
        FRTK_CORE_APP_ASSERT(vg != NULL);
        m_color = glm::vec4(FR_WHITE);
        m_cantake_focus = true;
    }

    void Frtk_ListBox::listType(FRTK_LISTBOX_TYPE type)
    {
        m_type = type;
        if (type == FRTK_LISTBOX_TYPE::SINGLE) {
            int keep = getSelectedIndex();
            setSelected(-1);
            setSelected(keep);
        }
    }

    FRTK_LISTBOX_TYPE Frtk_ListBox::listType() const { return m_type; }

    void Frtk_ListBox::setOptions(const std::vector<ListboxComboBoxOption_t>& options)
    {
        clear();
        for (const auto& o : options)
            addItem(o);
        setSelected(0);
    }

    int Frtk_ListBox::loadIcon(const std::string& path)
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

    void Frtk_ListBox::addItem(const ListboxComboBoxOption_t& item, int index)
    {
        if (index < 0 || index > itemCount())
            index = itemCount();
        m_items.insert(m_items.begin() + index, Item{ item.label, item.value, false, loadIcon(item.iconPath) });
        if (m_current >= index) m_current++;
        if (m_anchor >= index) m_anchor++;
        m_hovered = -1;
    }

    bool Frtk_ListBox::removeItem(int index)
    {
        if (!valid(index))
            return false;
        m_items.erase(m_items.begin() + index);
        if (m_current == index) m_current = -1;
        else if (m_current > index) m_current--;
        if (m_anchor == index) m_anchor = -1;
        else if (m_anchor > index) m_anchor--;
        m_hovered = -1;
        clampScroll();
        return true;
    }

    void Frtk_ListBox::removeSelected()
    {
        // Backwards, so the remaining indices stay valid
        for (int i = itemCount() - 1; i >= 0; i--)
            if (m_items[i].selected)
                removeItem(i);
    }

    void Frtk_ListBox::clear()
    {
        m_items.clear();
        for (const auto& icon : m_icons)
            if (icon.second != 0)
                nvgDeleteImage(m_vg, icon.second);
        m_icons.clear();
        m_current = m_anchor = m_hovered = -1;
        m_scroll = 0.0f;
        m_thumbDrag = false;
    }

    int Frtk_ListBox::itemCount() const { return static_cast<int>(m_items.size()); }

    bool Frtk_ListBox::valid(int index) const { return index >= 0 && index < itemCount(); }

    void Frtk_ListBox::setSelected(int index, bool selected)
    {
        if (index == -1) {
            for (auto& item : m_items) item.selected = false;
            m_current = m_anchor = -1;
            return;
        }
        if (!valid(index))
            return;
        if (selected && m_type == FRTK_LISTBOX_TYPE::SINGLE)
            for (auto& item : m_items) item.selected = false;
        m_items[index].selected = selected;
        if (selected) {
            m_current = m_anchor = index;
            ensureVisible(index);
        }
    }

    bool Frtk_ListBox::isSelected(int index) const
    {
        return valid(index) && m_items[index].selected;
    }

    std::vector<int> Frtk_ListBox::getSelectedIndices() const
    {
        std::vector<int> result;
        for (int i = 0; i < itemCount(); i++)
            if (m_items[i].selected)
                result.push_back(i);
        return result;
    }

    int Frtk_ListBox::getSelectedIndex() const
    {
        if (isSelected(m_current))
            return m_current;
        for (int i = 0; i < itemCount(); i++)
            if (m_items[i].selected)
                return i;
        return -1;
    }

    float Frtk_ListBox::getValue() const
    {
        int i = getSelectedIndex();
        return i < 0 ? 0.0f : m_items[i].value;
    }

    const std::string& Frtk_ListBox::getSelectedLabel() const
    {
        static const std::string empty;
        int i = getSelectedIndex();
        return i < 0 ? empty : m_items[i].label;
    }

    void Frtk_ListBox::rowHeight(float h)
    {
        if (h > 0.0f) {
            m_rowHeight = h;
            clampScroll();
        }
    }

    float Frtk_ListBox::viewHeight() const { return m_h - 2 * PADDING; }

    float Frtk_ListBox::maxScroll() const
    {
        return std::max(0.0f, itemCount() * m_rowHeight - viewHeight());
    }

    float Frtk_ListBox::thumbHeight() const
    {
        float view = viewHeight();
        return std::min(view, std::max(16.0f, view * view / (view + maxScroll())));
    }

    float Frtk_ListBox::thumbTop() const
    {
        float range = maxScroll();
        return range > 0.0f ? (viewHeight() - thumbHeight()) * (m_scroll / range) : 0.0f;
    }

    float Frtk_ListBox::localMouseY() const
    {
        return static_cast<float>(m_mainWindow->m_sysEvents.mouse.activeY) - absY() - PADDING;
    }

    void Frtk_ListBox::clampScroll()
    {
        m_scroll = std::min(std::max(m_scroll, 0.0f), maxScroll());
    }

    void Frtk_ListBox::ensureVisible(int index)
    {
        float top = index * m_rowHeight;
        if (top < m_scroll)
            m_scroll = top;
        else if (top + m_rowHeight > m_scroll + viewHeight())
            m_scroll = top + m_rowHeight - viewHeight();
        clampScroll();
    }

    int Frtk_ListBox::rowAtMouse() const
    {
        if (!isMouse_inside())
            return -1;
        float y = localMouseY();
        if (y < 0.0f || y >= viewHeight())
            return -1;
        int row = static_cast<int>((y + m_scroll) / m_rowHeight);
        return valid(row) ? row : -1;
    }

    // Called every frame, so the drag keeps working outside the widget
    void Frtk_ListBox::dragThumb()
    {
        if (!m_thumbDrag)
            return;
        if (!m_active || !m_mainWindow->m_sysEvents.mouse.L_Down) {
            m_thumbDrag = false;
            return;
        }
        float travel = viewHeight() - thumbHeight();
        if (travel > 0.0f)
            m_scroll = (localMouseY() - m_grabOffset) / travel * maxScroll();
        clampScroll();
    }

    void Frtk_ListBox::selectByUser(int index, bool ctrl, bool shift)
    {
        if (!valid(index))
            return;
        const std::vector<int> before = getSelectedIndices();

        if (m_type == FRTK_LISTBOX_TYPE::SINGLE) {
            setSelected(index);
        }
        else if (shift) {
            int from = valid(m_anchor) ? m_anchor : index;
            for (int i = 0; i < itemCount(); i++) {
                bool inRange = i >= std::min(from, index) && i <= std::max(from, index);
                m_items[i].selected = inRange || (ctrl && m_items[i].selected);
            }
            m_anchor = from;
            m_current = index;
        }
        else if (ctrl) {
            m_items[index].selected = !m_items[index].selected;
            m_current = m_anchor = index;
        }
        else {
            setSelected(-1);
            setSelected(index);
        }

        ensureVisible(index);
        if (before != getSelectedIndices())
            do_callback(); // keep last: the callback may change the list
    }

    void Frtk_ListBox::set_click_callback(std::function<void(int)> cb)
    {
        m_clickCallback = std::move(cb);
    }

    void Frtk_ListBox::draw()
    {
        if (!m_visible)
            return;
        dragThumb();

        draw_box(m_vg, m_boxType, { { m_x, m_y },{ m_w, m_h } }, 0.0f, FRTK_THICK_BORDER,
                 glmToNVG(m_active ? m_color : disabled_color()),
                 glmToNVG(m_borderColor), false);

        nvgSave(m_vg);
        nvgIntersectScissor(m_vg, m_x + PADDING, m_y + PADDING, m_w - 2 * PADDING, viewHeight());
        nvgFontSize(m_vg, m_font.fontSize);
        nvgFontFace(m_vg, m_font.fName.c_str());
        nvgTextAlign(m_vg, NVG_ALIGN_LEFT | NVG_ALIGN_MIDDLE);

        const float rowW = m_w - 2 * PADDING - (maxScroll() > 0.0f ? BAR_WIDTH : 0.0f);
        // If any item has an icon, indent all labels so they line up
        const float iconSize = m_rowHeight - 4.0f;
        const bool hasIcons = std::any_of(m_items.begin(), m_items.end(),
                                          [](const Item& item) { return item.icon != 0; });
        const float textX = m_x + PADDING + 5.0f + (hasIcons ? iconSize + 5.0f : 0.0f);

        for (int i = 0; i < itemCount(); i++) {
            float rowY = m_y + PADDING + i * m_rowHeight - m_scroll;
            if (rowY + m_rowHeight < m_y || rowY > m_y + m_h)
                continue; // outside the view

            if (m_items[i].selected || i == m_hovered) {
                nvgBeginPath(m_vg);
                nvgRect(m_vg, m_x + PADDING, rowY, rowW, m_rowHeight);
                nvgFillColor(m_vg, m_items[i].selected ? nvgRGBAf(0.0f, 0.45f, 0.85f, 1.0f)
                             : nvgRGBAf(0.0f, 0.45f, 0.85f, 0.15f));
                nvgFill(m_vg);
            }

            if (m_items[i].icon != 0) {
                float iconX = m_x + PADDING + 3.0f;
                float iconY = rowY + 2.0f;
                NVGpaint paint = nvgImagePattern(m_vg, iconX, iconY, iconSize, iconSize, 0.0f,
                                                 m_items[i].icon, m_active ? 1.0f : 0.5f);
                nvgBeginPath(m_vg);
                nvgRect(m_vg, iconX, iconY, iconSize, iconSize);
                nvgFillPaint(m_vg, paint);
                nvgFill(m_vg);
            }

            float grey = m_items[i].selected ? 1.0f : 0.0f;
            nvgFillColor(m_vg, nvgRGBAf(grey, grey, grey, m_active ? 1.0f : 0.5f));
            nvgText(m_vg, textX, rowY + m_rowHeight * 0.5f, m_items[i].label.c_str(), nullptr);
        }

        // Scrollbar
        if (maxScroll() > 0.0f) {
            float barX = m_x + m_w - PADDING - BAR_WIDTH;
            nvgBeginPath(m_vg);
            nvgRect(m_vg, barX, m_y + PADDING, BAR_WIDTH, viewHeight());
            nvgFillColor(m_vg, nvgRGBAf(0.0f, 0.0f, 0.0f, 0.08f));
            nvgFill(m_vg);

            nvgBeginPath(m_vg);
            nvgRoundedRect(m_vg, barX + 1.0f, m_y + PADDING + thumbTop(), BAR_WIDTH - 2.0f, thumbHeight(), 3.0f);
            nvgFillColor(m_vg, nvgRGBAf(0.0f, 0.0f, 0.0f, m_thumbDrag ? 0.6f : 0.35f));
            nvgFill(m_vg);
        }
        nvgRestore(m_vg);

        draw_focus();
        draw_tooltips();

        // Label above the box, left aligned
        if (!m_label.empty()) {
            nvgFontSize(m_vg, m_font.fontSize);
            nvgFontFace(m_vg, m_font.fName.c_str());
            nvgTextAlign(m_vg, NVG_ALIGN_LEFT | NVG_ALIGN_BOTTOM);
            nvgFillColor(m_vg, nvgRGBAf(0.0f, 0.0f, 0.0f, m_active ? 1.0f : 0.5f));
            nvgText(m_vg, m_x, m_y - 2.0f, m_label.c_str(), nullptr);
        }
    }

    int Frtk_ListBox::handle(int e)
    {
        if (!m_active || !m_visible)
            return 0;

        const auto& mouse = m_mainWindow->m_sysEvents.mouse;

        switch (e) {
        case FR_ENTER:
        case FR_MOUSE_MOVE:
            m_hovered = m_thumbDrag ? -1 : rowAtMouse();
            return 0;

        case FR_LEAVE:
            m_hovered = -1;
            return 0;

        case FR_LEFT_PUSH: {
            take_focus();
            float localX = static_cast<float>(mouse.activeX) - absX();
            if (maxScroll() > 0.0f && localX >= m_w - PADDING - BAR_WIDTH) {
                float y = localMouseY();
                if (y >= thumbTop() && y <= thumbTop() + thumbHeight()) {
                    m_thumbDrag = true;
                    m_grabOffset = y - thumbTop();
                }
                else { // click on the track: one page up or down
                    m_scroll += (y < thumbTop()) ? -viewHeight() : viewHeight();
                    clampScroll();
                }
                return 1;
            }
            // Modifiers as they were at the moment of the click
            int row = rowAtMouse();
            selectByUser(row, (mouse.lastMod & GLFW_MOD_CONTROL) != 0,
                         (mouse.lastMod & GLFW_MOD_SHIFT) != 0);
            if (row >= 0 && m_clickCallback)
                m_clickCallback(row);
            return 1;
        }

        case FR_LEFT_RELEASE:
            m_thumbDrag = false;
            return 1;

        case FR_SCROLL:
            m_scroll -= static_cast<float>(mouse.scrollY) * m_rowHeight;
            clampScroll();
            m_hovered = rowAtMouse();
            return 1;

        case FR_KEYBOARD: {
            if (m_items.empty())
                return 0;
            const auto& keys = m_mainWindow->m_sysEvents.keyB;
            bool ctrl = (keys.lastMod & GLFW_MOD_CONTROL) != 0;
            bool shift = (keys.lastMod & GLFW_MOD_SHIFT) != 0;
            int last = itemCount() - 1;
            int target;

            switch (keys.lastKey) {
            case GLFW_KEY_UP:   target = std::max(m_current - 1, 0);    break;
            case GLFW_KEY_DOWN: target = std::min(m_current + 1, last); break;
            case GLFW_KEY_HOME: target = 0;                             break;
            case GLFW_KEY_END:  target = last;                          break;
            case GLFW_KEY_A:
                if (ctrl && m_type == FRTK_LISTBOX_TYPE::MULTIPLE) {
                    bool changed = static_cast<int>(getSelectedIndices().size()) != itemCount();
                    for (auto& item : m_items) item.selected = true;
                    if (changed) do_callback();
                    return 1;
                }
                return 0;
            default:
                return 0;
            }
            selectByUser(target, false, shift);
            return 1;
        }
        }
        return 0;
    }
}