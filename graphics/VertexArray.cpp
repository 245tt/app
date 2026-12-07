#include "VertexArray.hpp"

void VertexArray::Init() {
    glGenVertexArrays(1,{&vao});
    glGenBuffers(1,{&vbo});
}
void VertexArray::BindData(void* data,int size) {
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);
    glBufferData(GL_ARRAY_BUFFER,size,data,GL_STATIC_DRAW);
}
void VertexArray::SetAttribute(int index,int numOfElements,GLenum type,int stride,int offset) {
    glVertexAttribPointer(index, numOfElements, type, GL_FALSE, stride, (void*)offset);
    glEnableVertexAttribArray(index);  
}