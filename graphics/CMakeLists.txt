cmake_minimum_required(VERSION 3.12)
# project(graphics LANGUAGES C CXX)
add_library(graphics Shader.cpp Window.cpp VertexArray.cpp Camera.cpp)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)

target_include_directories(graphics PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(graphics PRIVATE
    ${GLAD_DIR}/include
)

target_link_libraries(graphics PRIVATE
    glfw
    OpenGL::GL
    imgui
    glm::glm
)
