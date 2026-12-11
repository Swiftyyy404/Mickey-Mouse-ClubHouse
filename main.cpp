#include <glad/gl.h>

#define GLFW_INCLUDE_NONE
#include "Transition.h"
#include "Hud.h"

#include "CONSTANTS.h"
#include "render/Renderer.h"

#include <filesystem>
#include <exception>
#include <iostream>
#include <system_error>

void framebuffer_size_callback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
    if (height > 0)
        aspect_ratio = (float)width / height;
}

int main(int argc, char** argv) {
    if (argc > 0) {
        std::error_code error;
        const std::filesystem::path executablePath = std::filesystem::absolute(argv[0], error);
        if (error) {
            std::cerr << "Failed to resolve executable path: " << error.message() << '\n';
            return 1;
        }

        std::filesystem::current_path(executablePath.parent_path(), error);
        if (error) {
            std::cerr << "Failed to set runtime asset directory: " << error.message() << '\n';
            return 1;
        }
    }

    glfwSetErrorCallback([](int, const char* description) {
        std::cerr << "GLFW error: " << description << '\n';
    });
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW.\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Meow", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create the OpenGL window.\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGL()) {
        std::cerr << "Failed to load OpenGL functions.\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    try {
        init_renderer();
    } catch (const std::exception& error) {
        std::cerr << "Failed to initialize renderer: " << error.what() << '\n';
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
    init_hud(window);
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
        draw_hud();
    
        glfwSwapBuffers(window);
    }

    shutdown_hud();
    exterminate();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
