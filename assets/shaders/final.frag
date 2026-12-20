#version 330 core

uniform vec3 Color;

in vec3 Corner;

out vec4 FragColor;

void main() {
    if(length(Corner) > 1) discard;
    FragColor = vec4(Color,1.0);
}