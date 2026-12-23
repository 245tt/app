#pragma once
#include "glad/glad.h"
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader
{
private:
    unsigned int shaderID;
public:
    void Init(const char* vertexShaderPath,const char* fragmentShaderPath);
    ~Shader();
    void use();
    void setBool(const std::string name,bool value);
    void setInt(const std::string name,int value);
    void setFloat(const std::string name,float value);
    void setMatrix4(const std::string name,glm::mat4 value);
    void setVector3(const std::string name,glm::vec3 value);
};
