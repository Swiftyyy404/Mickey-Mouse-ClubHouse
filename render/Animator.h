#pragma once

#include "render/Animation.h"

#include <vector>
#include <unordered_map>

class Animator {
  public:
    Animator(const Animation* animation = nullptr);

    void playAnimation(const Animation* animation, bool loop = false);
    void stopAnimation();

    void updateFrame(float dt);

    bool isPlaying() const;
    float getTime() const { return currentTime; }
    const std::unordered_map<std::string, glm::mat4>& getNodeTransforms() const { return nodeTransforms; }

    const std::vector<glm::mat4>& getFinalBoneMatrices() const;

  private:
    const Animation* currentAnimation = nullptr;

    float currentTime = 0.0f;

    bool playing = false;
    bool looping = false;

    std::vector<glm::mat4> finalBoneMatrices;
    std::unordered_map<std::string, glm::mat4> nodeTransforms;

    void calculatePose();

    void calculateBoneTransform(
        const Node& node,
        const glm::mat4& parentTransform
    );
};