#pragma once

#include "render/Animation.h"

#include <vector>

class Animator {
  public:
    Animator(const Animation* animation = nullptr);

    void playAnimation(const Animation* animation, bool loop = false);
    void stopAnimation();

    void updateFrame(float dt);

    bool isPlaying() const;

    const std::vector<glm::mat4>& getFinalBoneMatrices() const;

  private:
    const Animation* currentAnimation = nullptr;

    float currentTime = 0.0f;

    bool playing = false;
    bool looping = false;

    std::vector<glm::mat4> finalBoneMatrices;

    void calculatePose();

    void calculateBoneTransform(
        const Node& node,
        const glm::mat4& parentTransform
    );
};