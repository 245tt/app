#pragma once
#include "glm/glm.hpp"
#include "Solver.hpp"
#include <vector>
#include "graphics/VertexArray.hpp"
#include "graphics/Shader.hpp"
#include "graphics/Camera.hpp"

class Renderer
{
private:
    /* data */
public:
    VertexArray circleVao;
    VertexArray rectVao;
    std::vector<float> circleData;
    std::vector<float> rectBorderData;
    Shader circleShader;
    Shader rectShader;
    Camera* camera;
    void Init(Camera* camera,glm::vec2 borderSize);
    void DrawCircleBorder(float circleSize);
    void DrawRectBorder();
    void DrawParticles(std::vector<Particle*> particles);
};
