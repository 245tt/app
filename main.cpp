#include <iostream>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "graphics/Shader.hpp"
#include "graphics/Window.hpp"
#include "graphics/VertexArray.hpp"
#include "graphics/Camera.hpp"
#include "glm/glm.hpp"

float vertices[] = {
    -1.0f,-1.0f,1.0f,
    0.0f,1.0f,1.0f,
    1.0f,-1.0f,1.0f
};

bool showDemo = false;
Window window;

int main() {
    window.Init(1600,900,"Testing");

    VertexArray vao;
    vao.Init();
    vao.BindData(vertices,sizeof(vertices));
    vao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    Camera camera = Camera(90,0.1f,100.0f);
    
    Shader shader = Shader("../assets/shaders/final.vert","../assets/shaders/final.frag");
    shader.use();
    while(!glfwWindowShouldClose(window.GetWindow())) {
        window.NewFrame();
        glm::mat4 projection = camera.GetProjectionMatrix(16/9.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 model = glm::mat4(1);
        glm::translate(model,glm::vec3(0,1,0));
        shader.setMatrix4("mvp",projection*view*model);
        glDrawArrays(GL_TRIANGLES,0,3);
        window.DrawGUI();
        window.EndFrame();
    }
    glfwDestroyWindow(window.GetWindow());
    glfwTerminate();
    return 0;
}