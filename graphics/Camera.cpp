#include "Camera.hpp"

Camera::Camera(float fov,float nearPlane,float farPlane) {
    this->fov = fov;
    this->near = nearPlane;
    this->far = farPlane;
    rotation = glm::vec3(0);
    position = glm::vec3(0);
    up = glm::vec3(0);
    front = glm::vec3(0);
}
Camera::~Camera() {}

glm::mat4 Camera::GetProjectionMatrix(float width,float height,float zoom) {
    return glm::ortho(-width / (2.0f*zoom),width / (2.0f*zoom),-height / (2.0f*zoom),height / (2.0f*zoom),-1.0f,1.0f);
}

glm::mat4 Camera::GetViewMatrix() {
    UpdateLookDir();
    return glm::translate(glm::mat4(1.0f),position);
}

void Camera::UpdateLookDir()
{
	front.x = cos(glm::radians(rotation.y)) * cos(glm::radians(rotation.x));
	front.y = sin(glm::radians(rotation.x));
	front.z = sin(glm::radians(rotation.y)) * cos(glm::radians(rotation.x));
	front = glm::normalize(front);

	right = glm::normalize(glm::cross(front,glm::vec3(0,1,0)));
	up = glm::normalize(glm::cross(front,right));
}