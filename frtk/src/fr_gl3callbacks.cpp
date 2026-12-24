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
#include <fr_constants.h>
#include <fr_window.h>
#include "fr_gl3callbacks.h"

namespace FR {
    void Fr_Window::glfwWindosResize(GLFWwindow* window, int width, int height)
    {
        if (spWindow == nullptr)
            return;
        Fr_Window* pwin = spWindow.get();
        pwin->m_ViewPort.size.w = width;
        pwin->m_ViewPort.size.h = height;

        glfwGetWindowPos(window, &m_ViewPort.pos.x, &m_ViewPort.pos.y); //update even position

        uint8_t index = spWindow->activeScene->m_active_camera;
        if (pwin->m_ViewPort.size.h != 0) {
            pwin->activeScene->m_cameras[index].m_aspect_ratio = static_cast<float>(pwin->m_ViewPort.size.w) / pwin->m_ViewPort.size.h;
        }
        spWindow->resizeWindow(spWindow->x(), spWindow->y(), width, height);
    }
    void Fr_Window::glfwWindPos(GLFWwindow* window, int pos_x, int pos_y)
    {
        (void)window;
        if (spWindow == nullptr)
            return;
        Fr_Window* pwin = spWindow.get();
        pwin->m_ViewPort.pos.x = pos_x;
        pwin->m_ViewPort.pos.y = pos_y;
    }
    void Fr_Window::framebuffer_size_callback(GLFWwindow* window, int width, int height)
    {
        (void*)window;
        if (spWindow == nullptr)
            return;
        Fr_Window* pwin = spWindow.get();
        pwin->m_ViewPort.size.w = width;
        pwin->m_ViewPort.size.h = height;
        if (s_GladInitialized && s_GLFWInitialized) {
            glViewport(0, 0, width, width);
        }
        pwin->handle(FR_WINDOW_RESIZE);
    }

    /*

        window: A pointer to the GLFW window that received the event.
        key: The keyboard key that was pressed or released.
        scancode: The system-specific scancode of the key.
        action: The action that was performed on the key. It can be one of the following values:
            GLFW_PRESS: The key was pressed.
            GLFW_RELEASE: The key was released.
            GLFW_REPEAT: The key was held down and is being repeated.
        mods: Bit field describing which modifier keys (Shift, Control, Alt, Super) were held down.

    */
    void Fr_Window::keyboard_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        if (spWindow == nullptr)
            return; //do nothing
        (void)window;

        if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
            spWindow->Exit();

        Fr_Window* pwin = spWindow.get();
        auto& ek = pwin->m_sysEvents.keyB;
        ek.lastKey = key;
        ek.scancode = scancode;
        ek.lastKAction = action;
        ek.lastMod = mods;
        ek.shiftDown = (mods & GLFW_MOD_SHIFT) != 0;
        ek.ctrlDown = (mods & GLFW_MOD_CONTROL) != 0;
        ek.altDown = (mods & GLFW_MOD_ALT) != 0;
        ek.superDown = (mods & GLFW_MOD_SUPER) != 0;

        //save key events for pooling later
        ek.events.push_back({ key, scancode, action, mods });
    }

    void Fr_Window::char_callback(GLFWwindow* window, unsigned int codepoint)
    {
        (void)window;
        if (!spWindow) return;
        spWindow->m_unicodeChars.push_back({ codepoint });
    }

    void Fr_Window::joystick_callback(int jid, int events)
    {
        (void)events;        (void)jid;


    }
    void Fr_Window::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
    {
        (void)window;
        if (!spWindow) return;
        auto& em = spWindow->m_sysEvents.mouse;

        // Special middle-button camera logic
        if (spWindow->runCode && button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS) {
            spWindow->runCode = false;
            Fr_Camera& cam = spWindow->activeScene->getActiveCamera();
            spWindow->theta_ = glm::degrees(atan2(cam.Position().x, cam.Position().y));
            spWindow->phi_ = glm::degrees(asin(cam.Position().z / glm::length(cam.Position())));
        }
        else if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_RELEASE) {
            spWindow->runCode = true;
        }

        // Update button state
        if (button == GLFW_MOUSE_BUTTON_LEFT)       em.L_Down = (action != GLFW_RELEASE);
        else if (button == GLFW_MOUSE_BUTTON_RIGHT) em.R_Down = (action != GLFW_RELEASE);
        else if (button == GLFW_MOUSE_BUTTON_MIDDLE) em.M_Down = (action != GLFW_RELEASE);

        em.button = button;
        em.lastMAction = action;
        em.lastMod = mods;

        double now = glfwGetTime(); // current time for double-click detection

        // Handle press events and double-click
        if (action == GLFW_PRESS)
        {
            if (button == GLFW_MOUSE_BUTTON_LEFT)
            {
                if (now - em.L_lastClickTime <= em.doubleClickThreshold)
                    em.mouseEvents.push_back(FR_LEFT_DCLICK);  // new enum for left double-click
                em.L_lastClickTime = now;
                em.mouseEvents.push_back(FR_LEFT_PUSH);
            }
            else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
            {
                if (now - em.M_lastClickTime <= em.doubleClickThreshold)
                    em.mouseEvents.push_back(FR_MIDDLE_DCLICK);
                em.M_lastClickTime = now;
                em.mouseEvents.push_back(FR_MIDDLE_PUSH);
            }
            else if (button == GLFW_MOUSE_BUTTON_RIGHT)
            {
                if (now - em.R_lastClickTime <= em.doubleClickThreshold)
                    em.mouseEvents.push_back(FR_RIGHT_DCLICK);
                em.R_lastClickTime = now;
                em.mouseEvents.push_back(FR_RIGHT_PUSH);
            }
        }

        // Handle drag release vs normal release
        else if (action == GLFW_RELEASE)
        {
            if (button == GLFW_MOUSE_BUTTON_LEFT)
            {
                if (em.L_Dragging)
                {
                    em.L_Dragging = false;
                    em.mouseEvents.push_back(FR_LEFT_DRAG_RELEASE);
                }
                else
                {
                    em.mouseEvents.push_back(FR_LEFT_RELEASE);
                }
            }
            else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
            {
                if (em.M_Dragging)
                {
                    em.M_Dragging = false;
                    em.mouseEvents.push_back(FR_MIDDLE_DRAG_RELEASE);
                }
                else
                {
                    em.mouseEvents.push_back(FR_MIDDLE_RELEASE);
                }
            }
            else if (button == GLFW_MOUSE_BUTTON_RIGHT)
            {
                if (em.R_Dragging)
                {
                    em.R_Dragging = false;
                    em.mouseEvents.push_back(FR_RIGHT_DRAG_RELEASE);
                }
                else
                {
                    em.mouseEvents.push_back(FR_RIGHT_RELEASE);
                }
            }
        }
    }
    void Fr_Window::cursor_m_positioncallback(GLFWwindow* window, double xpos, double ypos)
    {
        if (!spWindow)
            return;
        (void)window;
        Fr_Window* pwin = spWindow.get();
        auto& mouse = pwin->m_sysEvents.mouse;
        mouse.activeX = xpos;
        mouse.activeY = ypos;
        spWindow->calculateScreenRay();
        mouse.mouseEvents.emplace_back(FR_MOUSE_MOVE);
    }

    void Fr_Window::cursor_enter_callback(GLFWwindow* window, int entered)
    {
        if (spWindow == nullptr)
            return; //do nothing
        (void)window;
        Fr_Window* pwin = spWindow.get();
        if (entered) 
            pwin->m_sysEvents.mouse.mouseEvents.emplace_back(FR_ENTER);
        else
            pwin->m_sysEvents.mouse.mouseEvents.emplace_back(FR_LEAVE);
    }

    void Fr_Window::scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
    {
        if (spWindow == nullptr)
            return;
        (void)window;
        Fr_Window* pwin = spWindow.get();
        auto& m = pwin->m_sysEvents.mouse;
        m.scrollX = xoffset;
        m.scrollY= yoffset;
        m.mouseEvents.emplace_back(FR_SCROLL);
    }

    //DON'T CHANGE ME WORKS GOOD !!!! 2025-10-22
    void Fr_Window::cameraPAN(GLFWwindow* window)
    {
        userData_t data;
        if (!spWindow)
            return;
        (void)window;
        Fr_Window* pwin = spWindow.get();
        spWindow->activeScene->getActiveCamera().getCamData(data);
        auto& mouse = pwin->m_sysEvents.mouse;
        double deltax = mouse.prevX - mouse.activeX;
        double deltay = mouse.prevY - mouse.activeY;
        // Only perform the panning if there is a significant change
        if (std::abs(deltax) < 1e-3 && std::abs(deltay) < 1e-3) {
            return; // Small movements are ignored
        }

        float xoffset = float(deltax) * spWindow->mouseDefaults.MouseXYScale;
        float yoffset = float(deltay) * spWindow->mouseDefaults.MouseXYScale;
        data.cam_pos_ = glm::vec3(data.cam_pos_.x + xoffset, data.cam_pos_.y - yoffset, data.cam_pos_.z);
        data.direction_ = glm::vec3(data.direction_.x + xoffset, data.direction_.y - yoffset, data.direction_.z);
        spWindow->activeScene->getActiveCamera().setCamData(data);
    }
    //DON'T CHANGE ME WORKS GOOD !!!! 2025-10-22
    void Fr_Window::cameraRotate(GLFWwindow* window)
    {
        if (spWindow == nullptr)
            return;
        (void)window;
        Fr_Window* pwin = spWindow.get();

        Fr_Camera& cam = pwin->activeScene->getActiveCamera();

        pwin->radiusXYZ = glm::length(cam.Position());

        // Compute deltas
        auto& mouse = pwin->m_sysEvents.mouse;
        float deltax = float(mouse.activeX - mouse.prevX) * pwin->mouseDefaults.MouseXYScale;
        float deltay = float(mouse.activeY - mouse.prevY) * pwin->mouseDefaults.MouseXYScale;

        pwin->theta_ += deltax;
        pwin->phi_ -= deltay;

        pwin->phi_ = std::clamp(pwin->phi_, -89.99f, 89.99f);

        float radTheta = glm::radians(pwin->theta_);
        float radPhi = glm::radians(pwin->phi_);

        float x = pwin->radiusXYZ * cos(radPhi) * sin(radTheta);
        float y = pwin->radiusXYZ * cos(radPhi) * cos(radTheta);
        float z = pwin->radiusXYZ * sin(radPhi);
        cam.m_position = glm::vec3(x, y, z);
    }

    void Fr_Window::cameraZoom(GLFWwindow* window)
    {
        if (spWindow == nullptr)
            return;
        (void)window;
        Fr_Window* pwin = spWindow.get();
        userData_t data;
        activeScene->getActiveCamera().getCamData(data);
        if (pwin->activeScene->getActiveCamera().getType() == ORTHOGRAPHIC) {
            data.orthoSize_ = data.orthoSize_ + float(m_sysEvents.mouse.scrollY) * pwin->mouseDefaults.MouseScrollScale;
        }
        else
        {
            //Scroll zooming using the correct method of zooming. Use camera position by scaling the view-matrix
            float scale_;
            if (m_sysEvents.mouse.scrollY < 0) {
                scale_ = -1 * pwin->mouseDefaults.MouseScrollScale;
            }
            else
            {
                scale_ = pwin->mouseDefaults.MouseScrollScale;
            }
            glm::vec3 forward = glm::normalize(data.direction_ - data.cam_pos_); // forward direction
            data.cam_pos_ += forward * scale_;   // move camera
            data.direction_ += forward * scale_;  // move target along with camera
        }
        pwin->activeScene->getActiveCamera().setCamData(data);
    }

    /**  callbacks */
    void Fr_Window::mnuFileNew_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_NEW);
    }

    void Fr_Window::mnuFileOpen_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_OPEN);
    }

    void Fr_Window::mnuFileClose_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_CLOSE);
    }

    void Fr_Window::mnuFileSave_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_SAVE);
    }

    void Fr_Window::mnuFileSaveAs_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_SAVEAS);
    }

    void Fr_Window::mnuFileExport_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_EXPORT);
    }

    void Fr_Window::mnuFileImport_cb(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_FILE_IMPORT);
    }

    void Fr_Window::mnuFileExit_cb(void* Data) {
        (void)Data;
        Exit();
    }

    //Selection toolbar callbacks
    void Fr_Window::mnuSelMesh_cb(void* data)
    {
        (void)data;

        //TODO: NOT SURE WHAT TO HAVE HERE !!2026-02-16
    }

    void Fr_Window::mnuSelFace_cb(void* data)
    {
        (void)data;
        //TODO: NOT SURE WHAT TO HAVE HERE !!2026-02-16
    }

    void Fr_Window::mnuSelEdges_cb(void* data)
    {
        (void)data;
        //TODO: NOT SURE WHAT TO HAVE HERE !!2026-02-16
    }

    void Fr_Window::mnuSelVertex_cb(void* data)
    {
        (void)data;
        //TODO: NOT SURE WHAT TO HAVE HERE !!2026-02-16
    }

    void Fr_Window::mnuEditUndo(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_EDIT_UNDO);
    }

    void Fr_Window::mnuEditRedo(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_EDIT_REDO);
    }

    void Fr_Window::mnuEditCopy(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_EDIT_COPY);
    }

    void Fr_Window::mnuEditCut(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_EDIT_CUT);
    }

    void Fr_Window::mnuEditPaste(void* Data) {
        (void)Data;
        mainToolbar_callback(FR_EDIT_PASTE);
    }

    //Special Toolbars
    //Experimental code  -- just for debugging purpose
    void Fr_Window::mnuDrawLine_cb(void* Data) {
        (void)Data;
        //We assume that we work only on XY plane where Z=0 :
        //
        // TODO . Make this more general and possible to use any face of any object to draw
        std::shared_ptr<std::vector<float>> vert = std::make_shared<std::vector<float>>();
        std::shared_ptr<std::vector<unsigned int>> ind = std::make_shared<std::vector<unsigned int>>();
        //Temporary code .. make a line from (0x0x0) to (100,100,100)

        MyMesh_t mesh;

        auto v0 = mesh.add_vertex(MyMesh_t::Point(10.0f, 10.0f, 0.0f));
        auto v1 = mesh.add_vertex(MyMesh_t::Point(100.0f, 100.0f, 0.0f));
        auto v2 = mesh.add_vertex(MyMesh_t::Point(100.0f, 100.001f, 0.0f));
        // Create face
        mesh.add_face( v0, v1, v2 );

        std::shared_ptr<Fr_Line_Widget> mline = std::make_shared<Fr_Line_Widget>(mesh);
        mline->pointPicker(true);
        mline->SetColor(glm::vec4(FR_RED));
        activeScene->addObject(mline, "Fr_Line_Widget");
        std::cout << "Line\n";

        std::shared_ptr<std::vector<float>> vert2 = std::make_shared<std::vector<float>>();
        std::shared_ptr<std::vector<unsigned int>> ind2 = std::make_shared<std::vector<unsigned int>>();

        MyMesh_t mesh1;

        auto vv0 = mesh1.add_vertex(MyMesh_t::Point(-10.0f, -10.0f, 0.0f));
        auto vv1 = mesh1.add_vertex(MyMesh_t::Point(-30.0f, -10.0f, 0.0f));
        auto vv2 = mesh1.add_vertex(MyMesh_t::Point(-30.0f, -30.0f, 0.0f));
        auto vv3 = mesh1.add_vertex(MyMesh_t::Point(-10.0f, -30.0f, 0.0f));

        std::vector<MyMesh_t::VertexHandle> face;
        face.push_back(vv0);
        face.push_back(vv1);
        face.push_back(vv2);
        face.push_back(vv3);

        auto fh = mesh1.add_face(face);

        if (!fh.is_valid())
        {
            std::cout << "Failed to create face\n";
        }
        std::shared_ptr<Fr_Face_Widget> mFace = std::make_shared<Fr_Face_Widget>(mesh1);
        mFace->pointPicker(true);
        mFace->SetColor(glm::vec4(FR_GREENYELLOW));
        activeScene->addObject(mFace, "Fr_Face_Widget");
    }

}