#pragma once

#include "State.h"
#include <CONSTANTS.h>
#include "render/AnimatedObject.h"

#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

inline glm::vec3 start_position;
inline glm::vec3 target_position;

struct CameraAngles {
    float yaw;
    float pitch;
};

inline CameraAngles start_angles;
inline CameraAngles target_angles;

inline CameraAngles get_ang(glm::vec3 direction) {
    float yaw = 0.0f;
    if (direction.x != 0.0f || direction.z != 0.0f)
        yaw = std::atan2(-direction.x, -direction.z);

    const float pitch = std::asin(std::clamp(direction.y, -1.0f, 1.0f));
    return {yaw, pitch};
}

enum class InteractionPhase {
    MovingIn,
    Playing,
    MovingBack
};

inline float time = 0.0f;

inline float interaction_distance = 0.0f;
inline InteractionPhase interaction_phase = InteractionPhase::MovingIn;
inline AnimatedObject* interaction_object = nullptr;

inline glm::vec3 shoulder_camera(glm::vec3 eye) {
    const auto right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
    const auto camera = eye - forward * TP_DISTANCE + glm::vec3(0, TP_HEIGHT, 0) + right * TP_SHOULDER;
    const auto bounds = glm::vec3(room_size().x, SCENE_HEIGHT, room_size().z);
    return glm::clamp(camera, room_offset() + glm::vec3(8, 10, 8), room_offset() + bounds - 8.0f);
}

inline void init(AnimatedObject& object) {
    interaction_object = &object;
    interaction_phase = InteractionPhase::MovingIn;
    time = 0.0f;
    interacting = true;
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    glm::vec3 startDirection = forward;
    const glm::vec3 roomCenter = room_center();
    const float far_away = overview_distance();
    const glm::vec3 eye = position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);

    switch (camera_view) {
        case CameraView::FIRST_PERSON:
            start_position = eye;
            break;

        case CameraView::THIRD_PERSON: {
            start_position = shoulder_camera(eye);
            startDirection = glm::normalize(forward * TP_DISTANCE - up * TP_HEIGHT);
            break;
        }

        case CameraView::TOP:
            start_position = room_spawn() + glm::vec3(0, far_away, 0);
            startDirection = glm::vec3(0.0f, -1.0f, 0.0f);
            break;

        case CameraView::FRONT:
            start_position = roomCenter + glm::vec3(0.0f, 0.0f, far_away);
            startDirection = glm::vec3(0.0f, 0.0f, -1.0f);
            break;

        case CameraView::SIDE:
            start_position = roomCenter + glm::vec3(far_away, 0.0f, 0.0f);
            startDirection = glm::vec3(-1.0f, 0.0f, 0.0f);
            break;
    }

    const float diameter = 2.0f * object.getBoundingRadius();
    interaction_distance = diameter * INTERACTION_CAMERA_PADDING / aspect_ratio;

    const glm::vec3 cameraSide = object.getInteractionCameraSide();
    target_position = object.getCenter() + cameraSide * interaction_distance;

    start_angles = get_ang(startDirection);
    target_angles = get_ang(-cameraSide);

    const float turn = target_angles.yaw - start_angles.yaw;
    target_angles.yaw = start_angles.yaw + std::remainder(turn, glm::two_pi<float>());
}

inline void upd(float dt) {
    switch (interaction_phase) {
        case InteractionPhase::MovingIn:
            time += dt;
            if (time >= 1.0f) {
                interaction_object->playInteractionAnimation();
                interaction_phase = InteractionPhase::Playing;
            }
            break;

        case InteractionPhase::Playing:
            if (!interaction_object->isPlaying())
                interaction_phase = InteractionPhase::MovingBack;
            break;

        case InteractionPhase::MovingBack:
            if (time <= 0.0f) {
                interacting = false;
                interaction_object = nullptr;
            } else {
                time -= dt; 
            }
            break;
    }
}

inline glm::mat4 getCamera() {
    glm::vec3 eye = glm::mix(start_position, target_position, time);
    float yaw = glm::mix(start_angles.yaw, target_angles.yaw, time);
    float pitch = glm::mix(start_angles.pitch, target_angles.pitch, time);

    glm::mat4 view(1.0f);
    view = glm::rotate(view, -pitch, glm::vec3(1.0f, 0.0f, 0.0f));
    view = glm::rotate(view, -yaw, glm::vec3(0.0f, 1.0f, 0.0f));
    return glm::translate(view, -eye);
}
