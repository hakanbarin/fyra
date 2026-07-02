#include "fyra/ui.hpp"

namespace fyra
{

UI::UI() : m_done(false), m_frame_started(false)
{
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    if (monitor)
        glfwGetMonitorContentScale(monitor, &main_scale, nullptr);
    else
        main_scale = 1.0f;

    window = glfwCreateWindow(
        static_cast<int>(1280 * main_scale),
        static_cast<int>(800  * main_scale),
        "FYRA", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = &ImGui::GetIO(); (void)io;
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io->ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGui::StyleColorsDark();
    style = &ImGui::GetStyle();
    style->ScaleAllSizes(main_scale);

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Çalma listesi panelini parça yöneticisiyle bağla
    playlist_panel_.SetOnTrackLoad([this](const AudioTrack& track)
    {
        auto result = track_manager_.Load(track);
        if (result != TrackManager::LoadResult::Success)
            playlist_panel_.SetLoadError(track_manager_.GetLastError());
        return result == TrackManager::LoadResult::Success;
    });
}

UI::~UI()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}

bool UI::new_frame()
{
    if (glfwWindowShouldClose(window))
        return false;

    glfwPollEvents();

    // Pencere küçültülmüşse frame'i atla
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    if (w == 0 || h == 0)
    {
        m_frame_started = false;
        return true;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::SetNextWindowSize(ImVec2(420, 0), ImGuiCond_FirstUseEver);
    ImGui::Begin("FYRA Calma Listesi");
    playlist_panel_.Draw();
    ImGui::End();

    m_frame_started = true;
    return true;
}

void UI::render(ImVec4 clear_color)
{
    if (!m_frame_started)
        return;

    ImGui::Render();

    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(clear_color.x * clear_color.w,
                 clear_color.y * clear_color.w,
                 clear_color.z * clear_color.w,
                 clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
}

} // namespace fyra
