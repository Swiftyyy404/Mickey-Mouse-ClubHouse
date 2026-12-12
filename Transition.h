#pragma once

#include <State.h>
#include "InteractionThingy.h"
#include <render/Renderer.h>
#include <GLFW/glfw3.h>
#include "CONSTANTS.h"
#include <algorithm>
#include <cmath>

inline glm::dvec2 prev_mouse_position{0.0};
inline glm::dvec2 cur_mouse_position{0.0};


inline void handle_interaction() {
    if (interacting) {
        if (interaction_phase == InteractionPhase::Playing) {
            // Restore the startup pose, even when the interaction uses another clip.
            interaction_object->playAnimation(0);
            interaction_object->stopAnimation();
        }
        interaction_phase = InteractionPhase::MovingBack;
        return;
    }
    if (horror_mode)
        return;

    const glm::vec3 eye = position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
    const float roomStartZ = room_offset().z;
    const float minFacing = std::cos(glm::radians(static_cast<float>(INTERACTION_ANGLE)));
    float nearestDistance = INTERACTION_RANGE;

    AnimatedObject* target = nullptr;

    for (AnimatedObject* object : animated_objects) {
        const glm::vec3 center = object->getCenter();
        if (center.z < roomStartZ || center.z >= roomStartZ + room_size().z) {
            continue;
        }

        const glm::vec3 toCenter = center - eye;
        const float distance = glm::length(toCenter);
        if (distance <= nearestDistance && glm::dot(forward, toCenter) >= minFacing * distance) {
            nearestDistance = distance;
            target = object;
        }
    }

    if (target)
        init(*target);
}

struct Obstacle {
    glm::vec3 center;
    glm::vec3 size;
};

inline const Obstacle obstacles[] = {
    {KITCHEN_STOVE_POSITION, KITCHEN_STOVE_SIZE},
    {KITCHEN_COUNTER_POSITION, KITCHEN_COUNTER_SIZE},
    {KITCHEN_TABLE_POSITION, KITCHEN_TABLE_SIZE},
    {KITCHEN_CHAIR_POSITION, KITCHEN_CHAIR_SIZE},
    {KITCHEN_OVEN_POSITION, KITCHEN_OVEN_SIZE},
    {KITCHEN_TRASH_CAN_POSITION, KITCHEN_TRASH_CAN_SIZE},
    {KITCHEN_FRIDGE_POSITION, KITCHEN_FRIDGE_SIZE},
    {KITCHEN_CABINET_POSITION, KITCHEN_CABINET_SIZE},
    
    {BEDROOM_TABLE_POSITION, BEDROOM_TABLE_SIZE},
    {BEDROOM_BED_FRAME_POSITION, BEDROOM_BED_FRAME_SIZE},
    {BEDROOM_TV_POSITION, BEDROOM_TV_SIZE},
    {BEDROOM_FAN_POSITION, BEDROOM_FAN_SIZE},
    {BEDROOM_CURTAINS_POSITION, BEDROOM_CURTAINS_SIZE},
};

inline bool hits_obstacle(glm::vec3 p) {
    for (const Obstacle &o : obstacles)
        if (std::abs(p.x - o.center.x) < o.size.x / 2.0f + PLAYER_RADIUS && std::abs(p.z - o.center.z) < o.size.z / 2.0f + PLAYER_RADIUS)
            return true;
    return false;
}

inline void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (action != GLFW_PRESS || (interacting && key != GLFW_KEY_ESCAPE && key != GLFW_KEY_E))
        return;

    switch(key) {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        case GLFW_KEY_1:
            set_camera_view(CameraView::TOP);
            break;
        case GLFW_KEY_2:
            set_camera_view(CameraView::FRONT);
            break;
        case GLFW_KEY_3:
            set_camera_view(CameraView::SIDE);
            break;
        case GLFW_KEY_4:
            set_camera_view(camera_view == CameraView::FIRST_PERSON ? CameraView::THIRD_PERSON : CameraView::FIRST_PERSON);
            break;
        case GLFW_KEY_E:
            handle_interaction();
            break;
        case GLFW_KEY_Q:
            horror_mode = !horror_mode;
            if (horror_mode)
                audio_manager.play_sound("sounds/horror-mode.wav");
            break;
        case GLFW_KEY_R:
            current_room = (current_room == Room::KITCHEN)? Room::BEDROOM : Room::KITCHEN;
            position = room_spawn();
            break;
    }
}

inline void transition(GLFWwindow* window, float dt) {
    glfwGetCursorPos(window, &cur_mouse_position.x, &cur_mouse_position.y);
    glm::dvec2 delta = cur_mouse_position - prev_mouse_position;
    prev_mouse_position = cur_mouse_position;

    if (interacting)
        return;

    float yaw = std::atan2(forward.z, forward.x);
    float pitch = std::asin(std::clamp(forward.y, -1.0f, 1.0f));

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        yaw += delta.x * MOUSE_SENSITIVITY;
        pitch -= delta.y * MOUSE_SENSITIVITY;
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        yaw -= TURN_SPEED * dt;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        yaw += TURN_SPEED * dt;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        pitch += TURN_SPEED * dt;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        pitch -= TURN_SPEED * dt;

    pitch = std::clamp(pitch, glm::radians(-89.0f), glm::radians(89.0f));

    forward.x = std::cos(yaw) * std::cos(pitch);
    forward.y = std::sin(pitch);
    forward.z = std::sin(yaw) * std::cos(pitch);
    forward = glm::normalize(forward);

    glm::vec3 f = glm::normalize(glm::vec3(forward.x, 0.0f, forward.z));
    glm::vec3 r = glm::normalize(glm::cross(f, glm::vec3(0.0f, 1.0f, 0.0f)));

    glm::vec3 move(0.0f);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) move += f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) move -= f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) move += r;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) move -= r;

    const glm::vec3 room = room_offset();
    if (glm::length(move) > 0.0f) {
        const auto playStep = [](float current, float proposed, float lower, float upper) {
            static double nextStep = 0.0;
            const double now = glfwGetTime();
            if (now >= nextStep && current != std::clamp(proposed, lower, upper)) {
                audio_manager.play_sound("sounds/walking.wav");
                nextStep = now + 0.4;
            }
        };

        glm::vec3 position_change = move * SPEED * dt;
        if(!hits_obstacle(position + glm::vec3(position_change.x, 0.0f, 0.0f))) {
            playStep(position.x, position.x + position_change.x, PLAYER_RADIUS, room_size().x - PLAYER_RADIUS);
            position.x += position_change.x;
        }
        if(!hits_obstacle(position + glm::vec3(0.0f, 0.0f, position_change.z))) {
            playStep(position.z, position.z + position_change.z, room.z + PLAYER_RADIUS, room.z + room_size().z - PLAYER_RADIUS);
            position.z += position_change.z;
        }
    }

    const glm::vec3 unclamped = position;
    position.x = std::clamp(position.x, PLAYER_RADIUS, room_size().x - PLAYER_RADIUS);
    position.z = std::clamp(position.z, room.z + PLAYER_RADIUS, room.z + room_size().z - PLAYER_RADIUS);

    static bool wasClamped = false;
    const bool clamped = position != unclamped;
    if (clamped && !wasClamped)
        audio_manager.play_sound("sounds/wall-hit.wav");
    wasClamped = clamped;
}
