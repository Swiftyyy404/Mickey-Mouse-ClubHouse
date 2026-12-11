#include "Model.h"

#include <glad/gl.h>
#include <stb_image.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <iostream>

static unsigned int TextureFromFile(
    const char* path,
    const std::string& directory,
    const aiTexture* embedded
);

Model::Model(const std::string& path) {
    loadModel(path);
}

glm::vec3 Model::getMin() const {
    return minimum.x <= maximum.x ? minimum : glm::vec3(0.0f);
}

glm::vec3 Model::getMax() const {
    return minimum.x <= maximum.x ? maximum : glm::vec3(0.0f);
}

std::pair<glm::vec3, glm::vec3> Model::getBoundsAtMaxZ() const {
    glm::vec3 surfaceMin = getMax();
    glm::vec3 surfaceMax = getMin();

    for (const Mesh& mesh : meshes) {
        for (const Vertex& vertex : mesh.vertices) {
            if (vertex.pos.z == maximum.z) {
                surfaceMin = glm::min(surfaceMin, vertex.pos);
                surfaceMax = glm::max(surfaceMax, vertex.pos);
            }
        }
    }

    return {surfaceMin, surfaceMax};
}

void Model::draw(Shader &shader) {
    for (unsigned int i = 0; i < meshes.size(); i++) {
        meshes[i].draw(shader);
    }
}

void Model::loadModel(std::string path) {
    Assimp::Importer import;

    const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);

    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << '\n';
        return;
    }

    size_t pos = path.find_last_of("/\\");
    directory = (pos == std::string::npos) ? "." : path.substr(0, pos);

    processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode *node, const aiScene *scene) {
    for (unsigned int i = 0; i < node->mNumMeshes; i++) {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];

        meshes.push_back(processMesh(mesh, scene));
    }

    for (unsigned int i = 0; i < node->mNumChildren; i++) {
        processNode(node->mChildren[i], scene);
    }
}

Mesh Model::processMesh(aiMesh *mesh, const aiScene *scene) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
        Vertex vertex;

        vertex.pos = glm::vec3(
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        );
        minimum = glm::min(minimum, vertex.pos);
        maximum = glm::max(maximum, vertex.pos);

        vertex.n = glm::vec3(0.0f);

        if (mesh->HasNormals()) {
            vertex.n = glm::vec3(
                mesh->mNormals[i].x,
                mesh->mNormals[i].y,
                mesh->mNormals[i].z
            );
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
        aiFace face = mesh->mFaces[i];

        for (unsigned int j = 0; j < face.mNumIndices; j++) {
            indices.push_back(face.mIndices[j]);
        }
    }

    if (mesh->mMaterialIndex < scene->mNumMaterials) {
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        aiTextureType colorType = material->GetTextureCount(aiTextureType_BASE_COLOR) > 0
            ? aiTextureType_BASE_COLOR : aiTextureType_DIFFUSE;
        std::vector<Texture> diffuseMaps = loadMaterialTextures(material, colorType,"texture_diffuse", directory, scene);

        textures.insert(textures.end(), diffuseMaps.begin(),diffuseMaps.end());

        std::vector<Texture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR,"texture_specular", directory, scene);

        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
    }

    return Mesh(vertices, indices, textures);
}

std::vector<Texture> Model::loadMaterialTextures(
    aiMaterial *mat,
    aiTextureType type,
    std::string typeName,
    const std::string& directory,
    const aiScene* scene
) {
    std::vector<Texture> textures;

    for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
        aiString str;
        mat->GetTexture(type, i, &str);

        Texture texture;

        texture.id = TextureFromFile(str.C_Str(), directory, scene->GetEmbeddedTexture(str.C_Str()));
        texture.type = typeName;

        if (texture.id != 0) {
            textures.push_back(texture);
        }
    }

    return textures;
}

static unsigned int TextureFromFile(const char* path, const std::string& directory, const aiTexture* embedded) {
    std::string filename = directory + "/" + path;

    int width, height, nrComponents;

    unsigned char* data;
    if (!embedded) {
        data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
    } else if (embedded->mHeight == 0) {
        data = stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(embedded->pcData),
                                     embedded->mWidth, &width, &height, &nrComponents, 0);
    } else {
        width = embedded->mWidth;
        height = embedded->mHeight;
        nrComponents = 4;
        data = reinterpret_cast<unsigned char*>(embedded->pcData);
    }

    if (!data) {
        std::cout << "Texture failed to load: " << filename << '\n';
        return 0;
    }

    unsigned int textureID;
    glGenTextures(1, &textureID);

    GLenum format;

    if (nrComponents == 1) format = GL_RED;
    else if (nrComponents == 2) format = GL_RG;
    else if (nrComponents == 3) format = GL_RGB;
    else format = GL_RGBA;

    glBindTexture(GL_TEXTURE_2D, textureID);

    GLint previousAlignment;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousAlignment);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    GLenum sourceFormat = embedded && embedded->mHeight != 0 ? GL_BGRA : format;

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        sourceFormat,
        GL_UNSIGNED_BYTE,
        data
    );

    glPixelStorei(GL_UNPACK_ALIGNMENT, previousAlignment);

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    if (!embedded || embedded->mHeight == 0) {
        stbi_image_free(data);
    }

    return textureID;
}

void Model::exterminate() {
    for (auto& mesh : meshes) {
        mesh.exterminate();
    }
    meshes.clear();
    minimum = glm::vec3(std::numeric_limits<float>::max());
    maximum = glm::vec3(std::numeric_limits<float>::lowest());
}
