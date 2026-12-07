#pragma once
#include "glad/glad.h"

class VertexArray
{
private:
    unsigned int vao;
    unsigned int vbo;
public:
    void Init();
    void BindData(void* data,int length);
    void SetAttribute(int index,int numOfElements,GLenum type,int stride,int offset);
    unsigned int  GetVao() { return vao; }
    void Bind() { glBindVertexArray(vao); }
    void Unbind() { glBindVertexArray(0); }
};