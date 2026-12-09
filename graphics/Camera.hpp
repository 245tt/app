#pragma once
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

class Camera
{
private:
    glm::vec3 front;
    float fov = 0;
    float near = 0;
	float far = 0;
	glm::vec3 right;
	glm::vec3 up;
    void UpdateLookDir();
public:
    glm::vec3 rotation;
    glm::vec3 position;
    Camera(float fov,float nearPlane,float farPlane);
    ~Camera();
    glm::mat4 GetProjectionMatrix(float aspectRatio);
    glm::mat4 GetViewMatrix();
    glm::vec3 GetFront() {return front;}
     glm::vec3 GetRight() {return right;}
};
