#pragma once

#include <State.h>
#include <render/Renderer.h>
#include <GLFW/glfw3.h>
#include "CONSTANTS.h"
#include <algorithm>
#include <cmath>

inline glm::dvec2 prev_mouse_position{0.0};
inline glm::dvec2 cur_mouse_position{0.0};

inline void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if(action != GLFW_PRESS) 
        return;
    
    switch(key) {
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        case GLFW_KEY_1:
            camera_view = CameraView::TOP;
            break;
        case GLFW_KEY_2:
            camera_view = CameraView::FRONT;
            break;
        case GLFW_KEY_3:
            camera_view = CameraView::SIDE;
            break;
        case GLFW_KEY_4:
            camera_view = (camera_view == CameraView::FIRST_PERSON)? CameraView::THIRD_PERSON : CameraView::FIRST_PERSON;
            break;
        case GLFW_KEY_E:
            //TODO: DO THIS INTERACTION PART
            break;
        case GLFW_KEY_Q:
            //TODO: DO THIS HORROR EFFECT PART
            break;
        case GLFW_KEY_R:
            current_room = (current_room == Room::KITCHEN)? Room::BEDROOM : Room::KITCHEN;
            position = glm::vec3(500.0f, 0.0f, 500.0f) + room_offset();
            break;
    }
}

inline void transition(GLFWwindow* window, float dt) {
    float yaw = std::atan2(forward.z, forward.x);
    float pitch = std::asin(std::clamp(forward.y, -1.0f, 1.0f));

    glfwGetCursorPos(window, &cur_mouse_position.x, &cur_mouse_position.y);
    glm::dvec2 delta = cur_mouse_position - prev_mouse_position;
    prev_mouse_position = cur_mouse_position;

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

    bool ok = glm::length(move) > 0.0f;

    // for (const AnimatedObject* o : animated_objects) {
    //     auto min = o->getMin();
    //     auto max = o->getMax();

    //     if (((position + move * SPEED * dt).x >= min.x && (position + move * SPEED * dt).x <= max.x) &&
    //         (position + move * SPEED * dt).y >= min.y && (position + move * SPEED * dt).y <= max.y) {
    //         ok = false;
    //     }    
    // }   
    // for (const Object* o : static_objects) {
    //     auto min = o->getMin();
    //     auto max = o->getMax();
    
    //     if (((position + move * SPEED * dt).x >= min.x && (position + move * SPEED * dt).x <= max.x) &&
    //         (position + move * SPEED * dt).y >= min.y && (position + move * SPEED * dt).y <= max.y) {
    //         ok = false;
    //     }    
    // }   

    if (ok) {
        position += move * SPEED * dt;
    }

    glm::vec3 room = room_offset();
    position.x = std::clamp(position.x, PLAYER_RADIUS, ROOM_SIZE - PLAYER_RADIUS);
    position.z = std::clamp(position.z, room.z + PLAYER_RADIUS, room.z + ROOM_SIZE - PLAYER_RADIUS);
}