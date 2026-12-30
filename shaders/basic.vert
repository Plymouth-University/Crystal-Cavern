// Vertex shader: transforms each vertex by the combined MVP matrix
#version 430 core

// Vertex position from the VAO
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

// Model view projection matrix sent from C++
uniform mat4 mvpIn;

out vec3 normalOut;

void main()
{
    gl_Position = mvpIn * vec4(position, 1.0);
    normalOut = normal;
}