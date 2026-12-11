cmake_minimum_required(VERSION 3.22)
project(MickyMouseClubHouse LANGUAGES C CXX)

option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

add_subdirectory(external/glfw-3.5.1)
add_subdirectory(external/glm)

set(ASSIMP_BUILD_TESTS OFF)
set(ASSIMP_BUILD_USE_CCACHE OFF)
set(ASSIMP_BUILD_ZLIB ON)
set(ASSIMP_INSTALL OFF)
set(ASSIMP_IGNORE_GIT_HASH ON)
set(ASSIMP_WARNINGS_AS_ERRORS OFF)
add_subdirectory(external/assimp)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui)
add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_path(STB_IMAGE_INCLUDE_DIR
    NAMES stb_image.h
    HINTS "${CMAKE_CURRENT_SOURCE_DIR}/external/third_party" ${CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES}
    PATH_SUFFIXES stb
    REQUIRED
)

# The dependency setup also configures before the first application source is added.
file(GLOB sources CONFIGURE_DEPENDS "*.cpp" "*.c++")
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
   AND NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/main.c++")
    return()
endif()

add_executable(${PROJECT_NAME}
    ${sources}
    external/glad/src/glad.c
    render/Mesh.cpp
    render/Model.cpp
    render/Renderer.cpp
    render/Shader.cpp
    render/Object.cpp
    render/Player.cpp
)
set_property(SOURCE render/Model.cpp APPEND PROPERTY COMPILE_DEFINITIONS STB_IMAGE_IMPLEMENTATION)
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    external/glad/include
    external/third_party
    "${STB_IMAGE_INCLUDE_DIR}"
)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw OpenGL::GL glm::glm assimp::assimp imgui)

add_custom_target(copy_runtime_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/models"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/models/empty-room/EmptyRoom.obj"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models/empty-room/EmptyRoom.obj"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/models/empty-room/EmptyRoom.mtl"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/models/empty-room/EmptyRoom.mtl"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/render/shaders"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/render/shaders"
    VERBATIM
)
add_dependencies(${PROJECT_NAME} copy_runtime_assets)

if(UNIX AND NOT APPLE)
    find_package(Threads REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads m ${CMAKE_DL_LIBS})
endif()
