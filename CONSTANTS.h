#pragma once

#define SCREEN_WIDTH static_cast<float>(1280)
#define SCREEN_HEIGHT static_cast<float>(720)

#define MOUSE_SENSITIVITY static_cast<float>(0.003)
#define TURN_SPEED static_cast<float>(1.5)
#define PLAYER_RADIUS static_cast<float>(30)   // how close the player can get to the room edge
#define SPEED static_cast<float>(300)

#define PLAYER_HEIGHT static_cast<float>(100)

#define ROOM_SIZE 1000

#define FOV 60.0f
#define EYE_HEIGHT (PLAYER_HEIGHT * 0.93f)

#define TP_HEIGHT 30.0f
#define TP_DISTANCE 170.f
#define TP_SHOULDER 35.0f

#define SCENE_HALF_SIZE (ROOM_SIZE / 2.0f)  // half the size of each room (used as x and z center)
#define SCENE_HEIGHT 300.0f                 // TODO: set to tallest thing in the room (prob ceiling)

#define KITCHEN_FLOOR_SIZE (glm::vec3(ROOM_SIZE, 1.0f, ROOM_SIZE))
#define KITCHEN_FLOOR_POSITION (glm::vec3(SCENE_HALF_SIZE, 0.0f, SCENE_HALF_SIZE))

#define KITCHEN_STOVE_SIZE (glm::vec3(80.0f, 181.46f, 85.0f))
#define KITCHEN_STOVE_POSITION (glm::vec3(110.0f, 0.0f, 735.0f))

#define KITCHEN_COUNTER_SIZE (glm::vec3(100.0f, 172.36f, 280.0f))
#define KITCHEN_COUNTER_POSITION (glm::vec3(125.0f, 0.0f, 535.0f))

#define KITCHEN_TABLE_SIZE (glm::vec3(215.0f, 71.93f, 95.0f))
#define KITCHEN_TABLE_POSITION (glm::vec3(780.0f, 0.0f, 430.0f))

#define KITCHEN_CHAIR_SIZE (glm::vec3(50.0f, 100.59f, 55.0f))
#define KITCHEN_CHAIR_POSITION (glm::vec3(780.0f, 0.0f, 515.0f))

#define KITCHEN_OVEN_SIZE (glm::vec3(85.0f, 170.28f, 85.0f))
#define KITCHEN_OVEN_POSITION (glm::vec3(110.0f, 0.0f, 900.0f))

#define KITCHEN_TRASH_CAN_SIZE (glm::vec3(40.0f, 60.0f, 40.0f))
#define KITCHEN_TRASH_CAN_POSITION (glm::vec3(125.0f, 0.0f, 335.0f))

#define KITCHEN_FRIDGE_SIZE (glm::vec3(95.0f, 220.0f, 100.0f))
#define KITCHEN_FRIDGE_POSITION (glm::vec3(110.0f, 0.0f, 235.0f))

#define KITCHEN_CABINET_SIZE (glm::vec3(90.0f, 190.0f, 135.0f))
#define KITCHEN_CABINET_POSITION (glm::vec3(880.0f, 0.0f, 760.0f))

#define BEDROOM_FLOOR_SIZE (glm::vec3(ROOM_SIZE, 1.0f, ROOM_SIZE))
#define BEDROOM_FLOOR_POSITION (glm::vec3(SCENE_HALF_SIZE, 0.0f, ROOM_SIZE + SCENE_HALF_SIZE))

#define BEDROOM_TABLETOP_Y 70.6024f

#define BEDROOM_LAMP_SIZE (glm::vec3(18.0f, 47.23f, 18.0f))
#define BEDROOM_LAMP_POSITION (glm::vec3(735.0f, BEDROOM_TABLETOP_Y, 1255.0f))

#define BEDROOM_TABLE_SIZE (glm::vec3(200.0f, 80.0f, 75.0f))
#define BEDROOM_TABLE_POSITION (glm::vec3(765.0f, 0.0f, 1255.0f))

#define BEDROOM_BED_FRAME_SIZE (glm::vec3(210.0f, 180.07f, 300.0f))
#define BEDROOM_BED_FRAME_POSITION (glm::vec3(765.0f, 0.0f, 1690.0f))

#define BEDROOM_TV_SIZE (glm::vec3(84.70f, 81.11f, 83.78f))
#define BEDROOM_TV_POSITION (glm::vec3(580.0f, 0.0f, 1650.0f))


#define BEDROOM_BOOK_SIZE (glm::vec3(35.0f, 35.0f, 30.0f))
#define BEDROOM_BOOK_POSITION (glm::vec3(790.0f, BEDROOM_TABLETOP_Y + 0.5f, 1255.0f))
#define BEDROOM_FAN_SIZE (glm::vec3(65.0f, 150.0f, 65.0f))
#define BEDROOM_FAN_POSITION (glm::vec3(420.0f, 0.0f, 1500.0f))
#define BEDROOM_CURTAINS_SIZE (glm::vec3(260.0f, 240.0f, 30.0f))
#define BEDROOM_CURTAINS_POSITION (glm::vec3(500.0f, 40.0f, 1980.0f))

#define BEDROOM_PHONE_SIZE (glm::vec3(22.0f, 22.0f, 22.0f))
#define BEDROOM_PHONE_POSITION (glm::vec3(830.0f, BEDROOM_TABLETOP_Y + 0.5f, 1255.0f))

#define INTERACTION_RANGE 140
#define INTERACTION_ANGLE 20

#define INTERACTION_CAMERA_PADDING 1.15f