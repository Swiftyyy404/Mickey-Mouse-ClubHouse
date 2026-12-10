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

    constexpr glm::vec3 bedroomFloorMin(0.0f, 0.0f, -5.963127f);
    constexpr glm::vec3 bedroomFloorMax(5.963386f, 0.0f, 0.0f);

    constexpr glm::vec3 kitchenFloorMin(-3.0f, -4.887620e-7f, -3.0f);
    constexpr glm::vec3 kitchenFloorMax( 3.0f,  4.887620e-7f,  3.0f);

    constexpr glm::vec3 kitchenStoveMin(-0.000001f, 0.0f, -0.390130f);
    constexpr glm::vec3 kitchenStoveMax(0.711217f, 1.665743f, 0.390130f);

    constexpr glm::vec3 kitchenCounterMin(-1.180000f, -1.709653f, -3.410000f);
    constexpr glm::vec3 kitchenCounterMax(1.195272f, 2.488498f, 3.410000f);

    constexpr glm::vec3 kitchenTableMin(-1.289140f, 0.0f, -0.556311f);
    constexpr glm::vec3 kitchenTableMax(1.289140f, 0.862582f, 0.556311f);

    constexpr glm::vec3 kitchenChairMin(-0.239114f, 0.023896f, -0.279995f);
    constexpr glm::vec3 kitchenChairMax(0.250050f, 1.008020f, 0.202671f);
}

Shader* shader;

Model* kitchenFloorModel;
Model* bedroomFloorModel;
Model* kitchenStoveModel;
Model* kitchenCounterModel;
Model* kitchenTableModel;
Model* kitchenChairModel;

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
    kitchenStoveModel = new Model("models/stove/stove.obj");
    kitchenCounterModel = new Model("models/kitchen-counter/counter.obj");
    kitchenTableModel = new Model("models/wooden-table/table.obj");
    kitchenChairModel = new Model("models/dining-chair/chair.obj");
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
    kitchenFloor.draw(*shader);

    glm::vec3 bedroomScale = getScale(bedroomFloorMin, bedroomFloorMax) * size;
    glm::vec3 bedroomTranslate = getTranslate(bedroomFloorMin, bedroomFloorMax) * bedroomScale;
    bedroomFloor.setScale(glm::vec3(bedroomScale.x, bedroomScale.z, bedroomScale.y));
    bedroomFloor.setRotation(glm::vec3(-90.0f, 0.0f, 0.0f));
    bedroomFloor.setPosition(bedroomTranslate + glm::vec3(ROOM_SIZE / 2.0f, 0, ROOM_SIZE * 1.5f));
    bedroomFloor.draw(*shader);

    Object kitchenStove(kitchenStoveModel);
    const glm::vec3 stoveFit = getScale(kitchenStoveMin, kitchenStoveMax) * KITCHEN_STOVE_SIZE;
    const float stoveScale = std::min(stoveFit.x, stoveFit.z);
    glm::vec3 stoveTranslate = getTranslate(kitchenStoveMin, kitchenStoveMax) * stoveScale;
    stoveTranslate.y = -kitchenStoveMin.y * stoveScale;
    kitchenStove.setScale(glm::vec3(stoveScale));
    kitchenStove.setRotation(glm::vec3(0.0f));
    kitchenStove.setPosition(KITCHEN_STOVE_POSITION + stoveTranslate);
    kitchenStove.draw(*shader);

    Object kitchenCounter(kitchenCounterModel);
    const glm::vec3 counterFit = getScale(kitchenCounterMin, kitchenCounterMax) * KITCHEN_COUNTER_SIZE;
    const float counterScale = std::min(counterFit.x, counterFit.z);
    glm::vec3 counterTranslate = getTranslate(kitchenCounterMin, kitchenCounterMax) * counterScale;
    counterTranslate.y = -kitchenCounterMin.y * counterScale;
    kitchenCounter.setScale(glm::vec3(counterScale));
    kitchenCounter.setRotation(glm::vec3(0.0f));
    kitchenCounter.setPosition(KITCHEN_COUNTER_POSITION + counterTranslate);
    kitchenCounter.draw(*shader);

    Object kitchenTable(kitchenTableModel);
    const glm::vec3 tableFit = getScale(kitchenTableMin, kitchenTableMax) * KITCHEN_TABLE_SIZE;
    const float tableScale = std::min(tableFit.x, tableFit.z);
    glm::vec3 tableTranslate = getTranslate(kitchenTableMin, kitchenTableMax) * tableScale;
    tableTranslate.y = -kitchenTableMin.y * tableScale;
    kitchenTable.setScale(glm::vec3(tableScale));
    kitchenTable.setRotation(glm::vec3(0.0f));
    kitchenTable.setPosition(KITCHEN_TABLE_POSITION + tableTranslate);
    kitchenTable.draw(*shader);

    Object kitchenChair(kitchenChairModel);
    const glm::vec3 chairFit = getScale(kitchenChairMin, kitchenChairMax) * KITCHEN_CHAIR_SIZE;
    const float chairScale = std::min(chairFit.x, chairFit.z);
    glm::vec3 chairTranslate = getTranslate(kitchenChairMin, kitchenChairMax) * chairScale;
    chairTranslate.y = -kitchenChairMin.y * chairScale;
    kitchenChair.setScale(glm::vec3(chairScale));
    kitchenChair.setRotation(glm::vec3(0.0f, 180.0f, 0.0f));
    kitchenChair.setPosition(KITCHEN_CHAIR_POSITION + chairTranslate);
    kitchenChair.draw(*shader);

    draw_player(*shader);
}


void exterminate() {
    kitchenFloorModel->exterminate();
    bedroomFloorModel->exterminate();
    kitchenStoveModel->exterminate();
    kitchenCounterModel->exterminate();
    kitchenTableModel->exterminate();
    kitchenChairModel->exterminate();
    delete kitchenStoveModel;
    delete kitchenCounterModel;
    delete kitchenTableModel;
    delete kitchenChairModel;
    exterminate_player();
}
