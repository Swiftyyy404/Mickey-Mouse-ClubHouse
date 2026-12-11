#include "KitchenRenderer.h"
#include "AnimatedObject.h"
#include "Object.h"
#include "CONSTANTS.h"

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

    constexpr glm::vec3 kitchenOvenMin(-49.888858f, -104.448030f, 168.199637f);
    constexpr glm::vec3 kitchenOvenMax(105.516028f, 283.193817f, 361.698433f);

    constexpr glm::vec3 kitchenTrashCanMin(-121.903901f, -11.698464f, -100.631436f);
    constexpr glm::vec3 kitchenTrashCanMax(109.819880f, 302.275757f, 100.631424f);

    constexpr glm::vec3 kitchenFridgeMin(-0.055299f, 0.003094f, -0.409259f);
    constexpr glm::vec3 kitchenFridgeMax(0.696834f, 1.800856f, 0.303609f);

    constexpr glm::vec3 kitchenCabinetMin(-1.334295f, 0.117206f, -6.298509f);
    constexpr glm::vec3 kitchenCabinetMax(5.608238f, 7.166381f, 6.298511f);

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
    const glm::vec3 floorFit = getScale(kitchenFloorMin, kitchenFloorMax) * KITCHEN_FLOOR_SIZE;
    glm::vec3 floorTranslate = KITCHEN_FLOOR_POSITION + getTranslate(kitchenFloorMin, kitchenFloorMax) * floorFit;
    floorTranslate.y = KITCHEN_FLOOR_POSITION.y - kitchenFloorMin.y * floorFit.y;
    const glm::vec3 floorRotate(0.0f);

    kitchenFloor->setScale(floorFit);
    kitchenFloor->setPosition(floorTranslate);
    kitchenFloor->setRotation(floorRotate);

    kitchenStove = new Object(kitchenStoveModel);
    const glm::vec3 stoveFit = getScale(kitchenStoveMin, kitchenStoveMax) * KITCHEN_STOVE_SIZE;
    glm::vec3 stoveTranslate = KITCHEN_STOVE_POSITION + getTranslate(kitchenStoveMin, kitchenStoveMax) * stoveFit;
    stoveTranslate.y = KITCHEN_STOVE_POSITION.y - kitchenStoveMin.y * stoveFit.y;
    const glm::vec3 stoveRotate(0.0f);

    kitchenStove->setScale(stoveFit);
    kitchenStove->setPosition(stoveTranslate);
    kitchenStove->setRotation(stoveRotate);

    kitchenCounter = new Object(kitchenCounterModel);
    const glm::vec3 counterFit = getScale(kitchenCounterMin, kitchenCounterMax) * KITCHEN_COUNTER_SIZE;
    glm::vec3 counterTranslate = KITCHEN_COUNTER_POSITION + getTranslate(kitchenCounterMin, kitchenCounterMax) * counterFit;
    counterTranslate.y = KITCHEN_COUNTER_POSITION.y - kitchenCounterMin.y * counterFit.y;
    const glm::vec3 counterRotate(0.0f);

    kitchenCounter->setScale(counterFit);
    kitchenCounter->setPosition(counterTranslate);
    kitchenCounter->setRotation(counterRotate);

    kitchenTable = new Object(kitchenTableModel);
    const glm::vec3 tableFit = getScale(kitchenTableMin, kitchenTableMax) * KITCHEN_TABLE_SIZE;
    glm::vec3 tableTranslate = KITCHEN_TABLE_POSITION + getTranslate(kitchenTableMin, kitchenTableMax) * tableFit;
    tableTranslate.y = KITCHEN_TABLE_POSITION.y - kitchenTableMin.y * tableFit.y;
    const glm::vec3 tableRotate(0.0f);

    kitchenTable->setScale(tableFit);
    kitchenTable->setPosition(tableTranslate);
    kitchenTable->setRotation(tableRotate);

    kitchenChair = new Object(kitchenChairModel);
    const glm::vec3 chairFit = getScale(kitchenChairMin, kitchenChairMax) * KITCHEN_CHAIR_SIZE;
    glm::vec3 chairTranslate = KITCHEN_CHAIR_POSITION + getTranslate(kitchenChairMin, kitchenChairMax) * chairFit;
    chairTranslate.y = KITCHEN_CHAIR_POSITION.y - kitchenChairMin.y * chairFit.y;
    const glm::vec3 chairRotate(0.0f, 180.0f, 0.0f);

    kitchenChair->setScale(chairFit);
    kitchenChair->setPosition(chairTranslate);
    kitchenChair->setRotation(chairRotate);

    ovenModel = new AnimatedModel("models/oven/oven.glb");
    trashCanModel = new AnimatedModel("models/trash-can/trash-can.glb");
    fridgeModel = new AnimatedModel("models/fridge/fridge.glb");
    cabinetModel = new AnimatedModel("models/cabinet/cabinet.glb");

    oven = new AnimatedObject(ovenModel);
    const glm::vec3 ovenFit = getScale(kitchenOvenMin, kitchenOvenMax) * KITCHEN_OVEN_SIZE;
    glm::vec3 ovenTranslate = KITCHEN_OVEN_POSITION + getTranslate(kitchenOvenMin, kitchenOvenMax) * ovenFit;
    ovenTranslate.y = KITCHEN_OVEN_POSITION.y - kitchenOvenMin.y * ovenFit.y;
    const glm::vec3 ovenRotate(0.0f);

    oven->setScale(ovenFit);
    oven->setPosition(ovenTranslate);
    oven->setRotation(ovenRotate);

    trashCan = new AnimatedObject(trashCanModel);
    const glm::vec3 trashCanFit = getScale(kitchenTrashCanMin, kitchenTrashCanMax) * KITCHEN_TRASH_CAN_SIZE;
    glm::vec3 trashCanTranslate = KITCHEN_TRASH_CAN_POSITION + getTranslate(kitchenTrashCanMin, kitchenTrashCanMax) * trashCanFit;
    trashCanTranslate.y = KITCHEN_TRASH_CAN_POSITION.y - kitchenTrashCanMin.y * trashCanFit.y;
    const glm::vec3 trashCanRotate(0.0f);

    trashCan->setScale(trashCanFit);
    trashCan->setPosition(trashCanTranslate);
    trashCan->setRotation(trashCanRotate);

    fridge = new AnimatedObject(fridgeModel);
    const glm::vec3 fridgeFit = getScale(kitchenFridgeMin, kitchenFridgeMax) * KITCHEN_FRIDGE_SIZE;
    glm::vec3 fridgeTranslate = KITCHEN_FRIDGE_POSITION + getTranslate(kitchenFridgeMin, kitchenFridgeMax) * fridgeFit;
    fridgeTranslate.y = KITCHEN_FRIDGE_POSITION.y - kitchenFridgeMin.y * fridgeFit.y;
    const glm::vec3 fridgeRotate(0.0f, 90.0f, 0.0f);

    fridge->setScale(glm::vec3(fridgeFit.z, fridgeFit.y, fridgeFit.x));
    fridge->setPosition(fridgeTranslate);
    fridge->setRotation(fridgeRotate);

    cabinet = new AnimatedObject(cabinetModel);
    const glm::vec3 cabinetFit = getScale(kitchenCabinetMin, kitchenCabinetMax) * KITCHEN_CABINET_SIZE;
    glm::vec3 cabinetTranslate = KITCHEN_CABINET_POSITION + getTranslate(kitchenCabinetMin, kitchenCabinetMax) * cabinetFit;
    cabinetTranslate.y = KITCHEN_CABINET_POSITION.y - kitchenCabinetMin.y * cabinetFit.y;
    const glm::vec3 cabinetRotate(0.0f, 180.0f, 0.0f);

    cabinet->setScale(cabinetFit);
    cabinet->setPosition(cabinetTranslate);
    cabinet->setRotation(cabinetRotate);

    oven->playAnimation(0, true);
    trashCan->playAnimation(0, true);
    fridge->playAnimation(0, true);
    cabinet->playAnimation(0, true);
}

void render_kitchen(float dt, Shader& shader, Shader& animatedShader) {
    shader.use();
    kitchenFloor->draw(shader);
    kitchenStove->draw(shader);
    kitchenCounter->draw(shader);
    kitchenTable->draw(shader);
    kitchenChair->draw(shader);

    oven->updateFrame(dt);
    trashCan->updateFrame(dt);
    fridge->updateFrame(dt);
    cabinet->updateFrame(dt);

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
