#pragma once

#include "render/Mesh.h"
#include "render/AnimationTypes.h"
#include "render/Animation.h"

#include <assimp/scene.h>
#include <assimp/Importer.hpp>

#include <vector>
#include <limits>
#include <string>
#include <unordered_map>

class AnimatedModel {
  public:
    AnimatedModel(const std::string& path);

    void draw(Shader& shader);
    void draw(Shader& shader, const std::unordered_map<std::string, glm::mat4>& transforms, int clip, float time);
    glm::vec3 getMin() const { return minimum; }
    glm::vec3 getMax() const { return maximum; }

    std::unordered_map<std::string, BoneInfo>& getBoneInfoMap();
    int& getBoneCount();
    const std::vector<Animation>& getAnimations() const;

    void exterminate();

  private:
    Assimp::Importer importer;
    const aiScene* scene = nullptr;
    std::vector<Mesh> meshes;
    std::vector<std::string> meshNodes;
    std::vector<const aiMesh*> sourceMeshes;
    glm::vec3 minimum{std::numeric_limits<float>::max()};
    glm::vec3 maximum{std::numeric_limits<float>::lowest()};
    std::string directory;

    std::unordered_map<std::string, BoneInfo> boneInfoMap;
    int boneCounter = 0;
    std::vector<Animation> animations;

    void loadModel(const std::string& path);

    void processNode(aiNode* node, const aiScene* scene, const glm::mat4& parent = glm::mat4(1.0f));
    Mesh processMesh(aiMesh* mesh, const aiScene* scene);

    void setVertexBoneData(Vertex& vertex, int boneID, float weight);
    void extractBoneWeights(std::vector<Vertex>& vertices,aiMesh* mesh);

    void loadAnimations(const aiScene* scene);
};
