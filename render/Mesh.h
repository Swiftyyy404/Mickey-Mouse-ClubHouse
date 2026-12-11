#pragma once

#include <glm/glm.hpp>

#include <render/Shader.h>

#include <string>
#include <vector>

struct Vertex {
    glm::vec3 pos;
    glm::vec3 n;
    glm::vec2 texture;

    int boneIDs[4] = {-1, -1, -1, -1};
    float weights[4] = {0.0f, 0.0f, 0.0f, 0.0f};
};

struct Texture {
    unsigned int id;
    std::string type;
};

class Mesh {
    public:
        std::vector<Vertex>       vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture>      textures;

        Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures);
        void draw(Shader &shader);
        void updateVertices();
        glm::vec4 baseColor{0.25f, 0.65f, 0.95f, 1.0f};
        void exterminate();
    private:
        unsigned int VAO, VBO, EBO;
        void setupMesh();
}; 
