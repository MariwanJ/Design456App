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

#include<gui_widget/frtk_window.h>
#include <gui_widget/frtk_draw.h>
#include <gui_widget/frtk_tooltip.h>

#include <frtk.h>
namespace FR {
    static void error_callback(int error, const char* description)
    {
        (void)error;
        fprintf(stderr, "Error: %s\n", description);
    }
    bool Frtk_Window::s_GLFWpopInitialized = false;
    bool Frtk_Window::s_GladpopInitialized = false;
    global_focus_tracker_popup_t g_PopupWindfocusedWdgt;
    screenDim_t Frtk_Window::m_ViewPort = { 0 };
    Frtk_Window* Frtk_Window::sp_popWindow = nullptr;
    Fr_InputEvent_t Frtk_Window::m_sysEvents = {
        // Mouse
         {
            0.0, 0.0,   // activeX, activeY
            0.0, 0.0,   // prevX, prevY
            0.0, 0.0,   // scrollX, scrollY

            false, false, false,   // L_Down, R_Down, M_Down
            false, false, false,   // L_Dragging, R_Dragging, M_Dragging

            false,                // insideglfwWindow
            -1,                   // lastMAction
            0,                    // lastMod
            glm::vec3(0.0f),      // worldPos

            -1,                   // button
            0,                    // isDClick
            0.0, 0.0, 0.0,        // L_lastClickTime, R_lastClickTime, M_lastClickTime
            0.25,                 // doubleClickThreshold
            {}                    // mouseEvents vector
        },
        // Keyboard
         {
            {},                    // keyDown array (will zero-initialize all)
            {},                    // events vector
            -1,                    // lastKey
            -1,                    // lastKAction
            -1,                    // scancode
            0,                     // lastMod
            false, false, false, false // shiftDown, ctrlDown, altDown, superDown
        }
    };

    GLFWwindow* Frtk_Window::m_glfWindow = nullptr;

    Frtk_Window::Frtk_Window(int X, int Y, int W, int H, std::string lbl, BOX_TYPE b) :
        Frtk_BaseWin((float)X, (float)Y, (float)W, (float)H, lbl, b),
        MainWinCursor(nullptr), glfDim({ {(int)X,(int)Y }, { (int)W,(int)H } }),
        gl_version_major(4), gl_version_minor(6), m_linkToMainWindow(nullptr) {
        // Initialize GLFW
        sp_popWindow = this;
        m_wdgType = FRTK_WINDOW;
        m_bkg_color = glm::vec4(FR_BLACK);
        m_cornerRadius = 3.0f;
    }
    Frtk_Window* Frtk_Window::getWindow() {
        return sp_popWindow;
    }
    void Frtk_Window::setlinkToMain(Fr_Window* window) {
        m_linkToMainWindow = window;
    }
    void Frtk_Window::setDecorated(GLFWwindow* w, bool decorated)
    {
        glfwSetWindowAttrib(w, GLFW_DECORATED, decorated);
    }
    int Frtk_Window::handle(int ev)
    {
        (void)ev;
        //TODO FIX ME !!! 2026-06-15
        return 0;
    }

    void Frtk_Window::draw() {
        if (!m_visible)
            return;
        FRTK_CORE_APP_ASSERT(m_vg != nullptr);
        draw_box(m_vg, m_boxType, { { 0.0f, 0.0f }, { m_w, m_h } }, m_cornerRadius, FRTK_THICK_BORDER, glmToNVG(m_color), glmToNVG(m_bkg_color), true);
        m_guiWindow->draw_children();
        if (!m_label.empty())
            drawLabel();

        //frtk_tooltip::draw(m_vg, static_cast<float>(w()), static_cast<float>(h()));

        draw_focus();
    }
    void Frtk_Window::init(void) {
        default_font_path = EXE_CURRENT_DIR + "/frtk/vendor/nanovg/example/";
        loadFonts();

        /*When windows start to be visible, it will be the focused widget.
        this can change later as children get focus. current and prev will be the same here
        */
        //global variables
        // Clear keyboardOwner if it points to this window (re-initialization)
        if (g_focusedWdgt.keyboardOwner == this)
            g_focusedWdgt.keyboardOwner = nullptr;
        g_focusedWdgt.current = this;
        g_focusedWdgt.prev = this;
        // widgets specific variables
        m_linkTofrtkWindow = this;
        m_guiWindow = std::make_shared<Frtk_GrpWidget>(m_vg, 0, 0, m_w, m_h);
        FRTK_CORE_APP_ASSERT(m_guiWindow);
        m_guiWindow->m_linkTofrtkWindow = this;
        m_guiWindow->parent(this);
        m_guiWindow->boxType(m_boxType);
    }

    void Frtk_Window::show()
    {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_version_major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_version_minor);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

        m_glfWindow = glfwCreateWindow(
            glfDim.size.w, glfDim.size.h,
            "NanoVG Popup",
            NULL,
            m_linkToMainWindow->getCurrentGLWindow() // share context
        );

        if (!m_glfWindow)
        {
            FRTK_CORE_FATAL("Failed to create GLFW window");
            return;
        }

        glfwMakeContextCurrent(m_glfWindow);
        glfwSwapInterval(1);

        glfwSetWindowPos(m_glfWindow, glfDim.pos.x, glfDim.pos.y);

        glfwSetFramebufferSizeCallback(m_glfWindow, framebuffer_size_callback);
        glfwSetKeyCallback(m_glfWindow, keyboard_callback);
        glfwSetCharCallback(m_glfWindow, char_callback);
        glfwSetCursorPosCallback(m_glfWindow, cursor_m_positioncallback);
        glfwSetCursorEnterCallback(m_glfWindow, cursor_enter_callback);
        glfwSetMouseButtonCallback(m_glfWindow, mouse_button_callback);
        glfwSetScrollCallback(m_glfWindow, scroll_callback);

        m_vg = nvgCreateGL3(NVG_ANTIALIAS | NVG_STENCIL_STROKES);

        if (!m_vg)
            FRTK_CORE_FATAL("Could not init NanoVG.");
        init();
    }
    NVGcontext *Frtk_Window::getContext()
    {
        return m_vg;
    }

    int Frtk_Window::render(void) {
        if (m_glfWindow) {
            if (!glfwWindowShouldClose(m_glfWindow)) {
                // Ensure popup context is current before rendering
                glfwMakeContextCurrent(m_glfWindow);

                int winWidth, winHeight;
                glfwGetFramebufferSize(m_glfWindow, &winWidth, &winHeight);
                glViewport(0, 0, winWidth, winHeight);
                glClearColor(FR_GRAY);
                glClear(GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
                nvgBeginFrame(m_vg, m_w, m_h, m_mainWindow->getAspectRation());
                draw();
                nvgEndFrame(m_vg);
                glfwSwapBuffers(m_glfWindow);

                // DO NOT call glfwPollEvents() here!
                // The popup should not process events independently.
                // All events should be handled by the main window's event loop.
                // Calling glfwPollEvents() can trigger the popup's destruction
                // while the main window's context is still being used, causing
                // OpenGL error 1282 (GL_INVALID_OPERATION) when VAOs are bound.
            }
            else {
                glfwMakeContextCurrent(m_glfWindow);
                glfwDestroyWindow(m_glfWindow);
                glfwMakeContextCurrent(m_linkToMainWindow->getCurrentGLWindow());
                glfwFocusWindow(m_linkToMainWindow->getCurrentGLWindow());
                m_glfWindow = nullptr;
            }
        }
        return 0;
    }
    void Frtk_Window::position(float X, float Y)
    {
        glfDim.pos.x = (int)X;
        glfDim.pos.y = (int)Y;
        glfwSetWindowPos(m_glfWindow, glfDim.pos.x, glfDim.pos.y);
    }
    int Frtk_Window::Exit()
    {
        if (m_glfWindow)
        {
            m_guiWindow->remove_all();
            glfwDestroyWindow(m_glfWindow);
            m_glfWindow = nullptr;
            return 1;
        }
        return 0;
    }
}