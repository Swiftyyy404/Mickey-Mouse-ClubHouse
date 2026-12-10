#pragma once

#include "Mesh.h"
#include "Shader.h"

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
    std::vector<Mesh> meshes;
    std::string directory;

    void loadModel(std::string path);

    void processNode(aiNode *node, const aiScene *scene);

    Mesh processMesh(aiMesh *mesh, const aiScene *scene);

    std::vector<Texture> loadMaterialTextures(
        aiMaterial *mat,
        aiTextureType type,
        std::string typeName
    );
};