#include "Solver.hpp"


void Solver::Update(float deltaTime) {
    for (size_t i = 0; i < particles.size(); i++) {  
        Particle* p = particles[i];
        glm::vec2 displacement = p->position - p->position_last;
        p->position_last = p->position;
        p->position = p->position + displacement + p->acceleration * (deltaTime * deltaTime);
        p->acceleration = glm::vec2(0);
        
        p->acceleration += gravity;
        float maxDistance = circleSize - p->radius;
        /*if (glm::length(p->position) > maxDistance)
        {
            glm::vec2 normal = glm::normalize(p->position);
            p->position = normal * maxDistance;
        }*/
        if(p->position.x > borderSize.x) {
            p->position.x = borderSize.x;
        }
        if(p->position.x < -borderSize.x) {
            p->position.x = -borderSize.x;
        }
        if(p->position.y > borderSize.y) {
            p->position.y = borderSize.y;
        }
        if(p->position.y < -borderSize.y) {
            p->position.y = -borderSize.y;
        }
        for (size_t j = i+1; j < particles.size(); j++)
        {
            Particle* p2 = particles[j];

            glm::vec2 dir = p->position-p2->position;
            float distance = glm::length(dir);
            if(distance == 0) continue;
            if(distance < p->radius + p2->radius) {
                glm::vec2 norm = glm::normalize(dir);
                float overlap = p->radius + p2->radius - distance;
                float particle1Mass = p->radius* p->radius;
                float particle2Mass =p2->radius * p2->radius;
                float invMass1 = 1.0f/ particle1Mass;
                float invMass2 = 1.0f/ particle2Mass;
                float totalinvMass = invMass1 + invMass2;
                p->position += norm * (overlap * invMass1 / totalinvMass);
                p2->position -= norm * (overlap * invMass2 / totalinvMass);
            }
        }
    }   
}

void Solver::AttractForce(glm::vec2 attractionLocation,float force) {
    for (size_t i = 0; i < particles.size(); i++)
    {
        particles[i]->acceleration += glm::normalize(attractionLocation-particles[i]->position) * force;
    }
}