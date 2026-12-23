
cmake_minimum_required(VERSION 3.12)
project(app LANGUAGES C CXX)

set(GLAD_DIR ${CMAKE_SOURCE_DIR}/external/glad)
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/imgui)

find_package(glfw3 3.3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm REQUIRED)

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(imgui PUBLIC
    glfw
    OpenGL::GL
)

add_executable(app
    main.cpp
    ${GLAD_DIR}/src/glad.c
    Solver.cpp
    Renderer.cpp
)

add_subdirectory(graphics)

target_include_directories(app PRIVATE
    ${GLAD_DIR}/include
)

target_link_libraries(app PRIVATE
    glfw
    OpenGL::GL
    glm::glm
    imgui
    graphics
)

target_compile_options(app PRIVATE -Wwrite-strings)