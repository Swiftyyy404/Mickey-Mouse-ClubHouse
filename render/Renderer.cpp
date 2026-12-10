#include "Renderer.h"
#include "Model.h"
#include "State.h"
#include "render/Object.h"
#include "CONSTANTS.h"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <optional>
#include <algorithm>

Model* cube;
Shader* shader;

static glm::mat4 get_view() {
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const glm::vec3 center(0.0f, SCENE_HEIGHT / 2.0f, 0.0f);
    const float far_away = SCENE_HALF_SIZE * 2.0f;

    glm::vec3 eye = position + glm::vec3(0.0f, EYE_HEIGHT, 0.0f);
    
    switch (camera_view) {
        case CameraView::FIRST_PERSON:
            return glm::lookAt(eye, eye + forward, up);

        case CameraView::THIRD_PERSON: {
            glm::vec3 flat_forward = glm::normalize(glm::vec3(forward.x, 0.0f, forward.z));
            glm::vec3 right = glm::normalize(glm::cross(flat_forward, up));

            glm::vec3 cam = eye - forward * TP_DISTANCE + up * TP_HEIGHT + right * TP_SHOULDER;
            cam.y = std::max(cam.y, 0.2f);

            return glm::lookAt(cam, eye + right * TP_SHOULDER, up);
        }

        case CameraView::TOP:
            return glm::lookAt(glm::vec3(0.0f, far_away, 0.0f), glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, -1.0f));

        case CameraView::FRONT:
            return glm::lookAt(center + glm::vec3(0.0f, 0.0f, far_away), center, up);

        case CameraView::SIDE:
            return glm::lookAt(center + glm::vec3(far_away, 0.0f, 0.0f), center, up);

        default:
            return glm::mat4(1.0f);
    }
}

static glm::mat4 get_projection() {
    if (camera_view == CameraView::FIRST_PERSON || camera_view == CameraView::THIRD_PERSON)
        return glm::perspective(glm::radians(FOV), aspect_ratio, 0.1f, 100.0f);

    float need_half_w = SCENE_HALF_SIZE;
    float need_half_h = (camera_view == CameraView::TOP) ? SCENE_HALF_SIZE : (SCENE_HEIGHT / 2.0f);

    float half_h = std::max(need_half_h, need_half_w / aspect_ratio) * 1.1f;
    float half_w = half_h * aspect_ratio;

    return glm::ortho(-half_w, half_w, -half_h, half_h, 0.1f, SCENE_HALF_SIZE * 6.0f);
}

void init_renderer() {
    cube = new Model("models/cube.obj");
    shader = new Shader("render/shaders/VertexShader.glsl", "render/shaders/FragSheder.glsl");
}

void render() {
    Object cubeObject(cube);
    shader->use();

    glm::mat4 view = get_view();
    glm::mat4 projection = get_projection();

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
