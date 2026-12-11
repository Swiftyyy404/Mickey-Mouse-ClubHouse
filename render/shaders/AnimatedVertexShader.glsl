#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 n;
layout (location = 2) in vec2 texture;

layout (location = 3) in ivec4 boneIDs;
layout (location = 4) in vec4 weights;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

const int MAX_BONES = 60;
const int MAX_BONE_INFLUENCE = 4;

uniform mat4 finalBoneMatrices[MAX_BONES];
uniform int boneCount;

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 textureUV;
uniform mat4 nodeTransform;

void main() {
    mat4 boneTransform = mat4(0.0);
    float totalWeight = 0.0;

    for (int i = 0; i < MAX_BONE_INFLUENCE; i++) {
        int id = boneIDs[i];

        if (id < 0 || id >= boneCount || id >= MAX_BONES)
            continue;

        boneTransform += finalBoneMatrices[id] * weights[i];
        totalWeight += weights[i];
    }

    if (totalWeight > 0.0)
        boneTransform /= totalWeight;
    else
        boneTransform = nodeTransform;

    mat4 animatedModel = model * boneTransform;

    vec4 worldPosition4 = animatedModel * vec4(pos, 1.0);

    worldPosition = worldPosition4.xyz;
    worldNormal = normalize(transpose(inverse(mat3(animatedModel))) * n);
    textureUV = texture;

    gl_Position = projection * view * worldPosition4;
}
