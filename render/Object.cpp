#include "Object.h"
#include "utils/Bounds.h"

#include <glm/gtc/matrix_transform.hpp>

Object::Object(Model* model) {
    this->model = model;
}

void Object::setPosition(glm::vec3 _pos) {
    pos = _pos;
}

void Object::setRotation(glm::vec3 _rotation) {
    rotation = _rotation;
}

void Object::setScale(glm::vec3 _scale) {
    scale = _scale;
}

glm::vec3 Object::getMin() const {
    return transformBounds(model->getMin(), model->getMax(), getTransform()).first;
}

glm::vec3 Object::getMax() const {
    return transformBounds(model->getMin(), model->getMax(), getTransform()).second;
}

glm::mat4 Object::getTransform() const {
    glm::mat4 mat(1.0f);

    mat = glm::translate(mat, pos);

    mat = glm::rotate(mat, glm::radians(rotation.x), glm::vec3(1, 0, 0));
    mat = glm::rotate(mat, glm::radians(rotation.y), glm::vec3(0, 1, 0));
    mat = glm::rotate(mat, glm::radians(rotation.z), glm::vec3(0, 0, 1));

    return glm::scale(mat, scale);
}

void Object::draw(Shader& shader) {
    shader.setMat4("model", getTransform());

    model->draw(shader);
}