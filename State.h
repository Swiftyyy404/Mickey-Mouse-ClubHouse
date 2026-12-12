#pragma once
#include "state/AudioManager.h"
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

inline glm::vec3 position = BEDROOM_FLOOR_POSITION;
inline glm::vec3 forward = glm::normalize(glm::vec3(0.0f, -0.3f, -1.0f));
inline CameraView camera_view = CameraView::FIRST_PERSON;
inline float aspect_ratio = SCREEN_WIDTH / SCREEN_HEIGHT;  // fel state 3ashan when window resizes, we can update this value
inline Room current_room = Room::BEDROOM;
inline bool horror_mode = false;
inline AudioManager audio_manager;

inline void set_camera_view(CameraView view) {
    if (camera_view != view) {
        camera_view = view;
        audio_manager.play_sound("sounds/camera-switch.wav");
    }
}

inline bool interacting = false;

inline glm::vec3 room_offset() {
    return current_room == Room::KITCHEN ? glm::vec3(0) : BEDROOM_ORIGIN;
}

inline glm::vec3 room_size() {
    return current_room == Room::KITCHEN ? KITCHEN_FLOOR_SIZE : BEDROOM_FLOOR_SIZE;
}

inline glm::vec3 room_spawn() {
    return current_room == Room::KITCHEN ? KITCHEN_FLOOR_POSITION : BEDROOM_FLOOR_POSITION;
}

inline glm::vec3 room_center() {
    return room_spawn() + glm::vec3(0, SCENE_HEIGHT * 0.5f, 0);
}

inline float overview_distance() {
    return glm::max(room_size().x, room_size().z);
}
