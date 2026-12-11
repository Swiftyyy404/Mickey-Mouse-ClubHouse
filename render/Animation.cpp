#include "render/Animation.h"
#include "render/AnimatedModel.h"

#include <stdexcept>
#include <utility>

namespace {
    glm::mat4 convertMatrix(const aiMatrix4x4& m) {
        return glm::mat4(
            m.a1, m.b1, m.c1, m.d1,
            m.a2, m.b2, m.c2, m.d2,
            m.a3, m.b3, m.c3, m.d3,
            m.a4, m.b4, m.c4, m.d4
        );
    }
}

Animation::Animation(const aiScene* scene, const aiAnimation* animation, AnimatedModel* model) {
    if (!scene || !scene->mRootNode || !animation || !model) {
        throw std::runtime_error("Invalid animation data");
    }

    name = animation->mName.C_Str();
    duration = static_cast<float>(animation->mDuration);

    ticksPerSecond = animation->mTicksPerSecond > 0
        ? static_cast<float>(animation->mTicksPerSecond)
        : 25.0f;

    readHierarchyData(rootNode, scene->mRootNode);
    readMissingBones(animation, *model);
}

void Animation::readHierarchyData(Node& dest, const aiNode* src) {
    dest.name = src->mName.C_Str();
    dest.transform = convertMatrix(src->mTransformation);

    dest.children.reserve(src->mNumChildren);

    for (unsigned int i = 0; i < src->mNumChildren; i++) {
        Node child;

        readHierarchyData(child, src->mChildren[i]);

        dest.children.push_back(std::move(child));
    }
}

void Animation::readMissingBones(
    const aiAnimation* animation,
    AnimatedModel& model
) {
    auto& modelBoneInfoMap = model.getBoneInfoMap();
    int& boneCounter = model.getBoneCount();

    bones.reserve(animation->mNumChannels);

    for (unsigned int i = 0; i < animation->mNumChannels; i++) {
        const aiNodeAnim* channel = animation->mChannels[i];

        std::string boneName = channel->mNodeName.C_Str();

        if (modelBoneInfoMap.find(boneName) == modelBoneInfoMap.end()) {
            BoneInfo info;

            info.id = boneCounter++;
            info.offset = glm::mat4(1.0f);

            modelBoneInfoMap[boneName] = info;
        }

        bones.emplace_back(
            boneName,
            modelBoneInfoMap.at(boneName).id,
            channel
        );
    }

    boneInfoMap = modelBoneInfoMap;
}

const Bone* Animation::findBone(const std::string& name) const {
    for (const Bone& bone : bones) {
        if (bone.getName() == name) {
            return &bone;
        }
    }

    return nullptr;
}

const std::string& Animation::getName() const {
    return name;
}

float Animation::getDuration() const {
    return duration;
}

float Animation::getTicksPerSecond() const {
    return ticksPerSecond;
}

const Node& Animation::getRootNode() const {
    return rootNode;
}

const std::unordered_map<std::string, BoneInfo>&
Animation::getBoneInfoMap() const {
    return boneInfoMap;
}