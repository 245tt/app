#include <iostream>
#include <chrono>
#include <algorithm>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "graphics/Shader.hpp"
#include "graphics/Window.hpp"
#include "graphics/VertexArray.hpp"
#include "graphics/Camera.hpp"
#include "glm/glm.hpp"

float vertices[] = {
    -1.0f,-1.0f,1.0f,
    -1.0f,1.0f,1.0f,
    1.0f,1.0f,1.0f,

    1.0f,1.0f,1.0f,
    1.0f,-1.0f,1.0f,
    -1.0f,-1.0f,1.0f,
};

bool showDemo = false;
Window window;

double lastxpos,lastypos;

int main() {
    window.Init(1600,900,"Testing");

    VertexArray vao;
    vao.Init();
    vao.BindData(vertices,sizeof(vertices));
    vao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    Camera camera = Camera(90,0.1f,100.0f);
    
    Shader shader = Shader("assets/shaders/final.vert","assets/shaders/final.frag");
    shader.use();
    std::chrono::high_resolution_clock timer;
    auto lastTime = timer.now();
    float deltaTime = 0;
    while(!glfwWindowShouldClose(window.GetWindow())) {
        window.NewFrame();
        vao.Bind();
        shader.use();
        glm::mat4 projection = camera.GetProjectionMatrix(16/9.0f);
        glm::mat4 view = camera.GetViewMatrix();
        shader.setMatrix4("mvp",projection*view);
        glDrawArrays(GL_TRIANGLES,0,6);
        window.DrawGUI();
        window.EndFrame();


        if(glfwGetKey(window.GetWindow(),GLFW_KEY_W) == GLFW_PRESS) {
            camera.position += camera.GetFront() * deltaTime;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_S) == GLFW_PRESS) {
            camera.position -= camera.GetFront() * deltaTime;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_D) == GLFW_PRESS) {
            camera.position -= camera.GetRight() * deltaTime;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_A) == GLFW_PRESS) {
            camera.position += camera.GetRight() * deltaTime;
        }
        double xpos,ypos;
        glfwGetCursorPos(window.GetWindow(), &xpos, &ypos);
        double deltaX = xpos - lastxpos;
        double deltaY = ypos - lastypos;
        lastxpos = xpos;
        lastypos = ypos;
        camera.rotation.x += deltaY;
        camera.rotation.y -= deltaX;
        camera.rotation.x = std::clamp(camera.rotation.x,-89.9f,89.9f);

        auto now = timer.now();
        deltaTime = std::chrono::duration<float>(now - lastTime).count();
        lastTime = now;
        std::cout << camera.rotation.x << std::endl;
    }
    glfwDestroyWindow(window.GetWindow());
    glfwTerminate();
    return 0;
}