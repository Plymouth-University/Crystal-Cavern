// Model.cpp - Assimp loading 
#include "Model.h"
#include <iostream>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

Model::Model(const std::string& path)
{
    LoadModel(path);
}

void Model::Draw() const
{
    for (const Mesh& mesh : meshes)
        mesh.Draw();
}

void Model::LoadModel(const std::string& path)
{
    Assimp::Importer importer;

    // Triangulate faces, flip UVs for OpenGL, generate normals if missing
    const aiScene* scene = importer.ReadFile(path,
        aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices);

    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode)
    {
        std::cout << "Assimp failed to load " << path << ": " << importer.GetErrorString() << std::endl;
        return;
    }

    ProcessNode(scene->mRootNode, scene);
}

// Each node can hold meshes and child nodes
void Model::ProcessNode(aiNode* node, const aiScene* scene)
{
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
        meshes.push_back(ProcessMesh(scene->mMeshes[node->mMeshes[i]]));

    for (unsigned int i = 0; i < node->mNumChildren; i++)
        ProcessNode(node->mChildren[i], scene);
}

// Copy Assimps vertex and face data into Vertex/index lists
Mesh Model::ProcessMesh(aiMesh* mesh)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex v;
        v.position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

        if (mesh->HasNormals())
            v.normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
        else
            v.normal = glm::vec3(0.0f, 1.0f, 0.0f);

        if (mesh->mTextureCoords[0])
            v.texCoord = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
        else
            v.texCoord = glm::vec2(0.0f);

        vertices.push_back(v);
    }

    // Each face is a triangle after aiProcess_Triangulate
    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        for (unsigned int j = 0; j < mesh->mFaces[i].mNumIndices; j++)
            indices.push_back(mesh->mFaces[i].mIndices[j]);

    return Mesh(vertices, indices);
}