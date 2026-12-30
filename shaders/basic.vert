// Vertex shader: transforms each vertex by the combined MVP matrix
#version 430 core

// Vertex position from the VAO
layout(location = 0) in vec3 aPos;

// Model view projection matrix sent from C++
uniform mat4 mvpIn;

void main()
{
    gl_Position = mvpIn * vec4(aPos, 1.0);
}