#pragma once

#include "utils/Mesh.h"
#include "utils/Shader.h"

#include <string>
#include <vector>
#include <limits>
#include <utility>
#include <assimp/scene.h>

class Model {
public:
    Model() = default;
    Model(const std::string& path);
    void draw(Shader &shader);
    void exterminate();
    glm::vec3 getMin() const;
    glm::vec3 getMax() const;
    std::pair<glm::vec3, glm::vec3> getBoundsAtMaxZ() const;

private:
    friend class AnimatedModel;

    std::vector<Mesh> meshes;
    glm::vec3 minimum{std::numeric_limits<float>::max()};
    glm::vec3 maximum{std::numeric_limits<float>::lowest()};
    std::string directory;

    void loadModel(std::string path);

    void processNode(aiNode *node, const aiScene *scene);

    Mesh processMesh(aiMesh *mesh, const aiScene *scene);

    static std::vector<Texture> loadMaterialTextures(
        aiMaterial *mat,
        aiTextureType type,
        std::string typeName,
        const std::string& directory,
        const aiScene* scene
    );
};
