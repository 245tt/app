#include <iostream>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "Shader.hpp"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

float vertices[] = {
    -1.0f,-1.0f,1.0f,
    0.0f,1.0f,1.0f,
    1.0f,-1.0f,1.0f
};

bool showDemo = false;

int main() {

    if(!glfwInit()) {
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(1600,900,"Testing",nullptr,nullptr);

    glfwMakeContextCurrent(window);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "failed to load glad\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window,true);
    ImGui_ImplOpenGL3_Init();

    glClearColor( 0.4f, 0.3f, 0.4f, 0.0f );

    unsigned int vao,vbo;
    glGenVertexArrays(1,{&vao});
    glGenBuffers(1,{&vbo});
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);  

    Shader shader = Shader("../assets/shaders/final.vert","../assets/shaders/final.frag");
    shader.use();
    while(!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(90.0f),16/9.0f,0.1f,100.0f);
        glm::mat4 view = glm::lookAt(glm::vec3(0),glm::vec3(0,0,1),glm::vec3(0,1,0));
        glm::mat4 model = glm::mat4(1);
        glm::translate(model,glm::vec3(0,1,0));
        shader.setMatrix4("mvp",projection*view*model);
        glDrawArrays(GL_TRIANGLES,0,3);

        ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
        if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0)
        {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::ShowDemoWindow(&showDemo);
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());


        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}