#pragma once
#include "CONSTANTS.h"
#include <glm/glm.hpp>

inline glm::vec3 position{500.0f, PLAYER_HEIGHT, 150.0f};
inline glm::vec3 forward = glm::normalize(glm::vec3(0.0f, -0.3f, 1.0f));
