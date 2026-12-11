#pragma once

#include "render/AnimationTypes.h"

#include <assimp/scene.h>

class Bone {
  public:
    Bone(const std::string& name, int id, const aiNodeAnim* channel);

    glm::mat4 getLocalTransform(float animationTime) const;

    const std::string& getName() const;
    int getID() const;

  private:
    std::string name;
    int id;

    std::vector<PositionKey> positions;
    std::vector<RotationKey> rotations;
    std::vector<ScaleKey> scales;

    glm::mat4 interpolatePosition(float animationTime) const;
    glm::mat4 interpolateRotation(float animationTime) const;
    glm::mat4 interpolateScale(float animationTime) const;

    float getScaleFactor(float previousTime, float nextTime, float animationTime) const;
};

glm::mat4 Bone::interpolateRotation(float animationTime) const {
    if (rotations.size() == 1) {
        return glm::mat4_cast(
            glm::normalize(rotations[0].rotation)
        );
    }

    size_t i = getKeyIndex(rotations, animationTime);

    const auto& a = rotations[i];
    const auto& b = rotations[i + 1];

    float factor = getScaleFactor(a.time, b.time, animationTime);

    glm::quat rotation = glm::slerp(
        a.rotation,
        b.rotation,
        factor
    );

    return glm::mat4_cast(glm::normalize(rotation));
}