#include <iostream>
#include <chrono>
#include <algorithm>
#include <vector>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "graphics/Shader.hpp"
#include "graphics/Window.hpp"
#include "graphics/VertexArray.hpp"
#include "graphics/Camera.hpp"
#include "glm/glm.hpp"

struct Particle {
    glm::vec3 position;
    glm::vec3 velocity;

    float radius;
    glm::vec3 color;
};

float vertices[] = {
    100, 100, 0,
    100, 300, 0,
    300, 300, 0,

    300, 300, 0,
    300, 100, 0,
    100, 100, 0
};

float circle[] = {
    0,0,0,
     1.0f,  0.0f, 0.0f,
    0.309,0.951,0,
    -0.809,0.587,0,
    -0.809,-0.587,0,
    0.309,-0.951,0,

    1.0f,  0.0f, 0.0f
};

bool showDemo = false;
Window window;

double lastxpos,lastypos;

std::vector<Particle*> particles;

int main() {
    window.Init(1600,900,"Testing");


    std::vector<float> circleData;
    int numberOfVertices = 16;
    circleData.push_back(0);
    circleData.push_back(0);
    circleData.push_back(0);

    circleData.push_back(1);
    circleData.push_back(0);
    circleData.push_back(0);

    float angleStep = 360.0f/ numberOfVertices;
    for (size_t i = 0; i < numberOfVertices; i++)
    {
        circleData.push_back(std::cos(glm::radians(angleStep*i)));   
        circleData.push_back(std::sin(glm::radians(angleStep*i)));   
        circleData.push_back(0); // z 
    }

    circleData.push_back(1);
    circleData.push_back(0);
    circleData.push_back(0);


    VertexArray vao;
    vao.Init();
    vao.BindData(&circleData[0],circleData.size()*sizeof(float));
    vao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    Camera camera = Camera(90,0.1f,100.0f);
    
    Shader shader = Shader("../assets/shaders/final.vert","../assets/shaders/final.frag");
    shader.use();
    std::chrono::high_resolution_clock timer;
    auto lastTime = timer.now();
    float deltaTime = 0;
    while(!glfwWindowShouldClose(window.GetWindow())) {
        window.NewFrame();
        vao.Bind();
        shader.use();

        for (size_t i = 0; i < particles.size(); i++)
        {  
            particles[i]->position += particles[i]->velocity * deltaTime;
        }

        for (size_t i = 0; i < particles.size(); i++)
        {  
            glm::mat4 model = glm::mat4(1);
            model = glm::scale(model,glm::vec3(particles[i]->radius));
            model = glm::translate(model,particles[i]->position);
            glm::mat4 projection = camera.GetProjectionMatrix(16/9.0f);
            glm::mat4 view = camera.GetViewMatrix();
            shader.setMatrix4("mvp",projection*view*model);
            glDrawArrays(GL_TRIANGLE_FAN,0,circleData.size()/3);
        }
        
        
        window.DrawGUI();
        window.EndFrame();

        float speed = 300.0f;
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_W) == GLFW_PRESS) {
            camera.position.y -= deltaTime * speed;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_S) == GLFW_PRESS) {
            camera.position.y += deltaTime * speed;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_D) == GLFW_PRESS) {
            camera.position.x -= deltaTime * speed;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_A) == GLFW_PRESS) {
            camera.position.x += deltaTime * speed;
        }
        if(glfwGetKey(window.GetWindow(),GLFW_KEY_SPACE) == GLFW_PRESS) {
            camera.position = glm::vec3(0);
        }

        if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {
            struct Particle* newParticle = new Particle();
            newParticle->radius = 100.0f;
            newParticle->velocity = glm::vec3(0,-20,0);
            particles.push_back(newParticle);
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
    }
    glfwDestroyWindow(window.GetWindow());
    glfwTerminate();
    return 0;
}