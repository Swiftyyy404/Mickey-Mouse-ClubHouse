#version 330 core

struct Material {
    sampler2D texture_diffuse1;
};

uniform Material material;
uniform bool hasDiffuseTexture;

in vec2 textureUV;
out vec4 fragmentColor;

void main() {
    fragmentColor = hasDiffuseTexture ? texture(material.texture_diffuse1, textureUV)
                                      : vec4(0.25, 0.65, 0.95, 1.0);
}
