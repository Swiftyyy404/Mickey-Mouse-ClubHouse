#pragma once

#include "State.h"
#include <CONSTANTS.h>
#include "render/AnimatedObject.h"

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

inline float interaction_time = 0.0f;
inline float interaction_distance = 0.0f;
inline InteractionPhase interaction_phase = InteractionPhase::MovingIn;
inline AnimatedObject* interaction_object = nullptr;

inline void init(AnimatedObject& object) {
    interaction_object = &object;
    interaction_phase = InteractionPhase::MovingIn;
    interaction_time = 0.0f;
    interacting = true;
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    glm::vec3 startDirection = forward;
    const glm::vec3 roomCenter = glm::vec3(SCENE_HALF_SIZE, SCENE_HEIGHT / 2.0f, SCENE_HALF_SIZE) + room_offset();
    const float far_away = SCENE_HALF_SIZE * 2.0f;
    const glm::vec3 eye = position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);

    switch (camera_view) {
        case CameraView::FIRST_PERSON:
            start_position = eye;
            break;

        case CameraView::THIRD_PERSON: {
            const glm::vec3 right = glm::normalize(glm::cross(forward, up));
            start_position = eye - forward * TP_DISTANCE + up * TP_HEIGHT + right * TP_SHOULDER;
            start_position.y = std::max(start_position.y, 10.0f);
            startDirection = glm::normalize(eye + right * TP_SHOULDER - start_position);
            break;
        }

        case CameraView::TOP:
            start_position = glm::vec3(SCENE_HALF_SIZE, far_away, SCENE_HALF_SIZE) + room_offset();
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
    interaction_distance = diameter * INTERACTION_CAMERA_PADDING;
    if (aspect_ratio < 1.0f)
        interaction_distance /= aspect_ratio;

    const glm::vec3 cameraSide = object.getInteractionCameraSide();
    target_position = object.getCenter() + cameraSide * interaction_distance;
    start_angles = get_ang(startDirection);
    target_angles = get_ang(-cameraSide);

    const float yawChange = std::remainder(target_angles.yaw - start_angles.yaw, glm::radians(360.0f));
    target_angles.yaw = start_angles.yaw + yawChange;
}

inline void upd(float dt) {
    switch (interaction_phase) {
        case InteractionPhase::MovingIn:
            interaction_time = std::min(interaction_time + dt, 1.0f);
            if (interaction_time >= 1.0f) {
                interaction_object->playInteractionAnimation();
                interaction_phase = InteractionPhase::Playing;
            }
            break;

        case InteractionPhase::Playing:
            if (!interaction_object->isPlaying())
                interaction_phase = InteractionPhase::MovingBack;
            break;

        case InteractionPhase::MovingBack:
            if (interaction_time <= 0.0f) {
                interacting = false;
                interaction_object = nullptr;
            } else {
                interaction_time = std::max(interaction_time - dt, 0.0f);
            }
            break;
    }
}

inline glm::mat4 getCamera() {
    const glm::vec3 eye = glm::mix(start_position, target_position, interaction_time);
    const float yaw = glm::mix(start_angles.yaw, target_angles.yaw, interaction_time);
    const float pitch = glm::mix(start_angles.pitch, target_angles.pitch, interaction_time);

    glm::mat4 view(1.0f);
    view = glm::rotate(view, -pitch, glm::vec3(1.0f, 0.0f, 0.0f));
    view = glm::rotate(view, -yaw, glm::vec3(0.0f, 1.0f, 0.0f));
    return glm::translate(view, -eye);
}
