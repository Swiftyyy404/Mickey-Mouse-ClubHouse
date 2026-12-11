#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include <string>
#include <vector>

struct PositionKey {
    float time;
    glm::vec3 position;
};

struct RotationKey {
    float time;
    glm::quat rotation;
};

struct ScaleKey {
    float time;
    glm::vec3 scale;
};

struct BoneInfo {
    int id;
    glm::mat4 offset{1.0f};
};

struct Node {
    std::string name;
    glm::mat4 transform{1.0f};

    std::vector<Node> children;
};