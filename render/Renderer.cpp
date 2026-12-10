#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"
#include "CONSTANTS.h"
#include "Player.h"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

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

static glm::mat4 get_view() {
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const glm::vec3 center(SCENE_HALF_SIZE, SCENE_HEIGHT / 2.0f, SCENE_HALF_SIZE);
    const float far_away = SCENE_HALF_SIZE * 2.0f;

    glm::vec3 eye = position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
    
    switch (camera_view) {
        case CameraView::FIRST_PERSON:
            return glm::lookAt(eye, eye + forward, up);

        case CameraView::THIRD_PERSON: {
            glm::vec3 right = glm::normalize(glm::cross(forward, up));

            glm::vec3 cam = eye - forward * TP_DISTANCE + up * TP_HEIGHT + right * TP_SHOULDER;
            cam.y = std::max(cam.y, 10.0f); // prevent camera from going below ground when you look up

            return glm::lookAt(cam, eye + right * TP_SHOULDER, up);
        }

        case CameraView::TOP:
            return glm::lookAt(glm::vec3(SCENE_HALF_SIZE, far_away, SCENE_HALF_SIZE), glm::vec3(SCENE_HALF_SIZE, 0.0f, SCENE_HALF_SIZE), glm::vec3(0.0f, 0.0f, -1.0f));

        case CameraView::FRONT:
            return glm::lookAt(center + glm::vec3(0.0f, 0.0f, far_away), center, up);

        case CameraView::SIDE:
            return glm::lookAt(center + glm::vec3(far_away, 0.0f, 0.0f), center, up);

        default:
            return glm::mat4(1.0f);
    }
}

static glm::mat4 get_projection() {
    if (camera_view == CameraView::FIRST_PERSON || camera_view == CameraView::THIRD_PERSON)
        return glm::perspective(glm::radians(FOV), aspect_ratio, 1.0f, 3000.0f);

    float need_half_h = (camera_view == CameraView::TOP) ? SCENE_HALF_SIZE : (SCENE_HEIGHT / 2.0f);

    float half_h = std::max(need_half_h, SCENE_HALF_SIZE / aspect_ratio);
    float half_w = half_h * aspect_ratio;

    return glm::ortho(-half_w, half_w, -half_h, half_h, 1.0f, 3000.0f);
}

void init_renderer() {
    kitchenFloorModel = new Model("models/kitchen-floor/floor.obj");
    bedroomFloorModel = new Model("models/bedroom-floor/floor.obj");
    init_player();

    shader = new Shader("render/shaders/VertexShader.glsl", "render/shaders/FragSheder.glsl");
}

void render() {
    Object kitchenFloor(kitchenFloorModel);
    Object bedroomFloor(bedroomFloorModel);

    shader->use();

    glm::mat4 view = get_view();
    glm::mat4 projection = get_projection();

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
    draw_player(*shader);
}


void exterminate() {
    kitchenFloorModel->exterminate();
    bedroomFloorModel->exterminate();
    exterminate_player();
}
