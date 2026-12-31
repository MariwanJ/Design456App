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

/**
 *
 * This object is a container for the FR_WIDGETS. It has important widget method, property and is their parent :
 * 1- Deliver events
 * 2- Keep track of widgets, add, remove,
 * 3- Layer responsible for the whole FR_WIDGET system (ONLY ONE LAYER AT THE MOMENT, THIS IS A DESIGN QUESTION THAT I DONT KNOW the answer)
 * .
 */
 //NanoVG

#include <fr_window.h>
#include <fr_widget.h>
#include <gui_widget/frtk_tooltip.h>

#if 0  //just for developing phase .. remove it when you are done with frtk gui toolkit
#include <gui_widget/examples/demo2.h>
#include <gui_widget/examples/demo3.h>
#include <gui_widget/examples/buttons_demo.h>
#include <gui_widget/examples/input_output.h>
#endif
#include <gui_widget/frtk_vwin.h>
#include <gui_widget/frtk_leftpannel.h>
#include <gui_widget/frtk_rclick_menu_win.h>
#include <gui_widget/frtk_toolbar_vwin.h>
#include <gui_widget/examples/tab_widget_show.h>

#include<gui_widget/examples/combo_listbox_demo.h>

 /** Fr_Window */

  //Remove me later : TODO
#include<halfedge/fr_shape.h>
#include <gui_widget/examples/toolbarExample.h>
/** end fr_grl3 */
namespace FR {
    int Fr_Window::RECURSION_COUNT = 200;
    float Fr_Window::RAY_RANGE = 600;
    GLuint m_QuadVA, m_QuadVB, m_QuadIB;

    bool Fr_Window::s_GLFWInitialized = false;
    bool Fr_Window::s_GladInitialized = false;
    float Fr_Window::m_MousePickerRadius = 5;        //FreeCAD uses 5 pixels as default
    std::shared_ptr<Fr_Window> Fr_Window::spWindow = nullptr;

    GLFWwindow* Fr_Window::pGLFWWindow = nullptr;
    bool Fr_Window::MouseOnce = true;

    screenDim_t Fr_Window::getScreenDim(void) {
        return m_ViewPort;
    }
    bool Fr_Window::m_RotateActive = false;
    static void error_callback(int error, const char* description)
    {
        (void)error;
        fprintf(stderr, "Error: %s\n", description);
    }
    screenDim_t Fr_Window::m_ViewPort{ { 50,50 },{ 800,600 } };

    SelectionMode  m_currentSelMode = SelectionMode::MESH;

    // Destructor
    Fr_Window::~Fr_Window() {}

    // Singleton accessor
    std::shared_ptr<Fr_Window> Fr_Window::getFr_Window(int x, int y, int w, int h, const std::string& label) {
        return spWindow;
    }
    void Fr_Window::initSystemEvents() {
        auto& ev = m_sysEvents;
        ev.mouse.activeX = -1.0f;
        ev.mouse.activeY = -1.0f;
        ev.mouse.prevX = -1.0f;
        ev.mouse.prevY = -1.0f;
        ev.mouse.scrollX = -1.0f;
        ev.mouse.scrollY = -1.0f;
        ev.mouse.L_Down = false;
        ev.mouse.R_Down = false;
        ev.mouse.M_Down = false;
        ev.mouse.L_Dragging = false;
        ev.mouse.R_Dragging = false;
        ev.mouse.M_Dragging = false;
        ev.mouse.insideglfwWindow = false;
        ev.mouse.lastMAction = -1;
        ev.mouse.lastMod = -1;
        ev.mouse.worldPos = glm::vec3(0.0f, 0.0f, 0.0f);
        ev.mouse.button = -1;
        ev.mouse.isDClick = false;
        ev.mouse.L_lastClickTime = 0.0f;
        ev.mouse.R_lastClickTime = 0.0f;
        ev.mouse.M_lastClickTime = 0.0f;
        ev.mouse.doubleClickThreshold = 0.25; // seconds

        memset(ev.keyB.keyDown, 0, sizeof(ev.keyB.keyDown));

        ev.keyB.lastKey = -1;
        ev.keyB.lastKAction = -1;
        ev.keyB.lastMod = -1;
        ev.keyB.scancode = -1;
        ev.keyB.shiftDown = false;
        ev.keyB.ctrlDown = false;
        ev.keyB.altDown = false;
        ev.keyB.superDown = false;
    }
    Fr_InputEvent_t Fr_Window::m_sysEvents = {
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

    Fr_Window::Fr_Window(int x, int y, int w, int h, const std::string& label)
        : m_label(label),
        m_rightClickMenu(nullptr),
        cursorHand(nullptr),
        cursorCrosshair(nullptr),
        runCode(false),
        activeScene(nullptr),
        m_nvgContext(nullptr),
        gl_version_major(4),
        gl_version_minor(6),
        m_NaviCube(true),
        m_MainTB(nullptr),
        mouseDefaults{ 0 },
        radiusXYZ(0.0f),
        m_winType(FRTK_WIN_TYPE::NORMAL),
        m_leftPanel(nullptr),
        m_menuHeight(5.0f),
        m_showGizmo(false),
        m_gizmoTranslationPos({ 0.0f, 0.0f })
    {
        /** from Fr_Window */
        mouseDefaults.MouseScrollScale = 5.0f;
        mouseDefaults.MouseXYScale = 0.5f;
        glfwSetErrorCallback(error_callback);
        if (!s_GLFWInitialized)
        {
            int success = glfwInit();
            FRTK_CORE_APP_ASSERT(success, "Could not initialize GLFW!");
            s_GLFWInitialized = true;
        }
        //Hint to GLFW  - Window is visible, not decorated and gl version is 3.3
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, gl_version_major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, gl_version_minor);
        glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
        glfwWindowHint(GLFW_DEPTH_BITS, 32);

        radiusXYZ = 0.0f;
        phi_ = theta_ = 0.f;
        runCode = true;
        clear_color = ImVec4(FR_WINGS3D);

        cursorHand = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
        cursorCrosshair = glfwCreateStandardCursor(GLFW_CROSSHAIR_CURSOR);

        m_ViewPort.pos.x = x;
        m_ViewPort.pos.y = y;
        m_ViewPort.size.h = h;
        m_ViewPort.size.w = w;

        EXE_CURRENT_DIR = GET_CURRENT_DIRECTORY();
        if (EXE_CURRENT_DIR.find("Error:") != std::string::npos) {
            std::cerr << EXE_CURRENT_DIR << std::endl;  // Print the error message
            exit(1);  // Exit with a non-zero status indicating failure
        }
        std::cout << EXE_CURRENT_DIR << std::endl;

#if defined(_WIN32) || defined(_WIN64)
        auto it = EXE_CURRENT_DIR.find("\\bin");
#else
        auto it = EXE_CURRENT_DIR.find("/bin");

#endif
        if (it == std::string::npos) {
            printf("Warning, current dir is %s\n", EXE_CURRENT_DIR.c_str());
        }
        else {
            EXE_CURRENT_DIR.erase(it);
        }
        //DEFAULT_FONT = fontPath + "SUSEMono-Thin.ttf";

        while (true) {
            it = EXE_CURRENT_DIR.find("\\");
            if (it != std::string::npos) {
                EXE_CURRENT_DIR.replace(it, 1, "/"); // Replace with a forward slash
            }
            else {
                break;
            }
        }

        fontPath = EXE_CURRENT_DIR + "/resources/fonts/";
        iconPath = EXE_CURRENT_DIR + "/resources/icons/";
        initSystemEvents();
    }

    void Fr_Window::flush() {
        glad_glFlush();
    }

    /**
    * Exit application and destroy both windows.
    */
    int Fr_Window::Exit()
    {
        if (pGLFWWindow)
        {
            glfwSetWindowShouldClose(pGLFWWindow, true);
            glfwPollEvents();
            return 0;
        }
        return 0;
    }

    GLFWwindow* Fr_Window::getCurrentGLWindow()
    {
        return pGLFWWindow;
    }
    /**
     * Main Scene creation. It creates the cameras, Grid, Axis, and Navigation box (Not implemented yet)
     *
     */
    void Fr_Window::CreateScene()
    {
        activeScene = std::make_shared<Fr_Scene>();
    }

    void Fr_Window::resizeWindow(int xGl, int yGl, int wGl, int hGl)
    {
        //Use this to resize the GLFW window regardless the ratio
        float W = float(wGl);
        float H = float(hGl);
        m_ViewPort = { xGl,yGl,wGl,hGl };
        m_MainTB->w(W);
        m_toolsTB->w(W);
        m_selectionTB->x(W / 2 - FRTK_TOOLBAR_HEIGHT * 2);
        m_leftPanel->h(H);
    }

    //TODO : FIXME : Maybe it is not correct???
    void Fr_Window::hide()
    {
        glfwMakeContextCurrent(nullptr);
        glfwDestroyWindow(pGLFWWindow);
    }

    void Fr_Window::deinitializeGlad()
    {
        s_GladInitialized = false;
    }

    int Fr_Window::x() const
    {
        return m_ViewPort.pos.x;
    }

    int Fr_Window::y() const
    {
        return m_ViewPort.pos.y;
    }

    int Fr_Window::w() const
    {
        return m_ViewPort.size.w;
    }

    int Fr_Window::h() const
    {
        return m_ViewPort.size.h;
    }

    const char* Fr_Window::label() const
    {
        return m_label.c_str();
    }

    void Fr_Window::label(std::string& l)
    {
        m_label = l;
    }

    void Fr_Window::label(const char* l)
    {
        m_label = l;
    }

    void Fr_Window::setCameraType(uint8_t typOfCamera)
    {
        activeScene->m_active_camera = typOfCamera;
    }

    uint8_t Fr_Window::getCameraType()
    {
        return activeScene->m_active_camera;
    }

    int Fr_Window::createGLFWwindow()
    {
        glfwInit();
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

#ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

        // glfw window creation
        //---------------
        pGLFWWindow = glfwCreateWindow(m_ViewPort.size.w, m_ViewPort.size.h, m_label.c_str(), NULL, NULL);
        if (pGLFWWindow == NULL)
        {
            std::cout << "Failed to create GLFW window" << std::endl;
            glfwTerminate();
            return -1;
        }
        glfwMakeContextCurrent(pGLFWWindow);
        glfwSwapInterval(1);

        glfwSetWindowPos(pGLFWWindow, (int)m_ViewPort.pos.x, (int)m_ViewPort.pos.y);

        // glad: load all OpenGL function pointers
        //----------------------------------
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            std::cout << "Failed to initialize GLAD" << std::endl;
            return -1;
        }
        s_GladInitialized = true;
        // GLFW callbacks  https://www.glfw.org/docs/3.3/input_guide.html
        glfwSetFramebufferSizeCallback(pGLFWWindow, framebuffer_size_callback);
        glfwSetKeyCallback(pGLFWWindow, keyboard_callback);
        glfwSetCharCallback(pGLFWWindow, char_callback);
        glfwSetCursorPosCallback(pGLFWWindow, cursor_m_positioncallback);
        glfwSetCursorEnterCallback(pGLFWWindow, cursor_enter_callback);
        glfwSetMouseButtonCallback(pGLFWWindow, mouse_button_callback);
        glfwSetScrollCallback(pGLFWWindow, scroll_callback);
        glfwSetJoystickCallback(joystick_callback);
        glfwSetWindowPosCallback(pGLFWWindow, glfwWindPos);
        glfwSetWindowSizeCallback(pGLFWWindow, glfwWindosResize);
        return 1;
    }

    void Fr_Window::resize(int x, int y, int w, int h)
    {
        glfwSetWindowPos(pGLFWWindow, x, y);
        glfwSetWindowSize(pGLFWWindow, w, h);
    }

    int Fr_Window::GLFWrun()
    {
        m_nvgContext = nvgCreateGL3(NVG_ANTIALIAS | NVG_STENCIL_STROKES);
        if (!m_nvgContext) {
            FRTK_CORE_FATAL("Failed to create context for NanoVG");
            glfwTerminate();
            std::abort();
        }

        CreateScene();
        activeScene->setupScene();

        // Setup Dear ImGui context
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;

        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

        // Define fonts
        SystemFont.txtFontpath = fontPath + "Techfont.ttf";
        SystemFont.symbFontpath = fontPath + "shapes_ttf.ttf";
        SystemFont.fontSize = 14.0;

        ImFont* toolbarFontRaw = io.Fonts->AddFontFromFileTTF(SystemFont.symbFontpath.c_str(), SystemFont.fontSize);
        SystemFont.toolbarFont = std::shared_ptr<ImFont>(toolbarFontRaw, [](ImFont*) {});

        ImFont* textFontRaw = io.Fonts->AddFontFromFileTTF(SystemFont.txtFontpath.c_str(), SystemFont.fontSize);
        SystemFont.textFont = std::shared_ptr<ImFont>(textFontRaw, [](ImFont*) {});

        float fontSize = 18.0f;
        std::string path = fontPath + "OpenSans-Bold.ttf";
        io.Fonts->AddFontFromFileTTF(path.c_str(), fontSize);

        path = fontPath + "Open Sans Regular.ttf";
        io.FontDefault = io.Fonts->AddFontFromFileTTF(path.c_str(), fontSize);

        std::string PathICON = fontPath + std::string("shapes_ttf.ttf");
        ImFontConfig icons_config;
        icons_config.MergeMode = true;
        icons_config.PixelSnapH = true;
        static const ImWchar icons_ranges[] = { ICON_MIN, ICON_MAX, 0 };
        io.Fonts->AddFontFromFileTTF(PathICON.c_str(), FRTK_TOOLBAR_BUTTON_FONT_SIZE, &icons_config, icons_ranges);

        ImGui::StyleColorsLight();
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowBorderHoverPadding = 4.0f;
        style.WindowPadding = ImVec2(1, 1);
        style.FramePadding = ImVec2(1, 1);

        GLFWwindow* window = Fr_Window::getCurrentGLWindow();
        FRTK_CORE_APP_ASSERT(window != nullptr);
        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 460");

        glfwGetFramebufferSize(pGLFWWindow, &m_ViewPort.size.w, &m_ViewPort.size.h);

        userData_t data;
        //m_frtkWindow.push_back(runInputOutput());
        //m_frtkWindow.emplace_back(runFRTKdemo3());
        //m_frtkWindow.emplace_back(runTabWidget());
        //auto bb = runFRTKToolbarDemo();
        //bb->parent(this);
        //m_frtkWindow.emplace_back(bb);
        auto bb= runCombo_Listbox_Demo();
        //bb->parent(this);
        m_frtkWindow.emplace_back(bb);

        //This leftPanel should be before toolbars. Since its head is affecting the toolbar : TODO : FIXME
        Dim_float_t dim = { { 0.0f, FRTK_TOOLBAR_HEIGHT + FRTK_MULTI_TOOLBAR_HEIGHT - 4.0f, },{ 400.0f, h() - 28.f } };
        m_leftPanel = std::make_shared<Frtk_LeftPanel>(dim.pos.x, dim.pos.y, dim.size.w, dim.size.h, "", FRTK_FLAT_BOX, false);
        m_frtkWindow.emplace_back(m_leftPanel);

        m_MainTB = createMainToolbar();
        m_MainTB->parent(this);
        m_frtkWindow.emplace_back(m_MainTB);

        m_toolsTB = createToolsToolbar();
        m_toolsTB->parent(this);
        m_frtkWindow.emplace_back(m_toolsTB);

        m_selectionTB = createSelectionToolbar();
        m_selectionTB->parent(this);
        m_frtkWindow.emplace_back(m_selectionTB);

        while (!glfwWindowShouldClose(pGLFWWindow))
        {
            glfwPollEvents();
            updateInputEvents();

            if (Fr_Window::getFr_Window() != nullptr) {
                ImGui_ImplGlfw_NewFrame();
                ImGui_ImplOpenGL3_NewFrame();
                ImGui::NewFrame();
                ImGuizmo::BeginFrame();

                ImGuiIO& io = ImGui::GetIO();
                if (m_rightClickMenu)
                {
                    m_rightClickMenu->render();
                    // CRITICAL: Restore main window context after popup rendering
                    // VAOs were created with main window context, popup context cannot use them
                    glfwMakeContextCurrent(getCurrentGLWindow());
                }
                activeScene->RenderScene();
                renderNewGUI();
                renderimGUI(data);

                ImGui::Render();
                ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

                if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
                    GLFWwindow* backup = glfwGetCurrentContext();
                    ImGui::UpdatePlatformWindows();
                    ImGui::RenderPlatformWindowsDefault();
                    glfwMakeContextCurrent(backup);
                }
            }
            glfwSwapBuffers(pGLFWWindow);
            glViewport(0, 0, w(), h());
        }

        //IMPORTANT!!!!
        /*destroy everything - Without this,
         destructors will not be initiated before OpenGL destroy the context
         which causes a bug in OpenGL*/
        activeScene->m_world.clear();
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();

        if (cursorHand) glfwDestroyCursor(cursorHand);
        if (cursorCrosshair) glfwDestroyCursor(cursorCrosshair);

        for (auto& w : m_frtkWindow)
            w->remove_all();
        m_frtkWindow.clear();

        ImGui::DestroyContext();
        glfwDestroyWindow(pGLFWWindow);
        return 0;
    }

    bool Fr_Window::SetupCamera(glm::mat4& projection, glm::mat4& modelview)
    {
        return false;
    }
    void Fr_Window::SetupLight(const glm::mat4& modelview, std::vector<LightInfo>& lights)
    {
        SetupLight(modelview, lights);
    }
    void Fr_Window::Render(RenderInfo& info)
    {}
    NVGcontext* Fr_Window::getnvgContext(void)
    {
        return m_nvgContext;
    }

    int Fr_Window::renderNewGUI() {
        //We might have multiple windows!!!
        /*
            Important to remember!!!
            If you have only one GLFW windows, you should
            NEVER call nvgBeginFrame/nvgEndFrame per windows.
            use nvgBeginFrame/nvgEndFrame  per each GLFW windows once!!

        */
        float ratio = activeScene->getActiveCamera().getRatio();
        nvgBeginFrame(m_nvgContext, (float)w(), (float)h(), ratio);
        for (auto guiWin : m_frtkWindow) {
            guiWin->draw();
        }
        frtk_tooltip::draw(m_nvgContext, static_cast<float>(w()), static_cast<float>(h()));
        nvgEndFrame(m_nvgContext);
        return 0;
    }

    //New system for handling events
    void Fr_Window::updateInputEvents(void) {
        auto& em = m_sysEvents.mouse;

        //Keyboard
        auto& ek = m_sysEvents.keyB;
        for (auto& e : ek.events) {
            ek.lastKey = e.key;
            ek.lastKAction = e.action;
            ek.lastMod = e.mods;
            handle(FR_KEYBOARD);
        }
        ek.events.clear(); //clear events as we processed them.

        for (auto const event : em.mouseEvents) {
            switch (event)
            {
            case FR_MOUSE_MOVE:
            {
                // LEFT BUTTON
                if (em.L_Down)
                {
                    if (!em.L_Dragging)
                    {
                        em.L_Dragging = true;
                        handle(FR_LEFT_DRAG_PUSH);
                    }
                    else
                    {
                        handle(FR_LEFT_DRAG_MOVE);
                    }
                }

                // MIDDLE BUTTON
                if (em.M_Down)
                {
                    if (!em.M_Dragging)
                    {
                        em.M_Dragging = true;
                        handle(FR_MIDDLE_DRAG_PUSH);
                    }
                    else
                    {
                        handle(FR_MIDDLE_DRAG_MOVE);
                    }
                }

                // RIGHT BUTTON
                if (em.R_Down)
                {
                    if (!em.R_Dragging)
                    {
                        em.R_Dragging = true;
                        handle(FR_RIGHT_DRAG_PUSH);
                    }
                    else
                    {
                        handle(FR_RIGHT_DRAG_MOVE);
                    }
                }
                handle(FR_MOUSE_MOVE);
            } break;
            default:
                handle(event);
            }
        }

        // END OF FRAME RESET
        em.prevX = em.activeX;
        em.prevY = em.activeY;

        em.mouseEvents.clear();
        // Clear edge events
        ek.lastKey = -1;
        em.lastMAction = -1;
        ek.lastKAction = -1;
        em.scrollX = 0.0;
        em.scrollY = 0.0;
        spWindow->calculateScreenRay();
    }
    int Fr_Window::handle(int events)
    {
        //FRTK GUI HANDLE
        for (auto it = m_frtkWindow.rbegin(); it != m_frtkWindow.rend(); ++it)
        {
            std::shared_ptr<Frtk_Vwin> gui_win = *it;

            if (gui_win->handle(events) == 1)
                return 1; // consumed by a child widget

            if (events == FR_LEFT_PUSH)
            {
                if (gui_win->isMouse_inside())
                    gui_win->take_focus();
                else
                    gui_win->lose_focus();
            }
            else
                //Further down Keyboard translation :
                if (events == FR_KEYBOARD) {
                    if (g_focusedWdgt.keyboardOwner) {
                        auto& ek = m_sysEvents.keyB;
                        int action = ek.lastKAction;

                        if (action == GLFW_PRESS) {
                            if (g_focusedWdgt.current && g_focusedWdgt.keyboardOwner &&
                                g_focusedWdgt.keyboardOwner->m_guiWindow->send_event(*g_focusedWdgt.current, FR_KEYBOARD) == 1)
                            {
                                return 1; // consumed by the widget
                            }

                            int key = ek.lastKey;
                            switch (key) {
                            case GLFW_KEY_TAB:
                            case GLFW_KEY_RIGHT:
                            case GLFW_KEY_DOWN:
                            case GLFW_KEY_LEFT:
                            case GLFW_KEY_UP:
                            {
                                // Compute next focus-able widget in this GUI window
                                Frtk_Widget* next = nullptr;

                                if (g_focusedWdgt.current) {
                                    // There is a focused child -> find next widget inside the window
                                    Frtk_Widget* w = g_focusedWdgt.current;
                                    while (w->parent() && !dynamic_cast<Frtk_Vwin*>(w->parent()))
                                    {
                                        w = w->parent();
                                    }

                                    // Use tree traversal starting from topGroup
                                    Frtk_GrpWidget* topGroup = dynamic_cast<Frtk_GrpWidget*>(w);
                                    if (topGroup) {
                                        if (topGroup->navigate_focus(key))
                                            next = topGroup->focusedChild();
                                    }
                                }
                                else {
                                    // No focused widget -> pick first focus-able child
                                    if (g_focusedWdgt.keyboardOwner && g_focusedWdgt.keyboardOwner->parent() != nullptr)
                                        if (g_focusedWdgt.keyboardOwner->m_guiWindow->navigate_focus(key))
                                            next = g_focusedWdgt.keyboardOwner->m_guiWindow->focusedChild();
                                }

                                if (next) {
                                    g_focusedWdgt.prev = g_focusedWdgt.current;
                                    g_focusedWdgt.current = next;
                                    // notify the widget it gained focus
                                    if (g_focusedWdgt.keyboardOwner && g_focusedWdgt.keyboardOwner->parent() != nullptr)
                                        g_focusedWdgt.keyboardOwner->m_guiWindow->send_event(*next, FR_FOCUS);
                                }
                                return 1; // event consumed
                            }

                            default:
                                // Other keys -> forward to focused widget if any
                                if (g_focusedWdgt.current && g_focusedWdgt.keyboardOwner && g_focusedWdgt.current->parent() == g_focusedWdgt.keyboardOwner) {
                                    g_focusedWdgt.keyboardOwner->m_guiWindow->send_event(*g_focusedWdgt.current, FR_KEYBOARD);
                                    return 1;
                                }
                                break;
                            }
                        }
                    }
                }
        }
        //at the end, we should forward the events
        if (g_focusedWdgt.keyboardOwner) {
            // Check if keyboardOwner is still valid (still a child of its parent)
            auto parent = g_focusedWdgt.keyboardOwner->parent();
            if (parent != nullptr) {
                // Check if widget is still a valid child by verifying parent pointer
                // If the widget was removed, its parent() would be nullptr or point to wrong parent
                if (g_focusedWdgt.keyboardOwner->parent() == parent) {
                    if (g_focusedWdgt.keyboardOwner->handle(events)) {
                        return 1; //consumed.
                    }
                }
            }
        }
        //SCENE PART
        auto& em = m_sysEvents.mouse;
        auto& ek = m_sysEvents.keyB;

        switch (events) {
        case FR_MIDDLE_DRAG_PUSH:
        case FR_MIDDLE_DRAG_MOVE:
            if (ek.shiftDown) {
                // Pan the camera
                this->cameraPAN(pGLFWWindow);
                return 1;
            }
            else {
                // Rotate the camera
                this->cameraRotate(pGLFWWindow);
                return 1;
            }
            break;
        case FR_SCROLL: {
            cameraZoom(pGLFWWindow);
            return 1;
        }
        case FR_RIGHT_PUSH: {
            //Right Click Menu -
            showRightClickMenu();
            return 1;
        } break;
        default: {}
        }
        // Send event to Scene Container (Mesh objects)
        return activeScene->handle(events);
    }
    void Fr_Window::deactivateNavi()
    {
        m_NaviCube = false;
    }

    void Fr_Window::activateNavi()
    {
        m_NaviCube = true;
    }
    float  Fr_Window::menuHeight(void) const {
        return m_menuHeight;
    }
    int Fr_Window::removeChild(const std::shared_ptr<Frtk_Vwin>& w)
    {
        auto it = std::find(m_frtkWindow.begin(), m_frtkWindow.end(), w);
        if (it == m_frtkWindow.end())
            return -1;              // not found
        m_frtkWindow.erase(it);
        // Clear keyboardOwner if it points to the removed window
        if (g_focusedWdgt.keyboardOwner == w.get())
            g_focusedWdgt.keyboardOwner = nullptr;
        return 0;                   // removed
    }

    void Fr_Window::addChild(std::shared_ptr<Frtk_Vwin> w)  // by value: caller keeps its pointer
    {
        if (w)
            m_frtkWindow.emplace_back(std::move(w));
    }
}