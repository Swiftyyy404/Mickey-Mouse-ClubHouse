#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <optional>

Model* cube;
Shader* shader;

void init_renderer() {
    cube = new Model("models/cube.obj");
    shader = new Shader("render/shaders/VertexShader.glsl", "render/shaders/FragSheder.glsl");
}

void render() {
    Object cubeObject(cube);
    shader->use();

    cubeObject.draw(*shader);
}

void exterminate() {
    cube->exterminate();
    delete cube;

    shader->exterminate();
    delete shader;
}
