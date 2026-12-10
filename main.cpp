#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION

#define GLFW_INCLUDE_NONE
#include "Transition.h"

#include "CONSTANTS.h"
#include "render/Renderer.h"

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
    if (height > 0)
        aspect_ratio = (float)width / height;
}

void key_callback(GLFWwindow* window, int key, int, int action, int) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    //TODO: REMOVE
    if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
        camera_view = CameraView::FIRST_PERSON;
    }
    if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
        camera_view = CameraView::THIRD_PERSON;
    }
    if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
        camera_view = CameraView::TOP;
    }
    if (key == GLFW_KEY_4 && action == GLFW_PRESS) {
        camera_view = CameraView::FRONT;
    }
    if (key == GLFW_KEY_5 && action == GLFW_PRESS) {
        camera_view = CameraView::SIDE;
    }
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Meow", nullptr, nullptr);

    glfwMakeContextCurrent(window);

    gladLoadGL(glfwGetProcAddress);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    init_renderer();
    glfwGetCursorPos(window, &prev_mouse_position.x, &prev_mouse_position.y);
    float prev = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        float cur = glfwGetTime();
        float dt = cur - prev;
        prev = cur;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        render();
        transition(window, dt);
    
        glfwSwapBuffers(window);
    }

    exterminate();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
