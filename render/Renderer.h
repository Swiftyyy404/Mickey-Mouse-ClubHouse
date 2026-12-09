#include <render/Object.h>
#include <vector>

std::vector<Object> objects;

// define objects here
// say we want a cube at <1, 0, 1>
// create a cube object and pass vec3 = <1, 0, 1> as its position, and append it to objects
void init_objects();

// iterate over all objects in the vector
// render the objects
void render();

// unloads the models in the objects array
void exterminate();