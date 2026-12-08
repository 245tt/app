#pragma once
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <iostream>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

class Window
{
private:
    GLFWwindow* window;
public:
    int Init(int width,int height,const char* title); 
    GLFWwindow* GetWindow();
    void NewFrame();
    void EndFrame();
    void DrawGUI();
};
