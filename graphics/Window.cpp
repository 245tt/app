#include "Window.hpp"


int Window::Init(int width,int height,const char* title) {
    if(!glfwInit()) {
        std::cout << "failed to init glfw\n";
        return -1;
    }

    window = glfwCreateWindow(width,height,title,nullptr,nullptr);
    glfwMakeContextCurrent(window);

    glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    // glfwSwapInterval(1);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "failed to load glad\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glClearColor( 0.4f, 0.3f, 0.4f, 0.0f );
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init();

    return 0;
}

GLFWwindow* Window::GetWindow() {
    return window;
}
void Window::NewFrame() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


}
void Window::DrawGUI() {
    if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
    {
        ImGui_ImplGlfw_Sleep(10);
    }
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::ShowDemoWindow();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
void Window::EndFrame() {
    glfwSwapBuffers(window);
    glfwPollEvents();
}