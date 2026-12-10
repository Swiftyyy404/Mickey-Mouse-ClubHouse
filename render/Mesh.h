#pragma once

#include <glm/glm.hpp>

#include <render/Shader.h>

#include <string>
#include <vector>

struct Vertex {
    glm::vec3 pos;
    glm::vec3 n;
    glm::vec2 texture;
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
        void exterminate();
    private:
        unsigned int VAO, VBO, EBO;
        void setupMesh();
}; 
