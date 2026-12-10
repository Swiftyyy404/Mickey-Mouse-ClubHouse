#version 330 core

layout (location = 0) in vec3 vertexPosition;
layout (location = 2) in vec2 vertexUV;

out vec2 textureUV;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    textureUV = vertexUV;
    gl_Position = projection * view * model * vec4(vertexPosition, 1.0);
}
