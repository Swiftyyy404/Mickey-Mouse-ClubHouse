#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"
#include "KitchenRenderer.h"
#include "BedroomRenderer.h"
#include "CONSTANTS.h"
#include "Player.h"
#include <InteractionThingy.h>

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>

Shader* shader;
Shader* animatedShader;
Model* emptyRoomModel;

static glm::mat4 get_view() {
    if (interacting) {
        return getCamera();
    }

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
    const glm::mat4 perspective = glm::perspective(glm::radians(FOV), aspect_ratio, 1.0f, 3000.0f);
    if (camera_view == CameraView::FIRST_PERSON || camera_view == CameraView::THIRD_PERSON ||
        (interacting && interaction_time >= 1.0f))
        return perspective;

    float need_half_h = (camera_view == CameraView::TOP) ? SCENE_HALF_SIZE : (SCENE_HEIGHT / 2.0f);

    float half_h = std::max(need_half_h, SCENE_HALF_SIZE / aspect_ratio);
    float half_w = half_h * aspect_ratio;

    float near_plane = (camera_view == CameraView::TOP) ? 1.0f : SCENE_HALF_SIZE + 20.0f; // ebda2 el seeing cube men ba3d el wall
    const glm::mat4 overview = glm::ortho(-half_w, half_w, -half_h, half_h, near_plane, 3000.0f);
    if (!interacting)
        return overview;

    return overview * (interaction_distance * (1.0f - interaction_time)) + perspective * interaction_time;
}

void init_renderer() {
    emptyRoomModel = new Model("models/empty-room/EmptyRoom.obj");
    init_kitchen();
    init_bedroom();
    animatedShader = new Shader("render/shaders/AnimatedVertexShader.glsl", "render/shaders/FragSheder.glsl");
    init_player();

    shader = new Shader("render/shaders/VertexShader.glsl", "render/shaders/FragSheder.glsl");
}

void render(float dt) {
    shader->use();

    glm::mat4 view = get_view();
    glm::mat4 projection = get_projection();

    if (horror_mode){
        const float t = static_cast<float>(glfwGetTime());
        glm::vec3 shake(std::sin(t * 37.0f) * 2.0f, std::sin(t * 53.0f) * 2.0f, 0.0f);
        float tilt = std::sin(t * 3.0f) * 1.5f;
        view = glm::rotate(glm::mat4(1.0f), glm::radians(tilt), glm::vec3(0.0f, 0.0f, 1.0f)) * glm::translate(glm::mat4(1.0f), shake) * view;
    }

    shader->setMat4("view", view);
    shader->setMat4("projection", projection);

    const auto setLighting = [&](Shader* targetShader) {
        const float time = static_cast<float>(glfwGetTime());
        const float pointPulse = 0.7f + 0.3f * std::sin(time * 1.4f);
        const float lampPulse = 0.6f + 0.4f * std::sin(time * 2.1f);

        const float dim = horror_mode ? 0.35f : 1.0f;
        const glm::vec3 tint = horror_mode ? glm::vec3(1.0f, 0.35f, 0.3f) : glm::vec3(1.0f);
        const float flicker = (horror_mode && std::sin(time * 13.0f) * std::sin(time * 7.3f) > 0.4f) ? 0.1f : 1.0f;
        const glm::vec3 swing = horror_mode ? glm::vec3(std::sin(time * 0.9f), 0.0f, std::sin(time * 0.6f)) * 150.0f : glm::vec3(0.0f);

        targetShader->setVec3("viewPosition", glm::vec3(glm::inverse(view)[3]));
        targetShader->setVec3("objectColor", glm::vec3(1.0f));

        targetShader->setVec3("directionalLight.direction", glm::normalize(glm::vec3(-0.35f, -1.0f, -0.25f)));
        targetShader->setVec3("directionalLight.ambient", glm::vec3(0.12f, 0.14f, 0.18f) * dim * tint);
        targetShader->setVec3("directionalLight.diffuse", glm::vec3(0.38f, 0.43f, 0.54f) * dim * tint);
        targetShader->setVec3("directionalLight.specular", glm::vec3(0.24f) * dim * tint);

        targetShader->setVec3("pointLight.position", glm::vec3(SCENE_HALF_SIZE, SCENE_HEIGHT - 30.0f, SCENE_HALF_SIZE) + room_offset() + swing);
        targetShader->setVec3("pointLight.ambient", glm::vec3(0.035f, 0.025f, 0.018f) * pointPulse * tint * flicker);
        targetShader->setVec3("pointLight.diffuse", glm::vec3(1.0f, 0.76f, 0.52f) * pointPulse * tint * flicker);
        targetShader->setVec3("pointLight.specular", glm::vec3(0.8f, 0.65f, 0.45f) * pointPulse * tint * flicker);
        targetShader->setFloat("pointLight.constant", 1.0f);
        targetShader->setFloat("pointLight.linear", 0.0010f);
        targetShader->setFloat("pointLight.quadratic", 0.0000015f);

        const glm::vec3 spotPosition = (current_room == Room::KITCHEN)
            ? KITCHEN_TABLE_POSITION + glm::vec3(0.0f, SCENE_HEIGHT - 30.0f, 0.0f)          // hanging light over the kitchen table
            : BEDROOM_LAMP_POSITION + glm::vec3(0.0f, BEDROOM_LAMP_SIZE.y * 0.8f, 0.0f);    // bedroom lamp
        targetShader->setVec3("spotLight.position", spotPosition);
        targetShader->setVec3("spotLight.direction", glm::vec3(0.0f, -1.0f, 0.0f));
        targetShader->setVec3("spotLight.ambient", glm::vec3(0.018f, 0.012f, 0.006f) * lampPulse * tint * flicker);
        targetShader->setVec3("spotLight.diffuse", glm::vec3(1.0f, 0.68f, 0.34f) * lampPulse * tint * flicker);
        targetShader->setVec3("spotLight.specular", glm::vec3(0.9f, 0.65f, 0.36f) * lampPulse * tint * flicker);
        targetShader->setFloat("spotLight.constant", 1.0f);
        targetShader->setFloat("spotLight.linear", 0.0015f);
        targetShader->setFloat("spotLight.quadratic", 0.000003f);
        targetShader->setFloat("spotLight.cutOff", std::cos(glm::radians(24.0f)));
        targetShader->setFloat("spotLight.outerCutOff", std::cos(glm::radians(38.0f)));
    };
    setLighting(shader);
    shader->setBool("roomWalls", false);
    shader->setFloat("roomHeight", SCENE_HEIGHT);

    Object roomWalls(emptyRoomModel);
    roomWalls.setScale(glm::vec3(ROOM_SIZE / 10.0f, SCENE_HEIGHT / 10.0f, ROOM_SIZE / 10.0f));
    roomWalls.setRotation(glm::vec3(0.0f));
    shader->setBool("roomWalls", true);
    shader->setVec3("objectColor", glm::vec3(0.72f, 0.62f, 0.49f));
    roomWalls.setPosition(glm::vec3(SCENE_HALF_SIZE, 1.15f, SCENE_HALF_SIZE));
    roomWalls.draw(*shader);

    shader->setVec3("objectColor", glm::vec3(0.48f, 0.61f, 0.72f));
    roomWalls.setPosition(glm::vec3(SCENE_HALF_SIZE, 1.15f, ROOM_SIZE * 1.5f));
    roomWalls.draw(*shader);
    shader->setBool("roomWalls", false);
    shader->setVec3("objectColor", glm::vec3(1.0f));

    if (!interacting || interaction_time < 1.0f)
        draw_player(*shader);
    animatedShader->use();
    setLighting(animatedShader);
    animatedShader->setMat4("view", view);
    animatedShader->setMat4("projection", projection);

    render_kitchen(dt, *shader, *animatedShader);
    render_bedroom(dt, *shader, *animatedShader);

    if (interacting) {
        upd(dt);
    }
}


void exterminate() {
    exterminate_kitchen();
    exterminate_bedroom();
    emptyRoomModel->exterminate();
    delete emptyRoomModel;

    animatedShader->exterminate();
    delete animatedShader;
    shader->exterminate();
    delete shader;
    exterminate_player();
}
