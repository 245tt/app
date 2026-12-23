#include <iostream>
#include <chrono>
#include <algorithm>
#include <cstdlib>
#include "graphics/Window.hpp"
#include "GLFW/glfw3.h"
#include "graphics/Camera.hpp"
#include "glm/glm.hpp"
#include "Solver.hpp"
#include "Renderer.hpp"

Window window;
Solver solver;
Renderer renderer;

double xpos,ypos;
double lastxpos,lastypos;
bool lastMouseState = false;
float width = 1600.0f;
float height = 900.0f;

float deltaTime = 1.0f/100.0f;
float accumulator = 0;
std::chrono::high_resolution_clock::time_point currentTime;

int main() {
    window.Init(1600,900,"Testing");
    Camera camera = Camera(90,0.1f,100.0f,width,height);
    renderer.Init(&camera,solver.borderSize);
    camera.position = glm::vec3(0);
    std::chrono::high_resolution_clock timer;
    currentTime = timer.now();

    while(!glfwWindowShouldClose(window.GetWindow())) {
        window.NewFrame();

        auto newTime = timer.now();
        float frameTime = std::chrono::duration<float>(newTime - currentTime).count();
        currentTime = newTime;
        accumulator += frameTime;
        while(accumulator > deltaTime) {
            //simulate
            solver.Update(deltaTime);
            
            glm::vec2 mouseWorldPos = glm::vec2(-camera.position.x + (xpos - width / 2.0f) / camera.zoom,-camera.position.y + (height / 2.0f - ypos) / camera.zoom);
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
                solver.AttractForce(mouseWorldPos,1500.0f);
            }
            if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS && lastMouseState == true && !ImGui::GetIO().WantCaptureMouse) {
                struct Particle* newParticle = new Particle();
                newParticle->radius = rand() % 40 + 1;
                newParticle->color = glm::vec3(((double)rand()) / RAND_MAX,((double)rand()) / RAND_MAX,((double)rand()) / RAND_MAX);
                newParticle->position = mouseWorldPos;
                newParticle->position_last = newParticle->position - glm::vec2(50,-10) * deltaTime;
                solver.AddNewParticle(newParticle);
            }
            if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {
                lastMouseState = true;
            }
            else {
                lastMouseState = false;
            }
            if(glfwGetKey(window.GetWindow(),GLFW_KEY_KP_SUBTRACT) == GLFW_PRESS) {
                camera.zoom -= deltaTime;
            }
             if(glfwGetKey(window.GetWindow(),GLFW_KEY_KP_ADD) == GLFW_PRESS) {
                camera.zoom += deltaTime;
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
        renderer.DrawRectBorder();
        renderer.DrawParticles(solver.particles);
        
        ImGui::Begin("stats");
        ImGui::Text("Frametime: %fms",frameTime*1000.0f);
        ImGui::Text("number of particles: %i",solver.particles.size());
        ImGui::End();

        window.EndFrame();
    }

    glfwDestroyWindow(window.GetWindow());
    glfwTerminate();
    return 0;
}