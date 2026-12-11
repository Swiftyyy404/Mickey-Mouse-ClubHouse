#version 330 core

layout (location = 0) in vec3 vertexPosition;
layout (location = 1) in vec3 vertexNormal;
layout (location = 2) in vec2 vertexUV;

out vec2 textureUV;
out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    textureUV = vertexUV;
    vec4 worldPosition4 = model * vec4(vertexPosition, 1.0);
    worldPosition = worldPosition4.xyz;
    worldNormal = mat3(transpose(inverse(model))) * vertexNormal;
    gl_Position = projection * view * model * vec4(vertexPosition, 1.0);
}
