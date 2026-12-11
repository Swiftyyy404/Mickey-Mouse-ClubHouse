#pragma once

#include "render/AnimationTypes.h"
#include "render/Bone.h"

#include <assimp/scene.h>

#include <string>
#include <vector>
#include <unordered_map>

class AnimatedModel;

class Animation {
  public:
    Animation(
        const aiScene* scene,
        const aiAnimation* animation,
        AnimatedModel* model
    );

    const Bone* findBone(const std::string& name) const;

    const std::string& getName() const;
    float getDuration() const;
    float getTicksPerSecond() const;

    const Node& getRootNode() const;

    const std::unordered_map<std::string, BoneInfo>&
        getBoneInfoMap() const;

  private:
    std::string name;

    float duration;
    float ticksPerSecond;

    std::vector<Bone> bones;
    Node rootNode;

    std::unordered_map<std::string, BoneInfo> boneInfoMap;

    void readMissingBones(
        const aiAnimation* animation,
        AnimatedModel& model
    );

    void readHierarchyData(
        Node& dest,
        const aiNode* src
    );
};