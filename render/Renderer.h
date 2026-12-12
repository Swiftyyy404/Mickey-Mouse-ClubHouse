#pragma once

#include <render/Model.h>
#include <render/Object.h>
#include <render/AnimatedObject.h>
#include <vector>

inline std::vector<AnimatedObject*> animated_objects;
inline std::vector<Object*> static_objects;

// define objects here
// say we want a cube at <1, 0, 1>
// create a cube object and pass vec3 = <1, 0, 1> as its position, and append it to objects
void init_renderer();

// iterate over all objects in the vector
// render the objects
void render(float dt);

// unloads the models in the objects array
void exterminate();
