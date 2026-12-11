#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"
#include "CONSTANTS.h"
#include "Player.h"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>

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

    constexpr glm::vec3 bedroomLampMin(-9.056235f, -0.000001f, -9.056267f);
    constexpr glm::vec3 bedroomLampMax(9.056243f, 47.528657f, 9.056207f);

    constexpr glm::vec3 bedroomTableMin(-68.385160f, -0.108752f, -46.664089f);
    constexpr glm::vec3 bedroomTableMax(68.385175f, 113.592402f, 5.245422f);
    constexpr float bedroomTableTop = 100.235954f;

    constexpr glm::vec3 bedroomBedFrameMin(-457.051009f, 0.0f, -1003.275037f);
    constexpr glm::vec3 bedroomBedFrameMax(447.605997f, 1201.483965f, 998.450994f);

    constexpr glm::vec3 bedroomTvMin(-0.936947f, -0.295783f, -1.574701f);
    constexpr glm::vec3 bedroomTvMax(0.783448f, 1.351647f, 0.126943f);

    constexpr float roomDoorwayHalfWidth = 115.0f;
    constexpr float roomDoorwayHeight = 225.0f;
    constexpr float roomDoorwayDepth = 14.0f;
}

Shader* shader;

Model* emptyRoomModel;
Model* kitchenFloorModel;
Model* bedroomFloorModel;
Model* kitchenStoveModel;
Model* kitchenCounterModel;
Model* kitchenTableModel;
Model* kitchenChairModel;
Model* bedroomLampModel;
Model* bedroomTableModel;
Model* bedroomBedFrameModel;
Model* bedroomTvModel;

static glm::mat4 get_view() {
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const glm::vec3 center = glm::vec3(SCENE_HALF_SIZE, SCENE_HEIGHT / 2.0f, SCENE_HALF_SIZE) + room_offset();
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
            return glm::lookAt(glm::vec3(SCENE_HALF_SIZE, far_away, SCENE_HALF_SIZE) + room_offset(), glm::vec3(SCENE_HALF_SIZE, 0.0f, SCENE_HALF_SIZE) + room_offset(), glm::vec3(0.0f, 0.0f, -1.0f));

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
    emptyRoomModel = new Model("models/empty-room/EmptyRoom.obj");
    kitchenFloorModel = new Model("models/kitchen-floor/floor.obj");
    bedroomFloorModel = new Model("models/bedroom-floor/floor.obj");
    kitchenStoveModel = new Model("models/stove/stove.obj");
    kitchenCounterModel = new Model("models/kitchen-counter/counter.obj");
    kitchenTableModel = new Model("models/wooden-table/table.obj");
    kitchenChairModel = new Model("models/dining-chair/chair.obj");
    bedroomLampModel = new Model("models/lamp/lamp.obj");
    bedroomTableModel = new Model("models/wooden-table/wooden-table.obj");
    bedroomBedFrameModel = new Model("models/bed-frame/frame.obj");
    bedroomTvModel = new Model("models/TV/tv.obj");
    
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
    shader->setBool("roomWalls", false);
    shader->setBool("roomDoorway", false);

    glm::vec3 size(ROOM_SIZE, 1.0f, ROOM_SIZE);

    const glm::vec3 bedroomTableFit = getScale(bedroomTableMin, bedroomTableMax) * BEDROOM_TABLE_SIZE;
    const float bedroomTableScale = std::min({bedroomTableFit.x, bedroomTableFit.y, bedroomTableFit.z});
    glm::vec3 bedroomTableTranslate = getTranslate(bedroomTableMin, bedroomTableMax) * bedroomTableScale;
    bedroomTableTranslate.y = -bedroomTableMin.y * bedroomTableScale;
    const float tabletopY = BEDROOM_TABLE_POSITION.y + bedroomTableTranslate.y + bedroomTableTop * bedroomTableScale;

    const glm::vec3 lampFit = getScale(bedroomLampMin, bedroomLampMax) * BEDROOM_LAMP_SIZE;
    const float lampScale = std::min(lampFit.x, lampFit.z);
    glm::vec3 lampTranslate = getTranslate(bedroomLampMin, bedroomLampMax) * lampScale;
    lampTranslate.y = tabletopY - bedroomLampMin.y * lampScale;
    const glm::vec3 lampPosition = BEDROOM_LAMP_POSITION + lampTranslate;

    const float time = static_cast<float>(glfwGetTime());
    const float pointPulse = 0.7f + 0.3f * std::sin(time * 1.4f);
    const float lampPulse = 0.6f + 0.4f * std::sin(time * 2.1f);
    shader->setVec3("viewPosition", glm::vec3(glm::inverse(view)[3]));
    shader->setVec3("objectColor", glm::vec3(1.0f));

    shader->setVec3("directionalLight.direction", glm::normalize(glm::vec3(-0.35f, -1.0f, -0.25f)));
    shader->setVec3("directionalLight.ambient", glm::vec3(0.12f, 0.14f, 0.18f));
    shader->setVec3("directionalLight.diffuse", glm::vec3(0.38f, 0.43f, 0.54f));
    shader->setVec3("directionalLight.specular", glm::vec3(0.24f));

    shader->setVec3("pointLight.position", glm::vec3(SCENE_HALF_SIZE, SCENE_HEIGHT - 30.0f, SCENE_HALF_SIZE) + room_offset());
    shader->setVec3("pointLight.ambient", glm::vec3(0.035f, 0.025f, 0.018f) * pointPulse);
    shader->setVec3("pointLight.diffuse", glm::vec3(1.0f, 0.76f, 0.52f) * pointPulse);
    shader->setVec3("pointLight.specular", glm::vec3(0.8f, 0.65f, 0.45f) * pointPulse);
    shader->setFloat("pointLight.constant", 1.0f);
    shader->setFloat("pointLight.linear", 0.0010f);
    shader->setFloat("pointLight.quadratic", 0.0000015f);

    const glm::vec3 spotPosition = (current_room == Room::KITCHEN)
        ? KITCHEN_TABLE_POSITION + glm::vec3(0.0f, SCENE_HEIGHT - 30.0f, 0.0f)          // hanging light over the kitchen table
        : lampPosition + glm::vec3(0.0f, bedroomLampMax.y * lampScale * 0.8f, 0.0f);    // bedroom lamp
    shader->setVec3("spotLight.position", spotPosition);
    shader->setVec3("spotLight.direction", glm::vec3(0.0f, -1.0f, 0.0f));
    shader->setVec3("spotLight.ambient", glm::vec3(0.018f, 0.012f, 0.006f) * lampPulse);
    shader->setVec3("spotLight.diffuse", glm::vec3(1.0f, 0.68f, 0.34f) * lampPulse);
    shader->setVec3("spotLight.specular", glm::vec3(0.9f, 0.65f, 0.36f) * lampPulse);
    shader->setFloat("spotLight.constant", 1.0f);
    shader->setFloat("spotLight.linear", 0.0015f);
    shader->setFloat("spotLight.quadratic", 0.000003f);
    shader->setFloat("spotLight.cutOff", std::cos(glm::radians(24.0f)));
    shader->setFloat("spotLight.outerCutOff", std::cos(glm::radians(38.0f)));
    shader->setVec3("doorwayCenter", glm::vec3(SCENE_HALF_SIZE, 0.0f, ROOM_SIZE));
    shader->setFloat("doorwayHalfWidth", roomDoorwayHalfWidth);
    shader->setFloat("doorwayHeight", roomDoorwayHeight);
    shader->setFloat("doorwayDepth", roomDoorwayDepth);
    shader->setFloat("roomHeight", SCENE_HEIGHT);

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

    Object roomWalls(emptyRoomModel);
    roomWalls.setScale(glm::vec3(ROOM_SIZE / 10.0f, SCENE_HEIGHT / 10.0f, ROOM_SIZE / 10.0f));
    roomWalls.setRotation(glm::vec3(0.0f));
    shader->setBool("roomWalls", true);
    shader->setBool("roomDoorway", true);
    shader->setVec3("objectColor", glm::vec3(0.72f, 0.62f, 0.49f));
    roomWalls.setPosition(glm::vec3(SCENE_HALF_SIZE, 1.15f, SCENE_HALF_SIZE));
    roomWalls.draw(*shader);

    shader->setVec3("objectColor", glm::vec3(0.48f, 0.61f, 0.72f));
    roomWalls.setPosition(glm::vec3(SCENE_HALF_SIZE, 1.15f, ROOM_SIZE * 1.5f));
    roomWalls.draw(*shader);
    shader->setBool("roomWalls", false);
    shader->setBool("roomDoorway", false);
    shader->setVec3("objectColor", glm::vec3(1.0f));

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

    Object bedroomTable(bedroomTableModel);
    bedroomTable.setScale(glm::vec3(bedroomTableScale));
    bedroomTable.setRotation(glm::vec3(0.0f));
    bedroomTable.setPosition(BEDROOM_TABLE_POSITION + bedroomTableTranslate);
    bedroomTable.draw(*shader);

    Object bedroomLamp(bedroomLampModel);
    bedroomLamp.setScale(glm::vec3(lampScale));
    bedroomLamp.setRotation(glm::vec3(0.0f));
    bedroomLamp.setPosition(BEDROOM_LAMP_POSITION + lampTranslate);
    bedroomLamp.draw(*shader);

    Object bedroomBedFrame(bedroomBedFrameModel);
    const glm::vec3 bedFrameFit = getScale(bedroomBedFrameMin, bedroomBedFrameMax) * BEDROOM_BED_FRAME_SIZE;
    const float bedFrameScale = std::min(bedFrameFit.x, bedFrameFit.z);
    glm::vec3 bedFrameTranslate = getTranslate(bedroomBedFrameMin, bedroomBedFrameMax) * bedFrameScale;
    bedFrameTranslate.y = -bedroomBedFrameMin.y * bedFrameScale;
    bedroomBedFrame.setScale(glm::vec3(bedFrameScale));
    bedroomBedFrame.setRotation(glm::vec3(0.0f, 180.0f, 0.0f));
    bedroomBedFrame.setPosition(BEDROOM_BED_FRAME_POSITION + bedFrameTranslate);
    bedroomBedFrame.draw(*shader);

    Object bedroomTv(bedroomTvModel);
    const glm::vec3 tvFit = getScale(bedroomTvMin, bedroomTvMax) * BEDROOM_TV_SIZE;
    const float tvScale = std::min(tvFit.x, tvFit.z);
    glm::vec3 tvTranslate = getTranslate(bedroomTvMin, bedroomTvMax) * tvScale;
    tvTranslate.y = -bedroomTvMin.y * tvScale;
    bedroomTv.setScale(glm::vec3(tvScale));
    bedroomTv.setRotation(glm::vec3(0.0f, 4.953257f, 0.0f));
    bedroomTv.setPosition(BEDROOM_TV_POSITION + tvTranslate);
    bedroomTv.draw(*shader);
    draw_player(*shader);
}


void exterminate() {
    emptyRoomModel->exterminate();
    delete emptyRoomModel;
    kitchenFloorModel->exterminate();
    bedroomFloorModel->exterminate();
    kitchenStoveModel->exterminate();
    kitchenCounterModel->exterminate();
    kitchenTableModel->exterminate();
    kitchenChairModel->exterminate();
    bedroomLampModel->exterminate();
    bedroomTableModel->exterminate();
    bedroomBedFrameModel->exterminate();
    bedroomTvModel->exterminate();
    delete kitchenStoveModel;
    delete kitchenCounterModel;
    delete kitchenTableModel;
    delete kitchenChairModel;
    delete bedroomLampModel;
    delete bedroomTableModel;
    delete bedroomBedFrameModel;
    delete bedroomTvModel;
    exterminate_player();
}
