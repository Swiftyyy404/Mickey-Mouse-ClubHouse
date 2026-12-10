#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"
#include "CONSTANTS.h"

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

    glm::mat4 view = glm::lookAt(position, position + forward, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projection = glm::perspective(glm::radians(60.0f), (float) SCREEN_WIDTH / SCREEN_HEIGHT, 0.1f, 100.0f);
  
    shader->setMat4("view", view);
    shader->setMat4("projection", projection);
    
    cubeObject.draw(*shader);
}

void exterminate() {
    cube->exterminate();
    delete cube;

    shader->exterminate();
    delete shader;
}
