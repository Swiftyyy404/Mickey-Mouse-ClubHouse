#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION

#define GLFW_INCLUDE_NONE
#include "Transition.h"
#include "Hud.h"

#include "CONSTANTS.h"
#include "render/Renderer.h"

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
    if (height > 0)
        aspect_ratio = (float)width / height;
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
    init_hud(window);
    glfwGetCursorPos(window, &prev_mouse_position.x, &prev_mouse_position.y);
    float prev = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        audio_manager.updateMusic(false);

        float cur = glfwGetTime();
        float dt = cur - prev;
        prev = cur;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        render(dt);
        transition(window, dt);
        draw_hud();
    
        glfwSwapBuffers(window);
    }

    audio_manager.shutdown();
    shutdown_hud();
    exterminate();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
