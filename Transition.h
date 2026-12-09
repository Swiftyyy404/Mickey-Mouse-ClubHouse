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

    glm::vec3 u = glm::normalize(glm::cross(forward, glm::vec3(0.0f, 1.0f, 0.0f)));
    glm::vec3 v = glm::cross(u, forward);
    
    float dx = (float) delta.x * MOUSE_SENSITIVITY;
    float dy = (float) delta.y * MOUSE_SENSITIVITY;

    glm::vec3 change = dx * u + dy * v;
    forward = glm::normalize(forward + change * dt);
}
