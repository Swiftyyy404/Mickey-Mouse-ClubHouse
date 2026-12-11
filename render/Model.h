#pragma once

#include "utils/Mesh.h"
#include "utils/Shader.h"

#include <string>
#include <vector>
#include <assimp/scene.h>

class Model {
public:
    Model() = default;
    Model(const std::string& path);
    void draw(Shader &shader);
    void exterminate();

private:
    friend class AnimatedModel;

    std::vector<Mesh> meshes;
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
