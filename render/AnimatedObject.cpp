#include "render/AnimatedObject.h"

#include <glm/gtc/matrix_transform.hpp>

#include <stdexcept>
#include <string>

namespace {
    constexpr int MAX_BONES = 60;
}

AnimatedObject::AnimatedObject(AnimatedModel* model, int interactionClip)
    : model(model), interactionClip(interactionClip) {

    if (!model) {
        throw std::invalid_argument("Invalid animated model");
    }

    if (model->getAnimations().empty()) {
        throw std::runtime_error("Model contains no animations");
    }

    animator.playAnimation(&model->getAnimations()[0]);
    animator.stopAnimation();
}

void AnimatedObject::setPosition(glm::vec3 _pos) {
    pos = _pos;
}

void AnimatedObject::setRotation(glm::vec3 _rotation) {
    rotation = _rotation;
}

void AnimatedObject::setScale(glm::vec3 _scale) {
    scale = _scale;
}

glm::vec3 AnimatedObject::getCenter() const {
    const glm::vec3 center = (model->getMin() + model->getMax()) * 0.5f;
    return glm::vec3(getTransform() * glm::vec4(center, 1.0f));
}

float AnimatedObject::getBoundingRadius() const {
    const glm::vec3 size = (model->getMax() - model->getMin()) * scale;
    return 0.5f * glm::length(size);
}

void AnimatedObject::setInteractionCameraSide(glm::vec3 side) {
    interactionCameraSide = glm::normalize(side);
}

glm::vec3 AnimatedObject::getInteractionCameraSide() const {
    return interactionCameraSide;
}

void AnimatedObject::playInteractionAnimation() {
    playAnimation(interactionClip);
}

void AnimatedObject::playAnimation(int index, bool loop) {
    const auto& animations = model->getAnimations();

    animator.playAnimation(&animations.at(index), loop);
    clip = index;
}

void AnimatedObject::stopAnimation() {
    animator.stopAnimation();
}

bool AnimatedObject::isPlaying() const {
    return animator.isPlaying();
}

void AnimatedObject::updateFrame(float dt) {
    animator.updateFrame(dt);
}

glm::mat4 AnimatedObject::getTransform() const {
    glm::mat4 mat(1.0f);

    mat = glm::translate(mat, pos);
    mat = glm::rotate(mat, glm::radians(rotation.x), glm::vec3(1, 0, 0));
    mat = glm::rotate(mat, glm::radians(rotation.y), glm::vec3(0, 1, 0));
    mat = glm::rotate(mat, glm::radians(rotation.z), glm::vec3(0, 0, 1));
    return glm::scale(mat, scale);
}

void AnimatedObject::draw(Shader& shader) {
    shader.setMat4("model", getTransform());

    const auto& matrices = animator.getFinalBoneMatrices();

    if (matrices.size() > MAX_BONES) {
        throw std::runtime_error("Too many bone matrices");
    }

    shader.setInt("boneCount", static_cast<int>(matrices.size()));

    for (size_t i = 0; i < matrices.size(); i++) {
        shader.setMat4(
            "finalBoneMatrices[" + std::to_string(i) + "]",
            matrices[i]
        );
    }

    model->draw(shader, animator.getNodeTransforms(), clip, animator.getTime());
}