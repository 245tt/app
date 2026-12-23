#include "Renderer.hpp"


void Renderer::Init(Camera* camera,glm::vec2 borderSize) {

    this->camera = camera;
    circleData.push_back(std::sin( glm::radians(0.0f))*3);
    circleData.push_back(std::cos( glm::radians(0.0f))*3);
    circleData.push_back(0);

    circleData.push_back(std::sin( glm::radians(120.0f))*3);
    circleData.push_back(std::cos( glm::radians(120.0f))*3);
    circleData.push_back(0);

    circleData.push_back(std::sin( glm::radians(240.0f))*3);
    circleData.push_back(std::cos( glm::radians(240.0f))*3);
    circleData.push_back(0);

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

    circleVao.Init();
    circleVao.BindData(&circleData[0],circleData.size()*sizeof(float));
    circleVao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    rectVao.Init();
    rectVao.BindData(&rectBorderData[0],rectBorderData.size()*sizeof(float));
    rectVao.SetAttribute(0,3,GL_FLOAT,3*sizeof(float),0);

    circleShader.Init("../assets/shaders/circle.vert","../assets/shaders/circle.frag");
    rectShader.Init("../assets/shaders/rect.vert","../assets/shaders/rect.frag");      
}

void Renderer::DrawRectBorder() {
    rectVao.Bind();
    rectShader.use();
    glm::mat4 projection = camera->GetProjectionMatrix();
    glm::mat4 view = camera->GetViewMatrix();
    glm::vec3 backgroundColor = glm::vec3(0.2f,0.2f,0.2f);
    circleShader.setVector3("Color",backgroundColor);
    circleShader.setMatrix4("mvp",projection*view);
    glDrawArrays(GL_TRIANGLES,0,rectBorderData.size()/3);
}

void Renderer::DrawCircleBorder(float circleSize) {
    circleVao.Bind();
    circleShader.use();
    glm::mat4 model = glm::mat4(1);
    model = glm::scale(model,glm::vec3(circleSize));
    glm::mat4 projection = camera->GetProjectionMatrix();
    glm::mat4 view = camera->GetViewMatrix();
    glm::vec3 backgroundColor = glm::vec3(0.2f,0.2f,0.2f);
    circleShader.setVector3("Color",backgroundColor);
    circleShader.setMatrix4("mvp",projection*view*model);
    glDrawArrays(GL_TRIANGLES,0,circleData.size()/3);

}

void Renderer::DrawParticles(std::vector<Particle*> particles) {
    circleVao.Bind();
    circleShader.use();
    for (size_t i = 0; i < particles.size(); i++)
    {  
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model,glm::vec3(particles[i]->position.x,particles[i]->position.y,0));
        model = glm::scale(model,glm::vec3(particles[i]->radius));
        glm::mat4 projection = camera->GetProjectionMatrix();
        glm::mat4 view = camera->GetViewMatrix();
        circleShader.setVector3("Color",particles[i]->color);
        circleShader.setMatrix4("mvp",projection*view*model);
        glDrawArrays(GL_TRIANGLES,0,circleData.size()/3);
    }
}