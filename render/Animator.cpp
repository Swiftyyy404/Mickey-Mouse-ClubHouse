#include "render/Animator.h"

#include <algorithm>
#include <cmath>

Animator::Animator(const Animation* animation) {
    if (animation) {
        playAnimation(animation);
    }
}

void Animator::playAnimation(const Animation* animation, bool loop) {
    currentAnimation = animation;
    currentTime = 0.0f;
    looping = loop;
    playing = animation != nullptr;
    finalBoneMatrices.clear();

    if (currentAnimation) {
        finalBoneMatrices.resize(currentAnimation->getBoneInfoMap().size(), glm::mat4(1.0f));
        calculatePose();
    }
}

void Animator::stopAnimation() {
    playing = false;
}

void Animator::updateFrame(float dt) {
    if (!playing || !currentAnimation) {
        return;
    }

    currentTime += dt * currentAnimation->getTicksPerSecond();
    const float duration = currentAnimation->getDuration();

    if (duration <= 0.0f) {
        currentTime = 0.0f;
        playing = false;
    } else if (currentTime >= duration) {
        if (looping) {
            currentTime = std::fmod(currentTime, duration);
        } else {
            currentTime = duration;
            playing = false;
        }
    }

    calculatePose();
}

bool Animator::isPlaying() const {
    return playing;
}

const std::vector<glm::mat4>& Animator::getFinalBoneMatrices() const {
    return finalBoneMatrices;
}

void Animator::calculatePose() {
    std::fill(finalBoneMatrices.begin(), finalBoneMatrices.end(), glm::mat4(1.0f));
    calculateBoneTransform(currentAnimation->getRootNode(), glm::mat4(1.0f));
}

void Animator::calculateBoneTransform(const Node& node, const glm::mat4& parentTransform) {
    glm::mat4 nodeTransform = node.transform;
    const Bone* bone = currentAnimation->findBone(node.name);

    if (bone) {
        nodeTransform = bone->getLocalTransform(currentTime);
    }

    glm::mat4 globalTransform = parentTransform * nodeTransform;
    nodeTransforms[node.name] = globalTransform;
    const auto& boneInfoMap = currentAnimation->getBoneInfoMap();
    auto boneInfo = boneInfoMap.find(node.name);

    if (boneInfo != boneInfoMap.end()) {
        finalBoneMatrices.at(boneInfo->second.id) = globalTransform * boneInfo->second.offset;
    }

    for (const Node& child : node.children) {
        calculateBoneTransform(child, globalTransform);
    }
}
