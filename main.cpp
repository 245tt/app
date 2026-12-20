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

class Particle {
    public:
    glm::vec3 position;
    glm::vec3 position_last;
    glm::vec3 acceleration;

    float radius;
    glm::vec3 color;

};


std::vector<Particle*> particles;

glm::vec3 gravity = glm::vec3(0,-100,0);
// glm::vec3 applyForces(struct Particle* particle,float deltaTime) {
//     glm::vec3 newAcceleration = gravity;

//     for(int i =0;i< particles.size();i++) {
//         if(glm::length(particle->position - particles[i]->position) == 0) continue; //skip itself
//         //apply collision forces
//         float overlap = (particle->radius + particles[i]->radius) - glm::distance(particle->position, particles[i]->position);
//         if(overlap > 0) {
//             glm::vec3 forceDir = glm::normalize(particle->position - particles[i]->position);
//             newAcceleration += forceDir * (overlap * 10);
//             std::cout<< newAcceleration.y<<std::endl;
//         }
//     }

//     return newAcceleration;
// }

bool showDemo = false;
Window window;

double xpos,ypos;
double lastxpos,lastypos;
bool lastMouseState = false;
float circleSize = 700.0f;


float deltaTime = 1.0f/100.0f;
float accumulator = 0;
std::chrono::high_resolution_clock::time_point currentTime;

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
    camera.position = glm::vec3(800,450,0);
    Shader shader = Shader("../assets/shaders/final.vert","../assets/shaders/final.frag");
    shader.use();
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
            vao.Bind();
            shader.use();

            for (size_t i = 0; i < particles.size(); i++)
            {  
                Particle* p = particles[i];
                glm::vec3 displacement = particles[i]->position - particles[i]->position_last;
                particles[i]->position_last = particles[i]->position;
                particles[i]->position = particles[i]->position + displacement + particles[i]->acceleration * (deltaTime * deltaTime);
                particles[i]->acceleration = glm::vec3(0);
                
                particles[i]->acceleration += gravity;
                float maxDistance = circleSize - p->radius;
                if (glm::length(p->position) > maxDistance)
                {
                    glm::vec3 normal = glm::normalize(p->position);
                    p->position = normal * maxDistance;
                }

                for (size_t j = 0; j < particles.size(); j++)
                {
                    if(i == j) continue;
                    glm::vec3 dir = particles[i]->position-particles[j]->position;
                    float distance = glm::length(dir);
                    if(distance < particles[i]->radius + particles[j]->radius) {
                        glm::vec3 norm = glm::normalize(dir);
                        float overlap = particles[i]->radius + particles[j]->radius - distance;
                        std::cout << overlap <<std::endl;
                        norm = norm * (0.2f*overlap);
                        particles[i]->position += norm;
                        particles[j]->position -= norm;

                        // //prevents particles from going crazy
                        // particles[i]->position_last += norm;
                        // particles[j]->position_last -= norm;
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

            if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS && lastMouseState == false) {
                struct Particle* newParticle = new Particle();
                newParticle->radius = 20.0f;
                newParticle->color = glm::vec3(1,0,0);
                newParticle->position = -camera.position + glm::vec3(xpos,900-ypos,0);
                newParticle->position_last = newParticle->position - glm::vec3(50,-10,0) * deltaTime;
                particles.push_back(newParticle);
            }
            if(glfwGetMouseButton(window.GetWindow(),GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {
                lastMouseState = true;
            }
            else {
                lastMouseState = false;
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

        
        //draw background
        glm::mat4 model = glm::mat4(1);
        model = glm::scale(model,glm::vec3(circleSize));
        glm::mat4 projection = camera.GetProjectionMatrix(16/9.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::vec3 backgroundColor = glm::vec3(0.2f,0.2f,0.2f);
        shader.setVector3("Color",backgroundColor);
        shader.setMatrix4("mvp",projection*view*model);
        glDrawArrays(GL_TRIANGLE_FAN,0,circleData.size()/3);

        for (size_t i = 0; i < particles.size(); i++)
        {  
            glm::mat4 model = glm::mat4(1);
            model = glm::translate(model,particles[i]->position);
            model = glm::scale(model,glm::vec3(particles[i]->radius));
            glm::mat4 projection = camera.GetProjectionMatrix(16/9.0f);
            glm::mat4 view = camera.GetViewMatrix();
            shader.setVector3("Color",particles[i]->color);
            shader.setMatrix4("mvp",projection*view*model);
            glDrawArrays(GL_TRIANGLE_FAN,0,circleData.size()/3);
        }
        
        
        window.DrawGUI();
        window.EndFrame();

    }


    glfwDestroyWindow(window.GetWindow());
    glfwTerminate();
    return 0;
}