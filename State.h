#pragma once
#include "CONSTANTS.h"
#include <glm/glm.hpp>

enum class CameraView {
    FIRST_PERSON,
    THIRD_PERSON,
    TOP,
    FRONT,
    SIDE
};

inline glm::vec3 position{500.0f, PLAYER_HEIGHT, 150.0f};
inline glm::vec3 forward = glm::normalize(glm::vec3(0.0f, -0.3f, 1.0f));
inline CameraView camera_view = CameraView::FIRST_PERSON;
inline float aspect_ratio = (float) SCREEN_WIDTH / SCREEN_HEIGHT;  // fel state 3ashan when window resizes, we can update this value
