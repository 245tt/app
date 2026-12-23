#include <iostream>
#include <chrono>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include "graphics/Shader.hpp"
#include "graphics/Window.hpp"
#include "graphics/VertexArray.hpp"
#include "graphics/Camera.hpp"
#include "glm/glm.hpp"

class Particle {
    public:
    glm::vec2 position;
    glm::vec2 position_last;
    glm::vec2 acceleration;

    float radius;
    glm::vec3 color;

};
std::vector<Particle*> particles;

glm::vec2 gravity = glm::vec2(0,-100);

bool showDemo = false;
Window window;

double xpos,ypos;
double lastxpos,lastypos;
bool lastMouseState = false;
float circleSize = 2000.0f;
glm::vec2 borderSize = glm::vec2(5000.0f,3000.0f);
float width = 1600.0f;
float height = 900.0f;
float zoom = 2.0f;

float deltaTime = 1.0f/100.0f;
float accumulator = 0;
std::chrono::high_resolution_clock::time_point currentTime;

int main() {
    window.Init(1600,900,"Testing");

    std::vector<float> circleData;
    circleData.push_back(std::sin( glm::radians(0.0f))*3);
    circleData.push_back(std::cos( glm::radians(0.0f))*3);
    circleData.push_back(0);

    circleData.push_back(std::sin( glm::radians(120.0f))*3);
    circleData.push_back(std::cos( glm::radians(120.0f))*3);
    circleData.push_back(0);

    circleData.push_back(std::sin( glm::radians(240.0f))*3);
    circleData.push_back(std::cos( glm::radians(240.0f))*3);
    circleData.push_back(0);

    std::vector<float> rectBorderData;
    rectBorderData.push_back(-borderSize.x);
    rectBorderData.push_back(-borderSize.y);
    rectBorderData.push_back(0);

    rectBorderData.push_back(-borderSize.x);
    rectBorderData.push_back(borderSize.y);
    rectBorderData.push_back(0);

    rectBorderData.push_back(borderSize.x);
    rectBorderData.push_back(borderSize.y);
    rectBorderData.push_back(0);

    rectBorderData.push_back(borderSize.x);
    rectBorderData.push_back(borderSize.y);
    rectBorderData.push_back(0);

    rectBorderData.push_back(borderSize.x);
    rectBorderData.push_back(-borderSize.y);
    rectBorderData.push_back(0);

    rectBorderData.push_back(-borderSize.x);
    rectBorderData.push_back(-borderSize.y);
    rectBorderData.push_back(0);

    VertexArray circleVao;
    circleVao.Init();
    circleVao.BindData(&circleData[0],circleData.size()*sizeof(float));
    circleVao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    VertexArray rectVao;
    rectVao.Init();
    rectVao.BindData(&rectBorderData[0],rectBorderData.size()*sizeof(float));
    rectVao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    Camera camera = Camera(90,0.1f,100.0f);
    camera.position = glm::vec3(0);
    Shader circleShader = Shader("../assets/shaders/circle.vert","../assets/shaders/circle.frag");
    Shader rectShader = Shader("../assets/shaders/rect.vert","../assets/shaders/rect.frag");
    std::chrono::high_resolution_clock timer;
    currentTime = timer.now();

    while(!glfwWindowShouldClose(window.GetWindow())) {
        window.NewFrame();

        auto newTime = timer.now();
        float frameTime = std::chrono::duration<float>(newTime - currentTime).count();
        currentTime = newTime;
        accumulator += frameTime;
        std::cout<< accumulator <<std::endl;
        while(accumulator > deltaTime) {
            //simulate

            for (size_t i = 0; i < particles.size(); i++)
            {  
                Particle* p = particles[i];
                glm::vec2 displacement = particles[i]->position - particles[i]->position_last;
                particles[i]->position_last = particles[i]->position;
                particles[i]->position = particles[i]->position + displacement + particles[i]->acceleration * (deltaTime * deltaTime);
                particles[i]->acceleration = glm::vec2(0);
                
                particles[i]->acceleration += gravity;
                float maxDistance = circleSize - p->radius;
                /*if (glm::length(p->position) > maxDistance)
                {
                    glm::vec2 normal = glm::normalize(p->position);
                    p->position = normal * maxDistance;
                }*/
                if(particles[i]->position.x > borderSize.x) {
                    particles[i]->position.x = borderSize.x;
                }
                if(particles[i]->position.x < -borderSize.x) {
                    particles[i]->position.x = -borderSize.x;
                }
                if(particles[i]->position.y > borderSize.y) {
                    particles[i]->position.y = borderSize.y;
                }
                if(particles[i]->position.y < -borderSize.y) {
                    particles[i]->position.y = -borderSize.y;
                }
                for (size_t j = i+1; j < particles.size(); j++)
                {
                    if(i == j) continue;
                    glm::vec2 dir = particles[i]->position-particles[j]->position;
                    float distance = glm::length(dir);
                    if(distance == 0) continue;
                    if(distance < particles[i]->radius + particles[j]->radius) {
                        glm::vec2 norm = glm::normalize(dir);
                        float overlap = particles[i]->radius + particles[j]->radius - distance;
                        float particle1Mass = particles[i]->radius* particles[i]->radius;
                        float particle2Mass =particles[j]->radius * particles[j]->radius;
                        float invMass1 = 1.0f/ particle1Mass;
                        float invMass2 = 1.0f/ particle2Mass;
                        float totalinvMass = invMass1 + invMass2;
                        particles[i]->position += norm * (overlap * invMass1 / totalinvMass);
                        particles[j]->position -= norm * (overlap * invMass2 / totalinvMass);
                    }
                }
                
            }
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
                for (size_t i = 0; i < particles.size(); i++)
                {
                    particles[i]->acceleration += glm::normalize(-particles[i]->position) * 600.0f;
                }
                
            }
            glm::vec2 mouseWorldPos = glm::vec2(-camera.position.x + (xpos - width / 2.0f) / zoom,-camera.position.y + (height / 2.0f - ypos) / zoom);
            if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS && lastMouseState == true && !ImGui::GetIO().WantCaptureMouse) {
                struct Particle* newParticle = new Particle();
                newParticle->radius = rand() % 40 + 1;
                newParticle->color = glm::vec3(((double)rand()) / RAND_MAX,((double)rand()) / RAND_MAX,((double)rand()) / RAND_MAX);
                newParticle->position = mouseWorldPos;
                newParticle->position_last = newParticle->position - glm::vec2(50,-10) * deltaTime;
                particles.push_back(newParticle);
            }
            if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {
                lastMouseState = true;
            }
            else {
                lastMouseState = false;
            }
            if(glfwGetKey(window.GetWindow(),GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS) {
                zoom -= deltaTime;
            }
             if(glfwGetKey(window.GetWindow(),GLFW_KEY_KP_ADD) == GLFW_PRESS) {
                zoom += deltaTime;
            }
            glfwGetCursorPos(window.GetWindow(), &xpos, &ypos);
            double deltaX = xpos - lastxpos;
            double deltaY = ypos - lastypos;
            lastxpos = xpos;
            lastypos = ypos;
            camera.rotation.x += deltaY;
            camera.rotation.y -= deltaX;
            camera.rotation.x = std::clamp(camera.rotation.x,-89.9f,89.9f);
            accumulator -= deltaTime;
        }

        //draw circle background
        /*circleVao.Bind();
        circleShader.use();
        glm::mat4 model = glm::mat4(1);
        model = glm::scale(model,glm::vec3(circleSize));
        glm::mat4 projection = camera.GetProjectionMatrix(width,height,zoom);
        glm::mat4 view = camera.GetViewMatrix();
        glm::vec3 backgroundColor = glm::vec3(0.2f,0.2f,0.2f);
        circleShader.setVector3("Color",backgroundColor);
        circleShader.setMatrix4("mvp",projection*view*model);
        glDrawArrays(GL_TRIANGLES,0,circleData.size()/3);*/
        //draw rect background
        rectVao.Bind();
        rectShader.use();
        glm::mat4 model = glm::mat4(1);
        model = glm::scale(model,glm::vec3(circleSize));
        glm::mat4 projection = camera.GetProjectionMatrix(width,height,zoom);
        glm::mat4 view = camera.GetViewMatrix();
        glm::vec3 backgroundColor = glm::vec3(0.2f,0.2f,0.2f);
        circleShader.setVector3("Color",backgroundColor);
        circleShader.setMatrix4("mvp",projection*view);
        glDrawArrays(GL_TRIANGLES,0,rectBorderData.size()/3);

        circleVao.Bind();
        circleShader.use();
        for (size_t i = 0; i < particles.size(); i++)
        {  
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model,glm::vec3(particles[i]->position.x,particles[i]->position.y,0));
            model = glm::scale(model,glm::vec3(particles[i]->radius));
            glm::mat4 projection = camera.GetProjectionMatrix(width,height,zoom);
            glm::mat4 view = camera.GetViewMatrix();
            circleShader.setVector3("Color",particles[i]->color);
            circleShader.setMatrix4("mvp",projection*view*model);
            glDrawArrays(GL_TRIANGLE_FAN,0,circleData.size()/3);
        }
        
        ImGui::Begin("stats");
        ImGui::Text("Frametime: %fms",frameTime*1000.0f);
        ImGui::Text("number of particles: %i",particles.size());
        ImGui::End();

        window.EndFrame();
    }

    glfwDestroyWindow(window.GetWindow());
    glfwTerminate();
    return 0;
}