#include "render/Bone.h"

#include <glm/gtc/matrix_transform.hpp>

#include <stdexcept>
#include <algorithm>

namespace {
    template<typename Key>
    size_t getKeyIndex(const std::vector<Key>& keys, float animationTime) {
        for (size_t i = 0; i + 1 < keys.size(); i++) {
            if (animationTime < keys[i + 1].time) {
                return i;
            }
        }

        return keys.size() - 2;
    }
}

Bone::Bone(const std::string& name, int id, const aiNodeAnim* channel) : name(name), id(id) {
    for (unsigned int i = 0; i < channel->mNumPositionKeys; i++) {
        const auto& key = channel->mPositionKeys[i];

        positions.push_back({
            static_cast<float>(key.mTime),
            glm::vec3(key.mValue.x, key.mValue.y, key.mValue.z)
        });
    }

    for (unsigned int i = 0; i < channel->mNumRotationKeys; i++) {
        const auto& key = channel->mRotationKeys[i];

        rotations.push_back({
            static_cast<float>(key.mTime),
            glm::quat(
                key.mValue.w,
                key.mValue.x,
                key.mValue.y,
                key.mValue.z
            )
        });
    }

    for (unsigned int i = 0; i < channel->mNumScalingKeys; i++) {
        const auto& key = channel->mScalingKeys[i];

        scales.push_back({
            static_cast<float>(key.mTime),
            glm::vec3(key.mValue.x, key.mValue.y, key.mValue.z)
        });
    }

    if (positions.empty() || rotations.empty() || scales.empty()) {
        throw std::runtime_error("Incomplete animation channel: " + name);
    }
}

float Bone::getScaleFactor(float previousTime, float nextTime, float animationTime) const {
    if (nextTime <= previousTime) {
        return 0.0f;
    }

    return std::clamp(
        (animationTime - previousTime) /
        (nextTime - previousTime),
        0.0f,
        1.0f
    );
}

glm::mat4 Bone::interpolatePosition(float animationTime) const {
    if (positions.size() == 1) {
        return glm::translate(
            glm::mat4(1.0f),
            positions[0].position
        );
    }

    size_t i = getKeyIndex(positions, animationTime);

    const auto& a = positions[i];
    const auto& b = positions[i + 1];

    float factor = getScaleFactor(a.time, b.time, animationTime);

    glm::vec3 position = glm::mix(a.position, b.position, factor);

    return glm::translate(glm::mat4(1.0f), position);
}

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

glm::mat4 Bone::interpolateScale(float animationTime) const {
    if (scales.size() == 1) {
        return glm::scale(
            glm::mat4(1.0f),
            scales[0].scale
        );
    }

    size_t i = getKeyIndex(scales, animationTime);

    const auto& a = scales[i];
    const auto& b = scales[i + 1];

    float factor = getScaleFactor(a.time, b.time, animationTime);

    glm::vec3 scale = glm::mix(a.scale, b.scale, factor);

    return glm::scale(glm::mat4(1.0f), scale);
}

glm::mat4 Bone::getLocalTransform(float animationTime) const {
    glm::mat4 T = interpolatePosition(animationTime);
    glm::mat4 R = interpolateRotation(animationTime);
    glm::mat4 S = interpolateScale(animationTime);

    return T * R * S;
}

const std::string& Bone::getName() const {
    return name;
}

int Bone::getID() const {
    return id;
}
