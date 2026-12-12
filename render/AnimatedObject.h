#pragma once

#include "render/AnimatedModel.h"
#include "utils/Animator.h"

class AnimatedObject {
  public:
    AnimatedObject(AnimatedModel* model, int interactionClip = 0);

    void setPosition(glm::vec3 _pos);
    void setRotation(glm::vec3 _rotation);
    void setScale(glm::vec3 _scale);

    glm::vec3 getCenter() const;
    float getBoundingRadius() const;
    void setInteractionCameraSide(glm::vec3 side);
    glm::vec3 getInteractionCameraSide() const;
    void playInteractionAnimation();
    void playAnimation(int index, bool loop = false);
    void stopAnimation();
    bool isPlaying() const;

    void updateFrame(float dt);
    void draw(Shader& shader);

  private:
    glm::mat4 getTransform() const;

    AnimatedModel* model;
    int interactionClip;
    Animator animator;
    int clip = 0;

    glm::vec3 pos{0.0f};
    glm::vec3 rotation{0.0f};
    glm::vec3 scale{1.0f};
    glm::vec3 interactionCameraSide{0.0f, 0.0f, 1.0f};
};