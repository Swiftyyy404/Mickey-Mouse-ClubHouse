#include "BedroomRenderer.h"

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

    constexpr glm::vec3 bedroomFloorMin(0.0f, 0.0f, -5.963127f);
    constexpr glm::vec3 bedroomFloorMax(5.963386f, 0.0f, 0.0f);

    constexpr glm::vec3 bedroomLampMin(-9.056235f, -0.000001f, -9.056267f);
    constexpr glm::vec3 bedroomLampMax(9.056243f, 47.528657f, 9.056207f);

    constexpr glm::vec3 bedroomTableMin(-68.385160f, -0.108752f, -46.664089f);
    constexpr glm::vec3 bedroomTableMax(68.385175f, 113.592402f, 5.245422f);

    constexpr glm::vec3 bedroomBedFrameMin(-457.051009f, 0.0f, -1003.275037f);
    constexpr glm::vec3 bedroomBedFrameMax(447.605997f, 1201.483965f, 998.450994f);

    constexpr glm::vec3 bedroomTvMin(-0.936947f, -0.295783f, -1.574701f);
    constexpr glm::vec3 bedroomTvMax(0.783448f, 1.351647f, 0.126943f);
    
    constexpr glm::vec3 bedroomBookMin(-2.126909f, -0.039979f, -1.599179f);
    constexpr glm::vec3 bedroomBookMax(2.414761f, 0.337458f, 1.599179f);

    constexpr glm::vec3 bedroomFanMin(-0.258081f, 0.002788f, -0.282413f);
    constexpr glm::vec3 bedroomFanMax(0.357093f, 1.506186f, 0.294809f);

    constexpr glm::vec3 bedroomCurtainsMin(-4.928120f, -0.002203f, -0.130366f);
    constexpr glm::vec3 bedroomCurtainsMax(4.925496f, 8.802203f, 0.100859f);

    constexpr glm::vec3 bedroomPhoneMin(-0.082793f, 0.000013142f, -0.008700f);
    constexpr glm::vec3 bedroomPhoneMax(0.083209f, 0.118251f, 0.002585f);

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
    const glm::vec3 floorFit = getScale(bedroomFloorMin, bedroomFloorMax) * BEDROOM_FLOOR_SIZE;
    glm::vec3 floorTranslate = BEDROOM_FLOOR_POSITION + getTranslate(bedroomFloorMin, bedroomFloorMax) * floorFit;
    floorTranslate.y = BEDROOM_FLOOR_POSITION.y - bedroomFloorMin.y * floorFit.y;
    const glm::vec3 floorRotate(-90.0f, 0.0f, 0.0f);

    bedroomFloor->setScale(glm::vec3(floorFit.x, floorFit.z, floorFit.y));
    bedroomFloor->setPosition(floorTranslate);
    bedroomFloor->setRotation(floorRotate);

    bedroomTable = new Object(bedroomTableModel);
    const glm::vec3 tableFit = getScale(bedroomTableMin, bedroomTableMax) * BEDROOM_TABLE_SIZE;
    glm::vec3 tableTranslate = BEDROOM_TABLE_POSITION + getTranslate(bedroomTableMin, bedroomTableMax) * tableFit;
    tableTranslate.y = BEDROOM_TABLE_POSITION.y - bedroomTableMin.y * tableFit.y;
    const glm::vec3 tableRotate(0.0f, 0.0f, 0.0f);

    bedroomTable->setScale(tableFit);
    bedroomTable->setPosition(tableTranslate);
    bedroomTable->setRotation(tableRotate);

    bedroomLamp = new Object(bedroomLampModel);
    const glm::vec3 lampFit = getScale(bedroomLampMin, bedroomLampMax) * BEDROOM_LAMP_SIZE;
    glm::vec3 lampTranslate = BEDROOM_LAMP_POSITION + getTranslate(bedroomLampMin, bedroomLampMax) * lampFit;
    lampTranslate.y = BEDROOM_LAMP_POSITION.y - bedroomLampMin.y * lampFit.y;
    const glm::vec3 lampRotate(0.0f, 0.0f, 0.0f);

    bedroomLamp->setScale(lampFit);
    bedroomLamp->setPosition(lampTranslate);
    bedroomLamp->setRotation(lampRotate);

    bedroomBedFrame = new Object(bedroomBedFrameModel);
    const glm::vec3 bedFrameFit = getScale(bedroomBedFrameMin, bedroomBedFrameMax) * BEDROOM_BED_FRAME_SIZE;
    glm::vec3 bedFrameTranslate = BEDROOM_BED_FRAME_POSITION + getTranslate(bedroomBedFrameMin, bedroomBedFrameMax) * bedFrameFit;
    bedFrameTranslate.y = BEDROOM_BED_FRAME_POSITION.y - bedroomBedFrameMin.y * bedFrameFit.y;
    const glm::vec3 bedFrameRotate(0.0f, 180.0f, 0.0f);

    bedroomBedFrame->setScale(bedFrameFit);
    bedroomBedFrame->setPosition(bedFrameTranslate);
    bedroomBedFrame->setRotation(bedFrameRotate);

    bedroomTv = new Object(bedroomTvModel);
    const glm::vec3 tvFit = getScale(bedroomTvMin, bedroomTvMax) * BEDROOM_TV_SIZE;
    glm::vec3 tvTranslate = BEDROOM_TV_POSITION + getTranslate(bedroomTvMin, bedroomTvMax) * tvFit;
    tvTranslate.y = BEDROOM_TV_POSITION.y - bedroomTvMin.y * tvFit.y;
    const glm::vec3 tvRotate(0.0f, 4.953257f, 0.0f);

    bedroomTv->setScale(tvFit);
    bedroomTv->setPosition(tvTranslate);
    bedroomTv->setRotation(tvRotate);

    bedroomBook = new AnimatedObject(bedroomBookModel);
    const glm::vec3 bookFit = getScale(bedroomBookMin, bedroomBookMax) * BEDROOM_BOOK_SIZE;
    glm::vec3 bookTranslate = BEDROOM_BOOK_POSITION + getTranslate(bedroomBookMin, bedroomBookMax) * bookFit;
    bookTranslate.y = BEDROOM_BOOK_POSITION.y - bedroomBookMin.y * bookFit.y;
    const glm::vec3 bookRotate(0.0f);

    bedroomBook->setScale(bookFit);
    bedroomBook->setPosition(bookTranslate);
    bedroomBook->setRotation(bookRotate);
    bedroomBook->playAnimation(0, true);

    bedroomFan = new AnimatedObject(bedroomFanModel);
    const glm::vec3 fanFit = getScale(bedroomFanMin, bedroomFanMax) * BEDROOM_FAN_SIZE;
    glm::vec3 fanTranslate = BEDROOM_FAN_POSITION + getTranslate(bedroomFanMin, bedroomFanMax) * fanFit;
    fanTranslate.y = BEDROOM_FAN_POSITION.y - bedroomFanMin.y * fanFit.y;
    const glm::vec3 fanRotate(0.0f);

    bedroomFan->setScale(fanFit);
    bedroomFan->setPosition(fanTranslate);
    bedroomFan->setRotation(fanRotate);
    bedroomFan->playAnimation(0, true);

    bedroomCurtains = new AnimatedObject(bedroomCurtainsModel);
    const glm::vec3 curtainsFit = getScale(bedroomCurtainsMin, bedroomCurtainsMax) * BEDROOM_CURTAINS_SIZE;
    glm::vec3 curtainsTranslate = BEDROOM_CURTAINS_POSITION + getTranslate(bedroomCurtainsMin, bedroomCurtainsMax) * curtainsFit;
    curtainsTranslate.y = BEDROOM_CURTAINS_POSITION.y - bedroomCurtainsMin.y * curtainsFit.y;
    const glm::vec3 curtainsRotate(0.0f);

    bedroomCurtains->setScale(curtainsFit);
    bedroomCurtains->setPosition(curtainsTranslate);
    bedroomCurtains->setRotation(curtainsRotate);
    bedroomCurtains->playAnimation(1, true);

    bedroomPhone = new AnimatedObject(bedroomPhoneModel);
    const glm::vec3 phoneFit = getScale(bedroomPhoneMin, bedroomPhoneMax) * BEDROOM_PHONE_SIZE;
    glm::vec3 phoneTranslate = BEDROOM_PHONE_POSITION + getTranslate(bedroomPhoneMin, bedroomPhoneMax) * phoneFit;
    phoneTranslate.y = BEDROOM_PHONE_POSITION.y - bedroomPhoneMin.y * phoneFit.y;
    const glm::vec3 phoneRotate(0.0f);

    bedroomPhone->setScale(phoneFit);
    bedroomPhone->setPosition(phoneTranslate);
    bedroomPhone->setRotation(phoneRotate);
    bedroomPhone->playAnimation(0, true);
}

void render_bedroom(float dt, Shader& shader, Shader& animatedShader) {
    shader.use();
    bedroomFloor->draw(shader);
    bedroomTable->draw(shader);
    bedroomLamp->draw(shader);
    bedroomBedFrame->draw(shader);
    bedroomTv->draw(shader);

    animatedShader.use();
    bedroomBook->updateFrame(dt);
    bedroomBook->draw(animatedShader);
    bedroomFan->updateFrame(dt);
    bedroomFan->draw(animatedShader);
    bedroomCurtains->updateFrame(dt);
    bedroomCurtains->draw(animatedShader);
    bedroomPhone->updateFrame(dt);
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
