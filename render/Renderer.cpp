#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"
#include "CONSTANTS.h"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>

namespace {
    constexpr auto getScale = [](glm::vec3 min, glm::vec3 max) {
        glm::vec3 size = max - min;

        return glm::vec3(
            size.x > 1e-5f ? 1.0f / size.x : 1.0f,
            size.y > 1e-5f ? 1.0f / size.y : 1.0f,
            size.z > 1e-5f ? 1.0f / size.z : 1.0f
        );
    };

    constexpr auto getTranslate = [](glm::vec3 min, glm::vec3 max) {
        return -(min + max) / 2.0f;
    };

    // Bounds of the walking surface after rotating the OBJ flat about X.
    constexpr glm::vec3 bedroomFloorMin(0.0f, 0.0f, -5.963127f);
    constexpr glm::vec3 bedroomFloorMax(5.963386f, 0.0f, 0.0f);

    constexpr glm::vec3 kitchenFloorMin(-3.0f, -4.887620e-7f, -3.0f);
    constexpr glm::vec3 kitchenFloorMax( 3.0f,  4.887620e-7f,  3.0f);
}

Shader* shader;

Model* kitchenFloorModel;
Model* bedroomFloorModel;

void init_renderer() {
    kitchenFloorModel = new Model("models/kitchen-floor/floor.obj");
    bedroomFloorModel = new Model("models/bedroom-floor/floor.obj");

    shader = new Shader("render/shaders/VertexShader.glsl", "render/shaders/FragSheder.glsl");
}

void render() {
    Object kitchenFloor(kitchenFloorModel);
    Object bedroomFloor(bedroomFloorModel);

    shader->use();

    glm::mat4 view = glm::lookAt(
        position, 
        position + forward, 
        glm::vec3(0, 1, 0)
    );
    glm::mat4 projection = glm::perspective(
        glm::radians(60.0f),
        SCREEN_WIDTH / SCREEN_HEIGHT,
        1.0f, 3000.0f
    );

    shader->setMat4("view", view);
    shader->setMat4("projection", projection);

    glm::vec3 size(ROOM_SIZE, 1.0f, ROOM_SIZE);

    glm::vec3 kitchenScale = getScale(kitchenFloorMin, kitchenFloorMax) * size;
    glm::vec3 kitchenTranslate = getTranslate(kitchenFloorMin, kitchenFloorMax) * kitchenScale;
    kitchenFloor.setScale(kitchenScale);
    kitchenFloor.setRotation(glm::vec3(0.0f));
    kitchenFloor.setPosition(kitchenTranslate + glm::vec3(ROOM_SIZE / 2.0f, 0, ROOM_SIZE / 2.0f));

    glm::vec3 bedroomScale = getScale(bedroomFloorMin, bedroomFloorMax) * size;
    glm::vec3 bedroomTranslate = getTranslate(bedroomFloorMin, bedroomFloorMax) * bedroomScale;
    bedroomFloor.setScale(glm::vec3(bedroomScale.x, bedroomScale.z, bedroomScale.y));
    bedroomFloor.setRotation(glm::vec3(-90.0f, 0.0f, 0.0f));
    bedroomFloor.setPosition(bedroomTranslate + glm::vec3(ROOM_SIZE / 2.0f, 0, ROOM_SIZE * 1.5f));

    kitchenFloor.draw(*shader);
    bedroomFloor.draw(*shader);
}


void exterminate() {
    kitchenFloorModel->exterminate();
    bedroomFloorModel->exterminate();
}
