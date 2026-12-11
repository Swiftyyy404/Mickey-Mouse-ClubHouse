#pragma once

#include "render/AnimatedModel.h"
#include "render/Model.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/config.h>

#include <stdexcept>
#include <iostream>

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
    Assimp::Importer importer;

    importer.SetPropertyInteger(AI_CONFIG_PP_LBW_MAX_WEIGHTS, 4);

    const aiScene* scene = importer.ReadFile(
        path,
        aiProcess_Triangulate |
        aiProcess_GenSmoothNormals |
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

void AnimatedModel::processNode(aiNode* node, const aiScene* scene) {
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes.push_back(processMesh(mesh, scene));
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene);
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
    return Mesh(vertices, indices, textures);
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
