#pragma once
#include <vector>
#include "glm/glm.hpp"

class Particle {
    public:
    glm::vec2 position;
    glm::vec2 position_last;
    glm::vec2 acceleration;

    float radius;
    glm::vec3 color;

};

class Solver
{
private:
public:
    std::vector<Particle*> particles;
    float circleSize = 2000.0f;
    glm::vec2 borderSize = glm::vec2(5000.0f,3000.0f);    
    glm::vec2 gravity = glm::vec2(0,-500);

    void Update(float deltaTime);
    void AddNewParticle(Particle* newParticle) {particles.push_back(newParticle);}
    void AttractForce(glm::vec2 attractionLocation,float force);
};
