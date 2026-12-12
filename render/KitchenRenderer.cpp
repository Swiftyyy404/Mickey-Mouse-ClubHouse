#include "KitchenRenderer.h"
#include <glm/gtc/matrix_transform.hpp>
#include "AnimatedObject.h"
#include "Object.h"
#include "CONSTANTS.h"
#include "State.h"

#include <render/Renderer.h>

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
        glm::vec3 offset = -(min + max) / 2.0f;
        offset.y = -min.y;
        return offset;
    };

    AnimatedModel* ovenModel;
    AnimatedModel* trashCanModel;
    AnimatedModel* fridgeModel;
    AnimatedModel* cabinetModel;

    AnimatedObject* oven;
    AnimatedObject* trashCan;
    AnimatedObject* fridge;
    AnimatedObject* cabinet;

    Model* kitchenFloorModel;
    Model* kitchenStoveModel;
    Model* kitchenCounterModel;
    Model* kitchenTableModel;
    Model* kitchenChairModel;

    Object* kitchenFloor;
    Object* kitchenStove;
    Object* kitchenCounter;
    Object* kitchenTable;
    Object* kitchenChair;
}

void init_kitchen() {
    kitchenFloorModel   = new Model("models/kitchen-floor/floor.obj");
    kitchenStoveModel   = new Model("models/stove/stove.obj");
    kitchenCounterModel = new Model("models/kitchen-counter/counter.obj");
    kitchenTableModel   = new Model("models/wooden-table/table.obj");
    kitchenChairModel   = new Model("models/dining-chair/chair.obj");

    kitchenFloor = new Object(kitchenFloorModel);
    const glm::vec3 floorMin = kitchenFloorModel->getMin();
    const glm::vec3 floorMax = kitchenFloorModel->getMax();
    const glm::vec3 floorFit = getScale(floorMin, floorMax) * KITCHEN_FLOOR_SIZE;
    const glm::vec3 floorTranslate = KITCHEN_FLOOR_POSITION + getTranslate(floorMin, floorMax) * floorFit;
    const glm::vec3 floorRotate(0.0f);

    kitchenFloor->setScale(floorFit);
    kitchenFloor->setPosition(floorTranslate);
    kitchenFloor->setRotation(floorRotate);

    const glm::vec3 up(0, 1, 0);
    const glm::mat3 backRowYaw(glm::rotate(glm::mat4(1), glm::radians(KITCHEN_BACK_ROW_YAW), up));

    kitchenStove = new Object(kitchenStoveModel);
    const auto stoveMin = kitchenStoveModel->getMin();
    const auto stoveMax = kitchenStoveModel->getMax();
    const auto stoveFit = getScale(stoveMin, stoveMax) * KITCHEN_STOVE_SIZE;
    const auto stoveOffset = getTranslate(stoveMin, stoveMax) * stoveFit;
    kitchenStove->setScale(stoveFit);
    kitchenStove->setRotation(glm::vec3(0, KITCHEN_BACK_ROW_YAW, 0));
    kitchenStove->setPosition(KITCHEN_STOVE_POSITION + backRowYaw * stoveOffset);

    kitchenCounter = new Object(kitchenCounterModel);
    const auto counterMin = kitchenCounterModel->getMin();
    const auto counterMax = kitchenCounterModel->getMax();
    const auto counterSize = KITCHEN_COUNTER_SIZE;
    const auto counterFit = getScale(counterMin, counterMax) * glm::vec3(counterSize.z, counterSize.y, counterSize.x);
    const auto counterOffset = getTranslate(counterMin, counterMax) * counterFit;
    kitchenCounter->setScale(counterFit);
    kitchenCounter->setRotation(glm::vec3(0, KITCHEN_BACK_ROW_YAW, 0));
    kitchenCounter->setPosition(KITCHEN_COUNTER_POSITION + backRowYaw * counterOffset);

    kitchenTable = new Object(kitchenTableModel);
    const auto tableMin = kitchenTableModel->getMin();
    const auto tableMax = kitchenTableModel->getMax();
    const auto tableFit = getScale(tableMin, tableMax) * KITCHEN_TABLE_SIZE;
    const auto tableOffset = getTranslate(tableMin, tableMax) * tableFit;
    kitchenTable->setScale(tableFit);
    kitchenTable->setRotation(glm::vec3(0, 0, 0));
    kitchenTable->setPosition(KITCHEN_TABLE_POSITION + tableOffset);

    kitchenChair = new Object(kitchenChairModel);
    const auto chairMin = kitchenChairModel->getMin();
    const auto chairMax = kitchenChairModel->getMax();
    const glm::mat3 chairYaw(glm::rotate(glm::mat4(1), glm::radians(KITCHEN_CHAIR_YAW), up));
    const auto chairFit = getScale(chairMin, chairMax) * KITCHEN_CHAIR_SIZE;
    const auto chairOffset = getTranslate(chairMin, chairMax) * chairFit;
    kitchenChair->setScale(chairFit);
    kitchenChair->setRotation(glm::vec3(0, KITCHEN_CHAIR_YAW, 0));
    kitchenChair->setPosition(KITCHEN_CHAIR_POSITION + chairYaw * chairOffset);

    ovenModel = new AnimatedModel("models/oven/oven.glb");
    trashCanModel = new AnimatedModel("models/trash-can/trash-can.glb");
    fridgeModel = new AnimatedModel("models/fridge/fridge.glb");
    cabinetModel = new AnimatedModel("models/cabinet/cabinet.glb");

    oven = new AnimatedObject(ovenModel);
    const auto ovenMin = ovenModel->getMin();
    const auto ovenMax = ovenModel->getMax();
    const auto ovenFit = getScale(ovenMin, ovenMax) * KITCHEN_OVEN_SIZE;
    const auto ovenOffset = getTranslate(ovenMin, ovenMax) * ovenFit;
    oven->setScale(ovenFit);
    oven->setRotation(glm::vec3(0, KITCHEN_BACK_ROW_YAW, 0));
    oven->setPosition(KITCHEN_OVEN_POSITION + backRowYaw * ovenOffset);
    oven->setInteractionCameraSide(glm::vec3(-0.25f, 0.12f, 1.0f));

    trashCan = new AnimatedObject(trashCanModel);
    const auto trashCanMin = trashCanModel->getMin();
    const auto trashCanMax = trashCanModel->getMax();
    const glm::mat3 trashCanYaw(glm::rotate(glm::mat4(1), glm::radians(KITCHEN_TRASH_CAN_YAW), up));
    const auto trashCanFit = getScale(trashCanMin, trashCanMax) * KITCHEN_TRASH_CAN_SIZE;
    const auto trashCanOffset = getTranslate(trashCanMin, trashCanMax) * trashCanFit;
    trashCan->setScale(trashCanFit);
    trashCan->setRotation(glm::vec3(0, KITCHEN_TRASH_CAN_YAW, 0));
    trashCan->setPosition(KITCHEN_TRASH_CAN_POSITION + trashCanYaw * trashCanOffset);
    trashCan->setInteractionCameraSide(glm::vec3(1.0f, 0.6f, 0.3f));

    fridge = new AnimatedObject(fridgeModel);
    const auto fridgeMin = fridgeModel->getMin();
    const auto fridgeMax = fridgeModel->getMax();
    const auto fridgeFit = getScale(fridgeMin, fridgeMax) * KITCHEN_FRIDGE_SIZE;
    const auto fridgeOffset = getTranslate(fridgeMin, fridgeMax) * fridgeFit;
    fridge->setScale(fridgeFit);
    fridge->setRotation(glm::vec3(0, 0, 0));
    fridge->setPosition(KITCHEN_FRIDGE_POSITION + fridgeOffset);
    fridge->setInteractionCameraSide(glm::vec3(0.25f, 0.0f, 1.0f));

    cabinet = new AnimatedObject(cabinetModel);
    const auto cabinetMin = cabinetModel->getMin();
    const auto cabinetMax = cabinetModel->getMax();
    const auto cabinetFit = getScale(cabinetMin, cabinetMax) * KITCHEN_CABINET_SIZE;
    const auto cabinetOffset = getTranslate(cabinetMin, cabinetMax) * cabinetFit;
    cabinet->setScale(cabinetFit);
    cabinet->setRotation(glm::vec3(0, 0, 0));
    cabinet->setPosition(KITCHEN_CABINET_POSITION + cabinetOffset);
    cabinet->setInteractionCameraSide(glm::vec3(1.0f, 0.0f, 0.25f));

    animated_objects.insert(animated_objects.end(), {
        oven, trashCan,
        fridge, cabinet
    });
    static_objects.insert(static_objects.end(), {
        kitchenCounter, kitchenStove, 
        kitchenTable, kitchenChair
    });
}

void render_kitchen(float dt, Shader& shader, Shader& animatedShader) {
    shader.use();
    kitchenFloor->draw(shader);
    kitchenStove->draw(shader);
    kitchenCounter->draw(shader);
    kitchenTable->draw(shader);
    kitchenChair->draw(shader);

    static bool wasHorror = false;
    if (horror_mode != wasHorror) {
        wasHorror = horror_mode;
        for (AnimatedObject* o : {oven, trashCan, fridge, cabinet}) {
            o->playAnimation(0, horror_mode);
            if (!horror_mode) o->stopAnimation();
        }
    }
    const float animDt = horror_mode ? dt * 0.4f : dt;

    oven->updateFrame(animDt);
    trashCan->updateFrame(animDt);
    fridge->updateFrame(animDt);
    cabinet->updateFrame(animDt);

    animatedShader.use();
    oven->draw(animatedShader);
    trashCan->draw(animatedShader);
    fridge->draw(animatedShader);
    cabinet->draw(animatedShader);
}

void exterminate_kitchen() {
    delete oven;
    delete trashCan;
    delete fridge;
    delete cabinet;

    ovenModel->exterminate();
    trashCanModel->exterminate();
    fridgeModel->exterminate();
    cabinetModel->exterminate();
    delete ovenModel;
    delete trashCanModel;
    delete fridgeModel;
    delete cabinetModel;

    delete kitchenFloor;
    delete kitchenStove;
    delete kitchenCounter;
    delete kitchenTable;
    delete kitchenChair;
    kitchenFloorModel->exterminate();
    kitchenStoveModel->exterminate();
    kitchenCounterModel->exterminate();
    kitchenTableModel->exterminate();
    kitchenChairModel->exterminate();
    
    delete kitchenFloorModel;
    delete kitchenStoveModel;
    delete kitchenCounterModel;
    delete kitchenTableModel;
    delete kitchenChairModel;
}
