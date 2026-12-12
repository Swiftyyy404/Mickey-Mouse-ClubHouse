#include "KitchenRenderer.h"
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
        return -(min + max) / 2.0f;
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
    glm::vec3 floorTranslate = KITCHEN_FLOOR_POSITION + getTranslate(floorMin, floorMax) * floorFit;
    floorTranslate.y = KITCHEN_FLOOR_POSITION.y - floorMin.y * floorFit.y;
    const glm::vec3 floorRotate(0.0f);

    kitchenFloor->setScale(floorFit);
    kitchenFloor->setPosition(floorTranslate);
    kitchenFloor->setRotation(floorRotate);

    kitchenStove = new Object(kitchenStoveModel);
    const glm::vec3 stoveMin = kitchenStoveModel->getMin();
    const glm::vec3 stoveMax = kitchenStoveModel->getMax();
    const glm::vec3 stoveFit = getScale(stoveMin, stoveMax) * KITCHEN_STOVE_SIZE;
    glm::vec3 stoveTranslate = KITCHEN_STOVE_POSITION + getTranslate(stoveMin, stoveMax) * stoveFit;
    stoveTranslate.y = KITCHEN_STOVE_POSITION.y - stoveMin.y * stoveFit.y;
    const glm::vec3 stoveRotate(0.0f);

    kitchenStove->setScale(stoveFit);
    kitchenStove->setPosition(stoveTranslate);
    kitchenStove->setRotation(stoveRotate);

    kitchenCounter = new Object(kitchenCounterModel);
    const glm::vec3 counterMin = kitchenCounterModel->getMin();
    const glm::vec3 counterMax = kitchenCounterModel->getMax();
    const glm::vec3 counterFit = getScale(counterMin, counterMax) * KITCHEN_COUNTER_SIZE;
    glm::vec3 counterTranslate = KITCHEN_COUNTER_POSITION + getTranslate(counterMin, counterMax) * counterFit;
    counterTranslate.y = KITCHEN_COUNTER_POSITION.y - counterMin.y * counterFit.y;
    const glm::vec3 counterRotate(0.0f);

    kitchenCounter->setScale(counterFit);
    kitchenCounter->setPosition(counterTranslate);
    kitchenCounter->setRotation(counterRotate);

    kitchenTable = new Object(kitchenTableModel);
    const glm::vec3 tableMin = kitchenTableModel->getMin();
    const glm::vec3 tableMax = kitchenTableModel->getMax();
    const glm::vec3 tableFit = getScale(tableMin, tableMax) * KITCHEN_TABLE_SIZE;
    glm::vec3 tableTranslate = KITCHEN_TABLE_POSITION + getTranslate(tableMin, tableMax) * tableFit;
    tableTranslate.y = KITCHEN_TABLE_POSITION.y - tableMin.y * tableFit.y;
    const glm::vec3 tableRotate(0.0f);

    kitchenTable->setScale(tableFit);
    kitchenTable->setPosition(tableTranslate);
    kitchenTable->setRotation(tableRotate);

    kitchenChair = new Object(kitchenChairModel);
    const glm::vec3 chairMin = kitchenChairModel->getMin();
    const glm::vec3 chairMax = kitchenChairModel->getMax();
    const glm::vec3 chairRotatedMin(-chairMax.x, chairMin.y, -chairMax.z);
    const glm::vec3 chairRotatedMax(-chairMin.x, chairMax.y, -chairMin.z);
    const glm::vec3 chairFit = getScale(chairRotatedMin, chairRotatedMax) * KITCHEN_CHAIR_SIZE;
    glm::vec3 chairTranslate = KITCHEN_CHAIR_POSITION + getTranslate(chairRotatedMin, chairRotatedMax) * chairFit;
    chairTranslate.y = KITCHEN_CHAIR_POSITION.y - chairRotatedMin.y * chairFit.y;
    const glm::vec3 chairRotate(0.0f, 180.0f, 0.0f);

    kitchenChair->setScale(chairFit);
    kitchenChair->setPosition(chairTranslate);
    kitchenChair->setRotation(chairRotate);

    ovenModel = new AnimatedModel("models/oven/oven.glb");
    trashCanModel = new AnimatedModel("models/trash-can/trash-can.glb");
    fridgeModel = new AnimatedModel("models/fridge/fridge.glb");
    cabinetModel = new AnimatedModel("models/cabinet/cabinet.glb");

    oven = new AnimatedObject(ovenModel);
    const glm::vec3 ovenMin = ovenModel->getMin();
    const glm::vec3 ovenMax = ovenModel->getMax();
    const glm::vec3 ovenFit = getScale(ovenMin, ovenMax) * KITCHEN_OVEN_SIZE;
    glm::vec3 ovenTranslate = KITCHEN_OVEN_POSITION + getTranslate(ovenMin, ovenMax) * ovenFit;
    ovenTranslate.y = KITCHEN_OVEN_POSITION.y - ovenMin.y * ovenFit.y;
    const glm::vec3 ovenRotate(0.0f);

    oven->setScale(ovenFit);
    oven->setPosition(ovenTranslate);
    oven->setRotation(ovenRotate);
    oven->setInteractionCameraSide(glm::vec3(1.0f, -0.2f, -0.25f));

    trashCan = new AnimatedObject(trashCanModel);
    const glm::vec3 trashCanMin = trashCanModel->getMin();
    const glm::vec3 trashCanMax = trashCanModel->getMax();
    const glm::vec3 trashCanFit = getScale(trashCanMin, trashCanMax) * KITCHEN_TRASH_CAN_SIZE;
    glm::vec3 trashCanTranslate = KITCHEN_TRASH_CAN_POSITION + getTranslate(trashCanMin, trashCanMax) * trashCanFit;
    trashCanTranslate.y = KITCHEN_TRASH_CAN_POSITION.y - trashCanMin.y * trashCanFit.y;
    const glm::vec3 trashCanRotate(0.0f, 180.0f, 0.0f);

    trashCan->setScale(trashCanFit);
    trashCan->setPosition(trashCanTranslate);
    trashCan->setRotation(trashCanRotate);
    trashCan->setInteractionCameraSide(glm::vec3(1.0f, 0.6f, 0.3f));

    fridge = new AnimatedObject(fridgeModel);
    const glm::vec3 fridgeMin = fridgeModel->getMin();
    const glm::vec3 fridgeMax = fridgeModel->getMax();
    const glm::vec3 fridgeRotatedMin(-fridgeMax.z, fridgeMin.y, fridgeMin.x);
    const glm::vec3 fridgeRotatedMax(-fridgeMin.z, fridgeMax.y, fridgeMax.x);
    const glm::vec3 fridgeFit = getScale(fridgeRotatedMin, fridgeRotatedMax) * KITCHEN_FRIDGE_SIZE;
    glm::vec3 fridgeTranslate = KITCHEN_FRIDGE_POSITION + getTranslate(fridgeRotatedMin, fridgeRotatedMax) * fridgeFit;
    fridgeTranslate.y = KITCHEN_FRIDGE_POSITION.y - fridgeRotatedMin.y * fridgeFit.y;
    const glm::vec3 fridgeRotate(0.0f, 90.0f, 0.0f);

    fridge->setScale(glm::vec3(fridgeFit.z, fridgeFit.y, fridgeFit.x));
    fridge->setPosition(fridgeTranslate);
    fridge->setRotation(fridgeRotate);
    fridge->setInteractionCameraSide(glm::vec3(1.0f, 0.0f, 0.25f));

    cabinet = new AnimatedObject(cabinetModel);
    const glm::vec3 cabinetMin = cabinetModel->getMin();
    const glm::vec3 cabinetMax = cabinetModel->getMax();
    const glm::vec3 cabinetRotatedMin(-cabinetMax.x, cabinetMin.y, -cabinetMax.z);
    const glm::vec3 cabinetRotatedMax(-cabinetMin.x, cabinetMax.y, -cabinetMin.z);
    const glm::vec3 cabinetFit = getScale(cabinetRotatedMin, cabinetRotatedMax) * KITCHEN_CABINET_SIZE;
    glm::vec3 cabinetTranslate = KITCHEN_CABINET_POSITION + getTranslate(cabinetRotatedMin, cabinetRotatedMax) * cabinetFit;
    cabinetTranslate.y = KITCHEN_CABINET_POSITION.y - cabinetRotatedMin.y * cabinetFit.y;
    const glm::vec3 cabinetRotate(0.0f, 180.0f, 0.0f);

    cabinet->setScale(cabinetFit);
    cabinet->setPosition(cabinetTranslate);
    cabinet->setRotation(cabinetRotate);
    cabinet->setInteractionCameraSide(glm::vec3(-1.0f, 0.0f, -0.25f));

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
