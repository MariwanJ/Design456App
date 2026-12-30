

#ifndef FRTK_LISTBOX_H
#define FRTK_LISTBOX_H

#include <frtk.h>
#include <fr_core.h>
#include <gui_widget/frtk_box.h>
#include <gui_widget/frtk_draw.h>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace FR {

    enum class FRTK_LISTBOX_TYPE {
        SINGLE,   // one item at a time
        MULTIPLE  // Ctrl+click toggles, Shift+click selects a range
    };

    // Always-visible scrollable list.
    // Mouse: click selects, wheel or scrollbar scrolls.
    // Keyboard: Up/Down/Home/End (Shift extends), Ctrl+A selects all.
    // The callback fires only when the user changes the selection.
    class FRTK_API Frtk_ListBox : public Frtk_Box {
    public:
        Frtk_ListBox(NVGcontext* vg, float x, float y, float w, float h, std::string label = "",
                     FRTK_LISTBOX_TYPE type = FRTK_LISTBOX_TYPE::SINGLE, BOX_TYPE b = FRTK_DOWN_BOX);

        void listType(FRTK_LISTBOX_TYPE type);
        FRTK_LISTBOX_TYPE listType() const;

        // Items. None of these fire the callback.
        void setOptions(const std::vector<ListboxComboBoxOption_t>& options);
        void addItem(const ListboxComboBoxOption_t& item, int index = -1); // -1 = at the end
        bool removeItem(int index);
        void removeSelected();
        void clear();
        int itemCount() const;

        // Selection. Setting it does not fire the callback.
        void setSelected(int index, bool selected = true); // -1 clears the selection
        bool isSelected(int index) const;
        std::vector<int> getSelectedIndices() const;

        // The item last clicked if selected, else the first selected one
        int getSelectedIndex() const;              // -1 if none
        float getValue() const;                    // 0 if none
        const std::string& getSelectedLabel() const; // empty if none

        void rowHeight(float h);

        // Called on every click on a row, also if that row was already selected
        void set_click_callback(std::function<void(int)> cb);

    protected:
        virtual void draw() override;
        virtual int handle(int e) override;

    private:
        struct Item {
            std::string label;
            float value;
            bool selected;
            int icon;                 // NanoVG image, 0 = no icon
        };

        int loadIcon(const std::string& path);

        bool valid(int index) const;
        float viewHeight() const;
        float maxScroll() const;
        float thumbHeight() const;
        float thumbTop() const;           // relative to the top of the view
        float localMouseY() const;        // relative to the top of the view
        int rowAtMouse() const;           // -1 if not over a row
        void clampScroll();
        void ensureVisible(int index);
        void dragThumb();
        void selectByUser(int index, bool ctrl, bool shift);

        std::vector<Item> m_items;
        std::function<void(int)> m_clickCallback;
        std::map<std::string, int> m_icons; // path -> image, so each file loads once
        FRTK_LISTBOX_TYPE m_type;
        float m_rowHeight;
        float m_scroll;                   // pixels scrolled from the top
        int m_current;                    // item last clicked or moved to
        int m_anchor;                     // start of a Shift range
        int m_hovered;
        bool m_thumbDrag;
        float m_grabOffset;               // where the thumb was grabbed
    };
}

#endif // FRTK_LISTBOX_H
