#include <render/Model.h>
#include <vector>

// define objects here
// say we want a cube at <1, 0, 1>
// create a cube object and pass vec3 = <1, 0, 1> as its position, and append it to objects
void init_renderer();

// iterate over all objects in the vector
// render the objects
void render(float dt = 0.0f);

// unloads the models in the objects array
void exterminate();
