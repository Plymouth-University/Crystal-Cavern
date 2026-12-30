// Mesh.h - Holds one set of vertices on the GPU (VAO/VBO/EBO) and draws it
#pragma once
#include <vector>
#include <GL/glew.h>
#include <glm/glm.hpp>

// One vertex: the layout matches shader attributes 0, 1 and 2
struct Vertex
{
    glm::vec3 position;     // Location in model space
    glm::vec3 normal;       // Surface direction 
    glm::vec2 texCoord;     // Texture coordinates (u, v)
};

class Mesh
{
public:
    // Uploads the vertices and indices to the GPU
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();    // Frees the GPU buffers

    // mesh owns GPU buffers, so it can be moved but not copied
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    // Draws the mesh
    void Draw() const;

private:
    GLuint vao = 0;         // Vertex layout
    GLuint vbo = 0;         // Vertex data
    GLuint ebo = 0;         // Index data
    GLsizei indexCount = 0; // How many indices to draw
};