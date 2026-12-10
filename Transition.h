#pragma once

#include <State.h>
#include <GLFW/glfw3.h>
#include "CONSTANTS.h"
#include <algorithm>
#include <cmath>

glm::dvec2 prev_mouse_position{0.0};
glm::dvec2 cur_mouse_position{0.0};

inline void transition(GLFWwindow* window, float dt) {
    glfwGetCursorPos(window, &cur_mouse_position.x, &cur_mouse_position.y);

    glm::dvec2 delta = cur_mouse_position - prev_mouse_position;
    prev_mouse_position = cur_mouse_position;

    float yaw = std::atan2(forward.z, forward.x);
    float pitch = std::asin(std::clamp(forward.y, -1.0f, 1.0f));

    yaw += delta.x * MOUSE_SENSITIVITY;
    pitch -= delta.y * MOUSE_SENSITIVITY;

    pitch = std::clamp(pitch, glm::radians(-89.0f), glm::radians(89.0f));

    forward.x = std::cos(yaw) * std::cos(pitch);
    forward.y = std::sin(pitch);
    forward.z = std::sin(yaw) * std::cos(pitch);
    forward = glm::normalize(forward);

    glm::vec3 f = glm::normalize(glm::vec3(forward.x, 0.0f, forward.z));
    glm::vec3 r = glm::normalize(glm::cross(f, glm::vec3(0.0f, 1.0f, 0.0f)));

    if (glfwGetKey(window, GLFW_KEY_W)) position += f * dt * SPEED; 
    else if (glfwGetKey(window, GLFW_KEY_A)) position -= r * dt * SPEED;
    else if (glfwGetKey(window, GLFW_KEY_S)) position -= f * dt * SPEED;
    else if (glfwGetKey(window, GLFW_KEY_D)) position += r * dt * SPEED;
}
