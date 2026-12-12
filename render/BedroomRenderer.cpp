#include "BedroomRenderer.h"

#include "AnimatedObject.h"
#include <render/Renderer.h>
#include "Object.h"
#include "CONSTANTS.h"
#include "State.h"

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

    Model* bedroomFloorModel;
    Model* bedroomTableModel;
    Model* bedroomLampModel;
    Model* bedroomBedFrameModel;
    Model* bedroomTvModel;

    AnimatedModel* bedroomBookModel;
    AnimatedModel* bedroomFanModel;
    AnimatedModel* bedroomCurtainsModel;
    AnimatedModel* bedroomPhoneModel;

    Object* bedroomFloor;
    Object* bedroomTable;
    Object* bedroomLamp;
    Object* bedroomBedFrame;
    Object* bedroomTv;

    AnimatedObject* bedroomBook;
    AnimatedObject* bedroomFan;
    AnimatedObject* bedroomCurtains;
    AnimatedObject* bedroomPhone;
}

void init_bedroom() {
    bedroomFloorModel = new Model("models/bedroom-floor/floor.obj");
    bedroomTableModel = new Model("models/wooden-table/wooden-table.obj");
    bedroomLampModel = new Model("models/lamp/lamp.obj");
    bedroomBedFrameModel = new Model("models/bed-frame/frame.obj");
    bedroomTvModel = new Model("models/TV/tv.obj");

    bedroomBookModel = new AnimatedModel("models/animated-book/book_animated_book__historical_book.glb");
    bedroomFanModel = new AnimatedModel("models/pedestal-fan/pedestal_fan.glb");
    bedroomCurtainsModel = new AnimatedModel("models/animated-curtains/source/curtains-animated-512.glb");
    bedroomPhoneModel = new AnimatedModel("models/iphone duo/apple_iphone_duo_fold_star_white_2026_animated.glb");

    bedroomFloor = new Object(bedroomFloorModel);
    const auto [surfaceMin, surfaceMax] = bedroomFloorModel->getBoundsAtMaxZ();
    const glm::vec3 floorMin(surfaceMin.x, surfaceMin.z, -surfaceMax.y);
    const glm::vec3 floorMax(surfaceMax.x, surfaceMax.z, -surfaceMin.y);
    const glm::vec3 floorFit = getScale(floorMin, floorMax) * BEDROOM_FLOOR_SIZE;
    glm::vec3 floorTranslate = BEDROOM_FLOOR_POSITION + getTranslate(floorMin, floorMax) * floorFit;
    floorTranslate.y = BEDROOM_FLOOR_POSITION.y - floorMin.y * floorFit.y;
    const glm::vec3 floorRotate(-90.0f, 0.0f, 0.0f);

    bedroomFloor->setScale(glm::vec3(floorFit.x, floorFit.z, floorFit.y));
    bedroomFloor->setPosition(floorTranslate);
    bedroomFloor->setRotation(floorRotate);

    bedroomTable = new Object(bedroomTableModel);
    const glm::vec3 tableMin = bedroomTableModel->getMin();
    const glm::vec3 tableMax = bedroomTableModel->getMax();
    const glm::vec3 tableFit = getScale(tableMin, tableMax) * BEDROOM_TABLE_SIZE;
    glm::vec3 tableTranslate = BEDROOM_TABLE_POSITION + getTranslate(tableMin, tableMax) * tableFit;
    tableTranslate.y = BEDROOM_TABLE_POSITION.y - tableMin.y * tableFit.y;
    const glm::vec3 tableRotate(0.0f, 0.0f, 0.0f);

    bedroomTable->setScale(tableFit);
    bedroomTable->setPosition(tableTranslate);
    bedroomTable->setRotation(tableRotate);

    bedroomLamp = new Object(bedroomLampModel);
    const glm::vec3 lampMin = bedroomLampModel->getMin();
    const glm::vec3 lampMax = bedroomLampModel->getMax();
    const glm::vec3 lampFit = getScale(lampMin, lampMax) * BEDROOM_LAMP_SIZE;
    glm::vec3 lampTranslate = BEDROOM_LAMP_POSITION + getTranslate(lampMin, lampMax) * lampFit;
    lampTranslate.y = BEDROOM_LAMP_POSITION.y - lampMin.y * lampFit.y;
    const glm::vec3 lampRotate(0.0f, 0.0f, 0.0f);

    bedroomLamp->setScale(lampFit);
    bedroomLamp->setPosition(lampTranslate);
    bedroomLamp->setRotation(lampRotate);

    bedroomBedFrame = new Object(bedroomBedFrameModel);
    const glm::vec3 bedFrameMin = bedroomBedFrameModel->getMin();
    const glm::vec3 bedFrameMax = bedroomBedFrameModel->getMax();
    const glm::vec3 bedFrameFit = getScale(bedFrameMin, bedFrameMax) * BEDROOM_BED_FRAME_SIZE;
    glm::vec3 bedFrameTranslate = BEDROOM_BED_FRAME_POSITION + getTranslate(bedFrameMin, bedFrameMax) * bedFrameFit;
    bedFrameTranslate.y = BEDROOM_BED_FRAME_POSITION.y - bedFrameMin.y * bedFrameFit.y;
    const glm::vec3 bedFrameRotate(0.0f);

    bedroomBedFrame->setScale(bedFrameFit);
    bedroomBedFrame->setPosition(bedFrameTranslate);
    bedroomBedFrame->setRotation(bedFrameRotate);

    bedroomTv = new Object(bedroomTvModel);
    const glm::vec3 tvMin = bedroomTvModel->getMin();
    const glm::vec3 tvMax = bedroomTvModel->getMax();
    const glm::vec3 tvFit = getScale(tvMin, tvMax) * BEDROOM_TV_SIZE;
    const glm::vec3 tvRotate(0.0f, BEDROOM_TV_YAW, 0.0f);
    const glm::mat3 tvYaw(glm::rotate(glm::mat4(1.0f), glm::radians(tvRotate.y), glm::vec3(0.0f, 1.0f, 0.0f)));
    glm::vec3 tvTranslate = BEDROOM_TV_POSITION + tvYaw * (getTranslate(tvMin, tvMax) * tvFit);
    tvTranslate.y = BEDROOM_TV_POSITION.y - tvMin.y * tvFit.y;

    bedroomTv->setScale(tvFit);
    bedroomTv->setPosition(tvTranslate);
    bedroomTv->setRotation(tvRotate);

    bedroomBook = new AnimatedObject(bedroomBookModel);
    const glm::vec3 bookMin = bedroomBookModel->getMin();
    const glm::vec3 bookMax = bedroomBookModel->getMax();
    const glm::vec3 bookFit = getScale(bookMin, bookMax) * BEDROOM_BOOK_SIZE;
    const float bookScale = std::min({bookFit.x, bookFit.y, bookFit.z});
    const glm::vec3 bookRotate(0, BEDROOM_BOOK_YAW, 0);
    const glm::mat3 bookYaw(glm::rotate(glm::mat4(1), glm::radians(bookRotate.y), glm::vec3(0, 1, 0)));
    glm::vec3 bookTranslate = BEDROOM_BOOK_POSITION + bookYaw * (getTranslate(bookMin, bookMax) * bookScale);
    bookTranslate.y = BEDROOM_BOOK_POSITION.y - bookMin.y * bookScale;

    bedroomBook->setScale(glm::vec3(bookScale));
    bedroomBook->setPosition(bookTranslate);
    bedroomBook->setRotation(bookRotate);
    bedroomBook->setInteractionCameraSide(glm::vec3(0.15f, 1.0f, 0.6f));

    bedroomFan = new AnimatedObject(bedroomFanModel);
    const glm::vec3 fanMin = bedroomFanModel->getMin();
    const glm::vec3 fanMax = bedroomFanModel->getMax();
    const glm::vec3 fanFit = getScale(fanMin, fanMax) * BEDROOM_FAN_SIZE;
    const glm::vec3 fanRotate(0, BEDROOM_FAN_YAW, 0);
    const glm::mat3 fanYaw(glm::rotate(glm::mat4(1), glm::radians(fanRotate.y), glm::vec3(0, 1, 0)));
    glm::vec3 fanTranslate = BEDROOM_FAN_POSITION + fanYaw * (getTranslate(fanMin, fanMax) * fanFit);
    fanTranslate.y = BEDROOM_FAN_POSITION.y - fanMin.y * fanFit.y;

    bedroomFan->setScale(fanFit);
    bedroomFan->setPosition(fanTranslate);
    bedroomFan->setRotation(fanRotate);
    bedroomFan->setInteractionCameraSide(glm::vec3(-0.8f, 0.25f, -1.0f));

    bedroomCurtains = new AnimatedObject(bedroomCurtainsModel, 1);
    const glm::vec3 curtainsMin = bedroomCurtainsModel->getMin();
    const glm::vec3 curtainsMax = bedroomCurtainsModel->getMax();
    const glm::vec3 curtainsFit = getScale(curtainsMin, curtainsMax) * BEDROOM_CURTAINS_SIZE;
    glm::vec3 curtainsTranslate = BEDROOM_CURTAINS_POSITION + getTranslate(curtainsMin, curtainsMax) * curtainsFit;
    curtainsTranslate.y = BEDROOM_CURTAINS_POSITION.y - curtainsMin.y * curtainsFit.y;
    const glm::vec3 curtainsRotate(0.0f);

    bedroomCurtains->setScale(curtainsFit);
    bedroomCurtains->setPosition(curtainsTranslate);
    bedroomCurtains->setRotation(curtainsRotate);
    bedroomCurtains->setInteractionCameraSide(glm::vec3(0.0f, 0.0f, -1.0f));

    bedroomPhone = new AnimatedObject(bedroomPhoneModel);
    const glm::vec3 phoneMin = bedroomPhoneModel->getMin();
    const glm::vec3 phoneMax = bedroomPhoneModel->getMax();
    const glm::vec3 phoneFit = getScale(phoneMin, phoneMax) * BEDROOM_PHONE_SIZE;
    const float phoneScale = std::min({phoneFit.x, phoneFit.y, phoneFit.z});
    const glm::vec3 phoneRotate(0, BEDROOM_PHONE_YAW, 0);
    const glm::mat3 phoneYaw(glm::rotate(glm::mat4(1), glm::radians(phoneRotate.y), glm::vec3(0, 1, 0)));
    glm::vec3 phoneTranslate = BEDROOM_PHONE_POSITION + phoneYaw * (getTranslate(phoneMin, phoneMax) * phoneScale);
    phoneTranslate.y = BEDROOM_PHONE_POSITION.y - phoneMin.y * phoneScale;

    bedroomPhone->setScale(glm::vec3(phoneScale));
    bedroomPhone->setPosition(phoneTranslate);
    bedroomPhone->setRotation(phoneRotate);
    bedroomPhone->setInteractionCameraSide(glm::vec3(0.15f, 0.25f, 1.0f));

    animated_objects.insert(animated_objects.end(), {
        bedroomFan, bedroomCurtains,
        bedroomPhone, bedroomBook
    });
    static_objects.insert(static_objects.end(), {
        bedroomTable, bedroomLamp,
        bedroomBedFrame, bedroomTv
    });
}

void render_bedroom(float dt, Shader& shader, Shader& animatedShader) {
    shader.use();
    bedroomFloor->draw(shader);
    bedroomTable->draw(shader);
    bedroomLamp->draw(shader);
    bedroomBedFrame->draw(shader);
    bedroomTv->draw(shader);

    animatedShader.use();

    static bool wasHorror = false;
    if (horror_mode != wasHorror) {
        wasHorror = horror_mode;
        for (AnimatedObject* o : {bedroomBook, bedroomFan, bedroomCurtains, bedroomPhone}) {
            o->playAnimation((o == bedroomCurtains && horror_mode) ? 1 : 0, horror_mode);
            if (!horror_mode) o->stopAnimation();
        }
    }
    const float animDt = horror_mode ? dt * 0.4f : dt;

    bedroomBook->updateFrame(animDt);
    bedroomBook->draw(animatedShader);
    bedroomFan->updateFrame(animDt);
    bedroomFan->draw(animatedShader);
    bedroomCurtains->updateFrame(animDt);
    bedroomCurtains->draw(animatedShader);
    bedroomPhone->updateFrame(animDt);
    bedroomPhone->draw(animatedShader);
}

void exterminate_bedroom() {
    delete bedroomFloor;
    delete bedroomTable;
    delete bedroomLamp;
    delete bedroomBedFrame;
    delete bedroomTv;
    delete bedroomBook;
    delete bedroomFan;
    delete bedroomCurtains;
    delete bedroomPhone;

    bedroomFloorModel->exterminate();
    bedroomTableModel->exterminate();
    bedroomLampModel->exterminate();
    bedroomBedFrameModel->exterminate();
    bedroomTvModel->exterminate();
    bedroomBookModel->exterminate();
    bedroomFanModel->exterminate();
    bedroomCurtainsModel->exterminate();
    bedroomPhoneModel->exterminate();
    delete bedroomFloorModel;
    delete bedroomTableModel;
    delete bedroomLampModel;
    delete bedroomBedFrameModel;
    delete bedroomTvModel;
    delete bedroomBookModel;
    delete bedroomFanModel;
    delete bedroomCurtainsModel;
    delete bedroomPhoneModel;
}
