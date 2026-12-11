#version 330 core

struct Material {
    sampler2D texture_diffuse1;
};

uniform Material material;
uniform bool hasDiffuseTexture;
uniform vec4 baseColor;

in vec2 textureUV;
out vec4 fragmentColor;

void main() {
    fragmentColor = hasDiffuseTexture ? texture(material.texture_diffuse1, textureUV)
                                      : baseColor;
}
