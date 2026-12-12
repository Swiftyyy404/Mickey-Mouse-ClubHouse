#pragma once

#include <render/Model.h>

class Object {
  public:
    Object(Model* model);

    void setPosition(glm::vec3 _pos);
    void setRotation(glm::vec3 _rotation);
    void setScale(glm::vec3 _scale);
    glm::vec3 getMin() const;
    glm::vec3 getMax() const;

    void draw(Shader& shader);

  private:
    glm::mat4 getTransform() const;

    Model* model;

    glm::vec3 pos{0.0f};
    glm::vec3 rotation{1.0f, 0.0f, 0.0f};
    glm::vec3 scale{1.0f};
};