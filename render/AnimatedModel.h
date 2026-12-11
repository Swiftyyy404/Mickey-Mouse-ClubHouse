#pragma once

#include "render/Mesh.h"
#include "render/AnimationTypes.h"
#include "render/Animation.h"

#include <assimp/scene.h>

#include <vector>
#include <string>
#include <unordered_map>

class AnimatedModel {
  public:
    AnimatedModel(const std::string& path);

    void draw(Shader& shader);

    std::unordered_map<std::string, BoneInfo>& getBoneInfoMap();
    int& getBoneCount();
    const std::vector<Animation>& getAnimations() const;

    void exterminate();

  private:
    std::vector<Mesh> meshes;
    std::string directory;

    std::unordered_map<std::string, BoneInfo> boneInfoMap;
    int boneCounter = 0;
    std::vector<Animation> animations;

    void loadModel(const std::string& path);

    void processNode(aiNode* node, const aiScene* scene);
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);

    void setVertexBoneData(Vertex& vertex, int boneID, float weight);
    void extractBoneWeights(std::vector<Vertex>& vertices,aiMesh* mesh);

    void loadAnimations(const aiScene* scene);
};
