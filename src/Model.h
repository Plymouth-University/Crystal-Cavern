// Model.h - Loads 3D file with Assimp into Meshes.
#pragma once
#include <string>
#include <vector>
#include "Mesh.h"

struct aiNode;
struct aiMesh;
struct aiScene;

class Model
{
public:
    Model(const std::string& path);

    // Draws every mesh in the model
    void Draw() const;

private:
    void LoadModel(const std::string& path);
    void ProcessNode(aiNode* node, const aiScene* scene);   // Walks the scene tree
    Mesh ProcessMesh(aiMesh* mesh);                         // Converts one Assimp mesh

    std::vector<Mesh> meshes;   // All meshes that make up this model
};