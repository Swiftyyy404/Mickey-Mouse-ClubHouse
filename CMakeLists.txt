cmake_minimum_required(VERSION 3.22)
project(Project2 C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9)
    message(FATAL_ERROR "GCC ${CMAKE_CXX_COMPILER_VERSION} is too old. Select the 64-bit MinGW-w64 kit (GCC 9 or newer) in VS Code.")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
foreach(cfg Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER ${cfg} CFG)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CFG} ${CMAKE_SOURCE_DIR})
endforeach()

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.c)

set(IMGUI_DIR external/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

set(BUILD_SHARED_LIBS            OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS           OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS    OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES         OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL               OFF CACHE BOOL "" FORCE)
set(ASSIMP_NO_EXPORT             ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB            ON  CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS    OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER    ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER    ON  CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER   ON  CACHE BOOL "" FORCE)
add_subdirectory(external/assimp EXCLUDE_FROM_ALL)

add_executable(Project2 ${PROJECT_SOURCES} ${IMGUI_SOURCES})

target_include_directories(Project2 PRIVATE
    src
    external/include
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_compile_definitions(Project2 PRIVATE GLFW_INCLUDE_NONE _CRT_SECURE_NO_WARNINGS)

target_link_directories(Project2 PRIVATE external/lib)
target_link_libraries(Project2 PRIVATE assimp glfw3 opengl32 gdi32 user32 shell32)

if(MINGW)
    target_link_options(Project2 PRIVATE -static -static-libgcc -static-libstdc++)
endif()
