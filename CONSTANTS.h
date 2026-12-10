#pragma once

#define SCREEN_WIDTH static_cast<float>(1280)
#define SCREEN_HEIGHT static_cast<float>(720)

#define MOUSE_SENSITIVITY static_cast<float>(0.003)
#define SPEED static_cast<float>(300)

#define PLAYER_HEIGHT static_cast<float>(100)

#define ROOM_SIZE 1000

#define FOV 60.0f
#define EYE_HEIGHT (PLAYER_HEIGHT * 0.93f) // the height of camera from feet

#define TP_HEIGHT 30.0f
#define TP_DISTANCE 170.f
#define TP_SHOULDER 35.0f

#define SCENE_HALF_SIZE (ROOM_SIZE / 2.0f)  // half the size of each room (used as x and z center)
#define SCENE_HEIGHT 300.0f                 // TODO: set to tallest thing in the room (prob ceiling)

