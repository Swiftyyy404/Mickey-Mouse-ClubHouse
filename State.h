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

enum class Room {
    KITCHEN,
    BEDROOM,
};

inline glm::vec3 position{500.0f, 0.0f, 1500.0f};
inline glm::vec3 forward = glm::normalize(glm::vec3(0.0f, -0.3f, 1.0f));
inline CameraView camera_view = CameraView::FIRST_PERSON;
inline float aspect_ratio = SCREEN_WIDTH / SCREEN_HEIGHT;  // fel state 3ashan when window resizes, we can update this value
inline Room current_room = Room::BEDROOM;
inline bool horror_mode = false;

inline bool interacting = false;

inline glm::vec3 room_offset() {
    return glm::vec3(0.0f, 0.0f, current_room == Room::KITCHEN ? 0.0f : static_cast<float>(ROOM_SIZE));
}
