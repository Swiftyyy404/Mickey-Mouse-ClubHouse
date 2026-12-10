#include "Player.h"
#include "Model.h"
#include "Object.h"
#include "State.h"
#include "CONSTANTS.h"

#include <glm/glm.hpp>
#include <cmath>

// player.obj is 1.861787 units tall, feet at y=0 and is facing +Z
#define PLAYER_MODEL_HEIGHT 1.861787f

Model* playerModel;

void init_player() {
    playerModel = new Model("models/player/player.obj");
}

void draw_player(Shader &shader) {
    if (camera_view == CameraView::FIRST_PERSON)
        return;

    float yaw = glm::degrees(atan2(forward.x, forward.z)); // turn the body 3ashan howa 3ala +Z
    float scale = PLAYER_HEIGHT / PLAYER_MODEL_HEIGHT;

    Object player(playerModel);
    player.setPosition(position);
    player.setRotation(glm::vec3(0.0f, yaw, 0.0f));
    player.setScale(glm::vec3(scale));
    player.draw(shader);
}

void exterminate_player() {
    playerModel->exterminate();
    delete playerModel;
}