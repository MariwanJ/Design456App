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
#include <frtk.h>
#include <gui_widget/frtk_widget.h>
#include <gui_widget/frtk_vwin.h>
#include <fr_window.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>
#include <gui_widget/frtk_tooltip.h>

namespace FR {
    //Default callback function.Replace with your custom callback.Arguments are possible.
    static void default_callback(Frtk_Widget& w) {
        (void)w;
        FRTK_CORE_INFO("Default callback: replace this with your custom callback");
    }

    //Keep track of last object got focus. This can be the same as group focus or different as each group can have 1 focused widget
    global_focus_tracker_t g_focusedWdgt = { 0 };

    Fr_Window* Frtk_Widget::m_mainWindow = nullptr;
    Frtk_Widget::Frtk_Widget(float X, float Y, float W, float H, std::string label, BOX_TYPE b) :m_x(X), m_y(Y), m_w(W), m_h(H),
        m_label(label), m_wdgType(FRTK_WIDGET), m_boxType(b), m_has_focus(false), m_cornerRadius(0.0f), m_tooltips(""),
        m_Image(nullptr), m_cellStyle(FR_IMG_LEFT_TO_TEXT), m_linkToMainWindow(nullptr),
        m_visible(true), m_dragging(false), m_active(true),
        m_cantake_focus(true), m_vg(NULL), m_linkTofrtkWindow(nullptr),
        m_borderColor(glm::vec4(FR_DARKSLATEGREY)), m_borderWidth(FRTK_NORMAL_BORDER),
        m_callback(default_callback),
        m_color(glm::vec4(FR_GAINSBORO)), m_bkg_color(FR_SILVER) {
        if (!m_mainWindow) {
            m_mainWindow = FR::Fr_Window::getFr_Window().get();
        }
        m_font.blur = 2.0;
        m_font.fName = "sans";
        m_font.fontSize = FRTK_TOOLBAR_BUTTON_FONT_SIZE;
        m_font.forgColor = nvgRGBAf(FR_BLACK);
        m_font.lblAlign = NVG_ALIGN_MIDDLE_LEFT;
        m_font.txtAlign = NVG_ALIGN_MIDDLE_LEFT;

        m_font.pos.x = m_x + m_font.fontSize * 0.4f;
        m_font.pos.y = m_y + m_font.fontSize * 0.4f;
        m_font.size.w = m_w;
        m_font.size.h = m_h;
        m_font.realPos = m_font.pos; // initial, we should calculate this depending on alignments
        m_font.Rotate = 0.0f;
        m_font.shadowCol = nvgRGBAf(0.0f, 0.0f, 0.0f, 0.38f);
        m_font.shadowOffs = { 0.5f,0.5f };
        //I think we should have this always. we replace it when we want but we should initialize it
        m_Image = std::make_shared< iconImageSize_t>();

        m_Image->opacity = 1.0;
        m_color_diabled = disabled_color();
    }
    Frtk_Widget* Frtk_Widget::parent() {
        return m_parent;
    }

    font_t Frtk_Widget::fontData() const
    {
        return m_font;
    }

    float Frtk_Widget::absX() const {
        float result = m_parent ? m_parent->absX() + m_x : m_x;
        return result;
    }

    float Frtk_Widget::absY() const {
        float result= m_parent ? m_parent->absY() + m_y : m_y;
        return result;
    }

    void Frtk_Widget::parent(Frtk_Widget* parent) {
        if (parent)
            m_parent = parent;
        parent_changed();
    }

    void Frtk_Widget::draw() {
        throw NotImplementedException();  // this method should be implemented by subclassing the widget
    }

    void Frtk_Widget::redraw() {
        draw();
        if (m_IconTexture != 0)
            drawImage();//Dimensions are already calculated using style
        drawLabel();
        draw_focus();
    }

    int Frtk_Widget::handle(int ev) {
        (void)ev;
        throw NotImplementedException();  // this method should be implemented by subclassing the widget
    }

    //The bool value is to skip using the header part of the windows if it is true (i.e. windows)
    bool Frtk_Widget::isMouse_inside() const
    {
        const auto& mouse = m_mainWindow->m_sysEvents.mouse; // content-space mouse

        float ax = absX();
        float ay = 0.0f;
        ay = absY();
        bool result;
        result = mouse.activeX >= ax && mouse.activeX <= ax + m_w &&
            mouse.activeY >= ay && mouse.activeY <= ay + m_h;
        return result;
    }

    void Frtk_Widget::label(const std::string& lbl) {
        m_label = lbl;
    }
    const std::string& Frtk_Widget::label() const {
        return m_label;
    }
    void Frtk_Widget::drawBox() {
        throw NotImplementedException();  // this method should be implemented by subclassing the widget
    }
    void Frtk_Widget::drawBox(BOX_TYPE t, float X, float Y, float W, float H, glm::vec4 c) {
        (void)t; (void)X; (void)Y; (void)W; (void)H; (void)c;
        throw NotImplementedException();  // this method should be implemented by subclassing the widget
    }
    void Frtk_Widget::drawBox(BOX_TYPE t, glm::vec4 c) {
        (void)t; (void)c;
        throw NotImplementedException();  // this method should be implemented by subclassing the widget
    }

    bool Frtk_Widget::can_focus() const {
        return (m_visible && m_active && m_cantake_focus);
    }
    bool Frtk_Widget::has_focus(void) {
        return m_has_focus;
    }
    void Frtk_Widget::focus(bool val) {
        m_has_focus = val;
    }

    void Frtk_Widget::lose_focus() {
        // Called when widget loses focus
        // Group keeps m_savedFocus pointing to last focused child
        if (m_parent) {
            // Only set child focus if the widget is still a valid child
            if (g_focusedWdgt.prev && g_focusedWdgt.prev->parent() == this)
                m_parent->set_child_focus(g_focusedWdgt.prev);
        }

        g_focusedWdgt.prev = g_focusedWdgt.current;
       // g_focusedWdgt.current = nullptr;
        m_has_focus = false;
    }

    bool Frtk_Widget::take_focus() {
        if (!can_focus())
            return false;

        if (g_focusedWdgt.current == this)
            return true;

        // Clear previous focus
        if (g_focusedWdgt.current && g_focusedWdgt.current->parent() != nullptr) {
            g_focusedWdgt.current->lose_focus();
        }
        g_focusedWdgt.prev = g_focusedWdgt.current;
        g_focusedWdgt.current = this;
        m_has_focus = true;

        // Clear keyboardOwner if it points to an invalid widget
        if (g_focusedWdgt.keyboardOwner && g_focusedWdgt.keyboardOwner->parent() == nullptr)
            g_focusedWdgt.keyboardOwner = nullptr;

        if (m_parent && m_parent->m_wdgType == FRTK_GROUP)
            m_parent->set_child_focus(this);

        return true;
    }

    void Frtk_Widget::draw_focus() {
        if (!m_has_focus)
            return;
        nvgBeginPath(m_vg);
        nvgRect(m_vg, m_x, m_y, m_w, m_h);
        nvgStrokeColor(m_vg, nvgRGBAf(0, 0.501f, 1.0f, FRTK_FOCUS_OPACITY_VALUE)); // Blue focus outline
        nvgStrokeWidth(m_vg, 2.0f);
        nvgStroke(m_vg);
    }
    void Frtk_Widget::draw_focus(BOX_TYPE t, float X, float Y, float W, float H) {
        if (!m_has_focus)
            return;

        draw_box(m_vg, t, { {X,Y},{W,H} }, m_cornerRadius, FRTK_NORMAL_BORDER,
            nvgRGBAf(0, 0.501f, 1.0f, 1.0f),
            nvgRGBAf(m_bkg_color.r, m_bkg_color.g, m_bkg_color.b, m_bkg_color.a), true);

        nvgBeginPath(m_vg);
        nvgRect(m_vg, X, Y, W, H);
        nvgStrokeColor(m_vg, nvgRGBAf(0, 0.501f, 1.0f, FRTK_FOCUS_OPACITY_VALUE)); // Blue focus outline
        nvgStrokeWidth(m_vg, 2.0f);
        nvgStroke(m_vg);
    }
    void Frtk_Widget::draw_focus(BOX_TYPE t, float X, float Y, float W, float H, glm::vec4 bkg) {
        if (!m_has_focus)
            return;
        draw_box(m_vg, t, { {X,Y},{W,H} }, m_cornerRadius, FRTK_NORMAL_BORDER,
            nvgRGBAf(0, 0.501f, 1.0f, 1.0f),
            nvgRGBAf(bkg.r, bkg.g, bkg.b, bkg.a), true);
    }
    void Frtk_Widget::drawLabel() {
        if (m_linkTofrtkWindow)
            drawTextInBox(m_vg, m_label, m_font, true, m_linkTofrtkWindow->getFontData());
    }
    void Frtk_Widget::drawLabel(float X, float Y, float W, float H, float rotateAngle) {
        m_font.pos.x = X + m_font.fontSize * 0.4f;
        m_font.pos.y = Y + m_font.fontSize * 0.4f;
        m_font.size.w = W;
        m_font.size.h = H;
        m_font.Rotate = rotateAngle;
        if (m_linkTofrtkWindow)
            drawTextInBox(m_vg, m_label, m_font, true, m_linkTofrtkWindow->getFontData());
    }
    void Frtk_Widget::draw_tooltips()
    {


    }
    bool Frtk_Widget::hasChildren() {
        //You must override this if your widget is a group widget
        return false;
    }
    void Frtk_Widget::clearFocusAll() {
        //Only group widget should create this, neither be called for normal widgets
        m_has_focus = false;
        return;
    }
    void Frtk_Widget::rotateLabel(float angle)
    {
        m_font.Rotate = angle;
    }
    float Frtk_Widget::lblRotateAngle()  const {
        return m_font.Rotate;
    }

    void Frtk_Widget::boxType(BOX_TYPE nType)
    {
        m_boxType = nType;
    }

    int Frtk_Widget::cellStyle() const
    {
        return m_cellStyle;
    }

    void Frtk_Widget::cellStyle(FRTK_PICTXT_STYLE value)
    {
        m_cellStyle = value;
        applyStyle();
    }

    void Frtk_Widget::applyStyle() {
        throw NotImplementedException();
    }

    BOX_TYPE Frtk_Widget::boxtype() const {
        return m_boxType;
    }
    void Frtk_Widget::color(uint8_t R, uint8_t G, uint8_t B, uint8_t A) {
        m_color = glm::vec4(float(R) / 255.0f, float(G) / 255.0f, float(B) / 255.0f, float(A) / 255.0f);
        m_color_diabled = disabled_color();
    }
    void Frtk_Widget::color(float R, float G, float B, float A) {
        m_color = glm::vec4(R, G, B, A);
        m_color_diabled = disabled_color();
    }
    void Frtk_Widget::color(glm::vec4 col) {
        m_color = col;
        m_color_diabled = disabled_color();
    }

    glm::vec4 Frtk_Widget::color(void) const
    {
        return m_color;
    }

    void Frtk_Widget::opacity(float A) {
        m_color.z = A;
    }
    void Frtk_Widget::opacity(uint8_t A) {
        m_color.z = float(A) / 255.0f;
    }

    float Frtk_Widget::opacity() const
    {
        return m_color.z;
    }

    void Frtk_Widget::bkg_color(uint8_t R, uint8_t G, uint8_t B, uint8_t A) {
        m_bkg_color = glm::vec4(float(R) / 255.0f, float(G) / 255.0f, float(B) / 255.0f, float(A) / 255.0f);
        m_color_diabled = disabled_color();
    }
    void Frtk_Widget::bkg_color(float R, float G, float B, float A) {
        m_bkg_color = glm::vec4(R, G, B, A);
        m_color_diabled = disabled_color();
    }
    void Frtk_Widget::bkg_color(glm::vec4 col) {
        m_bkg_color = col;
        m_color_diabled = disabled_color();
    }

    void Frtk_Widget::bkg_opacity(float A) {
        m_bkg_color.w = A;
    }
    void Frtk_Widget::bkg_opacity(uint8_t A) {
        m_bkg_color.w = float(A) / 255.0f;
    }

    float Frtk_Widget::bkg_opacity(void) const
    {
        return m_bkg_color.w;
    }

    void Frtk_Widget::x(float X) {
        m_x = X;
    }
    void Frtk_Widget::y(float Y) {
        m_y = Y;
    }
    void Frtk_Widget::w(float W) {
        m_w = W;
    }
    void Frtk_Widget::h(float H) {
        m_h = H;
    }
    float Frtk_Widget::x() const {
        return m_x;
    }
    float Frtk_Widget::y() const {
        return m_y;
    }
    float Frtk_Widget::w() const {
        return m_w;
    }
    float Frtk_Widget::h() const {
        return m_h;
    }
    void Frtk_Widget::resize(float X, float Y, float W, float H) {

        m_x = X;
        m_y = Y;
        m_w = W;
        m_h = H;

        m_font.pos.x = X;
        m_font.pos.y = Y;
        m_font.size.w = W;
        m_font.size.h = H;

        if (!m_Image)
        {
            m_Image = std::make_shared< iconImageSize_t>();
            m_Image = { 0 };
        }

        m_Image->dim.pos.x = X;
        m_Image->dim.pos.y = Y;
        m_Image->dim.size.w = W;
        m_Image->dim.size.h = H;
    }
    void Frtk_Widget::position(float X, float Y) {
        resize(X, Y, m_w, m_h);
    }
    void Frtk_Widget::size(float W, float H) {
        resize(m_x, m_y, W, H);
    }

    int Frtk_Widget::lblAlign() {
        return m_font.lblAlign;
    }
    int Frtk_Widget::txtAlign() {
        return m_font.txtAlign;
    }

    void Frtk_Widget::txtAlign(int ALIGN) {
        m_font.txtAlign = ALIGN;
    }
    void Frtk_Widget::lblAlign(int ALIGN) {
        m_font.lblAlign = ALIGN;
    }

    bool Frtk_Widget::active(void) const {
        return m_active;
    }

    void Frtk_Widget::disable(void) {
        m_active = false;
    }

    void Frtk_Widget::activate(void) {
        m_active = true;
    }

    int Frtk_Widget::wdgImage(const std::string path, std::optional<glm::vec4> tint)
    {
        if (path.empty())
            return -1;

        int w = 0, h = 0;

        unsigned char* data = stbi_load(path.c_str(), &w, &h, nullptr, 4);
        if (!data)
            return -1;

        // Apply tint ONCE if provided
        if (tint)
        {
            uint8_t r = static_cast<uint8_t>(tint->r * 255.0f);
            uint8_t g = static_cast<uint8_t>(tint->g * 255.0f);
            uint8_t b = static_cast<uint8_t>(tint->b * 255.0f);

            for (int i = 0; i < w * h; ++i)
            {
                uint8_t& a = data[i * 4 + 3];
                if (a == 0) continue;

                data[i * 4 + 0] = r;
                data[i * 4 + 1] = g;
                data[i * 4 + 2] = b;
            }
        }

        if (!m_Image){
            m_Image = std::make_shared<iconImageSize_t>();
            m_Image = { 0 };
        }

        m_Image->dim.size.w = float(w);
        m_Image->dim.size.h = float(h);

        // Delete previous texture if exists
        if (m_Image->texture != 0) {
            nvgDeleteImage(m_vg, m_Image->texture);
            m_Image->texture = 0;
        }

        GLuint tex = nvgCreateImageRGBA(m_vg, w, h, 0, data);

        stbi_image_free(data); // free immediately

        if (tex == 0)
            return -1;

        m_Image->texture = tex;

        return 0;
    }

    int Frtk_Widget::wdgImage(const std::vector<uint8_t>& pngData, std::optional<glm::vec4> tint)
    {
        if (pngData.empty())
            return -1;

        int w = 0, h = 0;

        unsigned char* decoded = stbi_load_from_memory(
            pngData.data(),
            static_cast<int>(pngData.size()),
            &w, &h,
            nullptr,
            4
        );

        if (!decoded)
            return -1;

        // Apply tint ONCE if provided
        if (tint)
        {
            uint8_t r = static_cast<uint8_t>(tint->r * 255.0f);
            uint8_t g = static_cast<uint8_t>(tint->g * 255.0f);
            uint8_t b = static_cast<uint8_t>(tint->b * 255.0f);

            for (int i = 0; i < w * h; ++i)
            {
                uint8_t& a = decoded[i * 4 + 3];
                if (a == 0) continue;

                decoded[i * 4 + 0] = r;
                decoded[i * 4 + 1] = g;
                decoded[i * 4 + 2] = b;
            }
        }

        if (!m_Image)
            m_Image = std::make_shared<iconImageSize_t>();

        m_Image->dim.size.w = static_cast<float>(w);
        m_Image->dim.size.h = static_cast<float>(h);

        // Delete previous texture
        if (m_Image->texture != 0) {
            nvgDeleteImage(m_vg, m_Image->texture);
            m_Image->texture = 0;
        }

        GLuint tex = nvgCreateImageRGBA(m_vg, w, h, 0, decoded);

        stbi_image_free(decoded); // free immediately

        if (tex == 0)
            return -1;

        m_Image->texture = tex;

        return 0;
    }


    void Frtk_Widget::drawImage(Dim_float_t dim) {
        if (!m_Image)
            return;

        m_Image->dim = dim;
        drawImage();
    }
    void Frtk_Widget::drawImage(void)
    {
        if (!m_Image)
            return;
        if (!m_Image->texture) return;
        nvgSave(m_vg);
        nvgGlobalAlpha(m_vg, m_Image->opacity);
        nvgBeginPath(m_vg);
        nvgRect(m_vg, m_Image->dim.pos.x, m_Image->dim.pos.y, m_Image->dim.size.w, m_Image->dim.size.h);
        nvgFillPaint(m_vg, nvgImagePattern(m_vg, m_Image->dim.pos.x, m_Image->dim.pos.y,
            m_Image->dim.size.w, m_Image->dim.size.h, 0.0f, m_Image->texture, 1.0f));
        nvgFill(m_vg);
        nvgRestore(m_vg);
    }

    void Frtk_Widget::drawImage(float x, float y, float w, float h) {
        if (!m_Image)
            return;
        m_Image->dim.pos.x = x;
        m_Image->dim.pos.y = y;
        m_Image->dim.size.w = w;
        m_Image->dim.size.h = h;
        drawImage();
    }

    bool Frtk_Widget::hasBelowMouse() const {
        return g_focusedWdgt.g_underMouse == this;
    }

    void Frtk_Widget::set_BelowMouse() {
        g_focusedWdgt.g_underMouse = this;
    }

    void Frtk_Widget::clear_BelowMouse() {
        g_focusedWdgt.g_underMouse = nullptr;
    }

    void Frtk_Widget::set_callback(Callback cb)
    {
        m_callback = std::move(cb);
    }
    void Frtk_Widget::parent_changed(){
        if (m_parent)
            m_linkTofrtkWindow = m_parent->m_linkTofrtkWindow;
    }

    //callback processing
    void Frtk_Widget::do_callback() {
        if (m_callback) m_callback(*this);
    }
    dimPos_float_t Frtk_Widget::mainGui() const {
        throw NotImplementedException();
    }
    WIDGTYPE Frtk_Widget::widgetType() const
    {
        return m_wdgType;
    }
    void Frtk_Widget::widgetType(WIDGTYPE nVal)
    {
        m_wdgType = nVal;
    }
    bool Frtk_Widget::set_child_focus(Frtk_Widget* w) {
        (void)w;
        throw NotImplementedException();
        // default: do nothing
    }
    font_t& Frtk_Widget::getFont() {
        return m_font;
    }
    const font_t& Frtk_Widget::getFont() const {
        return m_font;
    }

    bool Frtk_Widget::visible() const {
        return m_visible;
    }

    void Frtk_Widget::hide(void) {
        m_visible = false;
        m_has_focus = false;
    }
    void Frtk_Widget::show(void) {
        m_visible = true;
    }
}