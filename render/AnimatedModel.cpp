#include "render/AnimatedModel.h"
#include "render/Model.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/config.h>

#include <stdexcept>
#include <iostream>
#include <algorithm>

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

AnimatedModel::AnimatedModel(const std::string& path) {
    loadModel(path);
}

void AnimatedModel::loadModel(const std::string& path) {

    importer.SetPropertyInteger(AI_CONFIG_PP_LBW_MAX_WEIGHTS, 4);

    scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |
        aiProcess_FlipUVs |
        aiProcess_GenSmoothNormals |
        aiProcess_TransformUVCoords |
        aiProcess_LimitBoneWeights
    );

    if (!scene ||
        (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) ||
        !scene->mRootNode) {

        throw std::runtime_error(importer.GetErrorString());
    }

    size_t separator = path.find_last_of("/\\");

    directory = separator == std::string::npos ? "." : path.substr(0, separator);

    processNode(scene->mRootNode, scene);
    loadAnimations(scene);
}

void AnimatedModel::processNode(aiNode* node, const aiScene* scene, const glm::mat4& parent) {
    const glm::mat4 transform = parent * convertMatrix(node->mTransformation);
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(processMesh(mesh, scene));
        meshNodes.emplace_back(node->mName.C_Str());
        sourceMeshes.push_back(mesh);
        for (const Vertex& vertex : meshes.back().vertices) {
            const glm::vec3 point(transform * glm::vec4(vertex.pos, 1.0f));
            minimum = glm::min(minimum, point);
            maximum = glm::max(maximum, point);
        }
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene, transform);
    }
}

Mesh AnimatedModel::processMesh(aiMesh* mesh, const aiScene* scene) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex{};

        vertex.pos = glm::vec3(
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        );

        if (mesh->HasNormals()) {
            vertex.n = glm::vec3(
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z
            );
        } else {
            vertex.n = glm::vec3(0.0f);
        }

        if (mesh->mTextureCoords[0]) {
            vertex.texture = glm::vec2(
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y
            );
        } else {
            vertex.texture = glm::vec2(0.0f);
        }

        vertices.push_back(vertex);
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
        aiFace& face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
    aiTextureType colorType = material->GetTextureCount(aiTextureType_BASE_COLOR) > 0
        ? aiTextureType_BASE_COLOR : aiTextureType_DIFFUSE;
    auto diffuseMaps = Model::loadMaterialTextures(material, colorType, "texture_diffuse", directory, scene);

    textures.insert(
        textures.end(),
        diffuseMaps.begin(),
        diffuseMaps.end()
    );

    auto specularMaps = Model::loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular", directory, scene);
    textures.insert(
        textures.end(),
        specularMaps.begin(),
        specularMaps.end()
    );

    extractBoneWeights(vertices, mesh);
    Mesh result(vertices, indices, textures);
    aiColor4D color(1.0f);
    if (material->Get(AI_MATKEY_BASE_COLOR, color) != AI_SUCCESS)
        material->Get(AI_MATKEY_COLOR_DIFFUSE, color);
    result.baseColor = glm::vec4(color.r, color.g, color.b, color.a);
    return result;
}

void AnimatedModel::setVertexBoneData(Vertex& vertex, int boneID, float weight) {
    for (int i = 0; i < 4; i++) {
        if (vertex.boneIDs[i] == -1) {
            vertex.boneIDs[i] = boneID;
            vertex.weights[i] = weight;

            return;
        }
    }
}

void AnimatedModel::extractBoneWeights(std::vector<Vertex>& vertices, aiMesh* mesh) {
    for (unsigned int i = 0; i < mesh->mNumBones; i++) {
        aiBone* bone = mesh->mBones[i];

        std::string boneName = bone->mName.C_Str();
        int boneID;

        if (boneInfoMap.find(boneName) == boneInfoMap.end()) {
            BoneInfo info;

            info.id = boneCounter;
            info.offset = convertMatrix(bone->mOffsetMatrix);

            boneInfoMap[boneName] = info;

            boneID = boneCounter;
            boneCounter++;
        } else {
            boneID = boneInfoMap.at(boneName).id;
        }

        for (unsigned int j = 0; j < bone->mNumWeights; j++) {
            aiVertexWeight& vertexWeight = bone->mWeights[j];

            unsigned int vertexID = vertexWeight.mVertexId;
            float weight = vertexWeight.mWeight;

            setVertexBoneData(
                vertices.at(vertexID),
                boneID,
                weight
            );
        }
    }
}

void AnimatedModel::loadAnimations(const aiScene* scene) {
    animations.reserve(scene->mNumAnimations);

    for (unsigned int i = 0; i < scene->mNumAnimations; i++) {
        animations.emplace_back(
            scene,
            scene->mAnimations[i],
            this
        );
    }
}

void AnimatedModel::draw(Shader& shader) {
    for (Mesh& mesh : meshes) {
        mesh.draw(shader);
    }
}

std::unordered_map<std::string, BoneInfo>& AnimatedModel::getBoneInfoMap() {
    return boneInfoMap;
}

int& AnimatedModel::getBoneCount() {
    return boneCounter;
}

const std::vector<Animation>& AnimatedModel::getAnimations() const {
    return animations;
}

void AnimatedModel::exterminate() {
    for (Mesh& mesh : meshes) {
        mesh.exterminate();
    }
}

void AnimatedModel::draw(Shader& shader,
    const std::unordered_map<std::string, glm::mat4>& transforms, int clip, float time) {
    const aiAnimation* animation = scene->mAnimations[clip];
    for (size_t i = 0; i < meshes.size(); ++i) {
        Mesh& mesh = meshes[i];
        const aiMesh* source = sourceMeshes[i];
        shader.setMat4("nodeTransform", transforms.at(meshNodes[i]));
        for (unsigned int c = 0; c < animation->mNumMorphMeshChannels; ++c) {
            const aiMeshMorphAnim* channel = animation->mMorphMeshChannels[c];
            if (channel->mName.C_Str() != meshNodes[i] && channel->mName != source->mName)
                continue;
            if (channel->mNumKeys == 0) continue;
            unsigned int k = 0;
            while (k + 1 < channel->mNumKeys && channel->mKeys[k + 1].mTime <= time) ++k;
            const aiMeshMorphKey& a = channel->mKeys[k];
            const aiMeshMorphKey& b = channel->mKeys[std::min(k + 1, channel->mNumKeys - 1)];
            const float factor = b.mTime > a.mTime
                ? std::clamp(float((time - a.mTime) / (b.mTime - a.mTime)), 0.0f, 1.0f) : 0.0f;
            for (unsigned int v = 0; v < source->mNumVertices; ++v) {
                const auto& p = source->mVertices[v];
                glm::vec3 position(p.x, p.y, p.z);
                for (unsigned int t = 0; t < a.mNumValuesAndWeights; ++t) {
                    const unsigned int target = a.mValues[t];
                    if (target >= source->mNumAnimMeshes) continue;
                    double nextWeight = 0.0;
                    for (unsigned int j = 0; j < b.mNumValuesAndWeights; ++j)
                        if (b.mValues[j] == target) nextWeight = b.mWeights[j];
                    const float weight = float(a.mWeights[t] * (1.0f - factor) + nextWeight * factor);
                    const aiAnimMesh* morph = source->mAnimMeshes[target];
                    if (morph->mVertices) {
                        const auto& q = morph->mVertices[v];
                        position += weight * glm::vec3(q.x - p.x, q.y - p.y, q.z - p.z);
                    }
                }
                mesh.vertices[v].pos = position;
            }
            mesh.updateVertices();
        }
        mesh.draw(shader);
    }
}
