#pragma once

#ifndef UI_HPP
#define UI_HPP

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "fyra/PlaylistPanel.hpp"
#include "fyra/TrackManager.hpp"

#include <GLFW/glfw3.h>
#include <stdexcept>

namespace fyra
{

    class UI
    {

    public:
        UI();
        ~UI();

        bool new_frame();
        void render(ImVec4 clear_color);

    private:

        float        main_scale;
        GLFWwindow*  window;
        ImGuiIO*     io;
        ImGuiStyle*  style;
        bool         m_done;
        bool         m_frame_started;

        TrackManager   track_manager_;
        PlaylistPanel  playlist_panel_;

    };

}

#endif // UI_HPP
