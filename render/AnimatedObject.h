#pragma once

#include "render/AnimatedModel.h"
#include "render/Animator.h"

class AnimatedObject {
  public:
    AnimatedObject(AnimatedModel* model);

    void setPosition(glm::vec3 _pos);
    void setRotation(glm::vec3 _rotation);
    void setScale(glm::vec3 _scale);

    void playAnimation(int index, bool loop = false);
    void stopAnimation();
    bool isPlaying() const;

    void updateFrame(float dt);
    void draw(Shader& shader);

  private:
    AnimatedModel* model;
    Animator animator;
    int clip = 0;

    glm::vec3 pos{0.0f};
    glm::vec3 rotation{0.0f};
    glm::vec3 scale{1.0f};
};