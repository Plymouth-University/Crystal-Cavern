// Entry point: creates the window, loads shaders, and runs the render loop.

#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "LoadShaders.h"
using namespace std;

int main()
{
    // start GLFW
    if (!glfwInit())
    {
        cout << "GLFW failed to initialise\n";
        return -1;
    }

    // Request an OpenGL 4.3 core profile context
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Crystal Cavern", NULL, NULL);
    if (window == NULL)
    {
        cout << "GLFW Window did not instantiate\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Load OpenGL functions
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        cout << "GLEW failed to initialise\n";
        glfwTerminate();
        return -1;
    }

    cout << "OpenGL version: " << glGetString(GL_VERSION) << endl;

    // Shader files to load
    ShaderInfo shaders[] = {
    { GL_VERTEX_SHADER,   "shaders/basic.vert", 0 },
    { GL_FRAGMENT_SHADER, "shaders/basic.frag", 0 },
    { GL_NONE, NULL, 0 }
    };
    //Compile and load shaders
    GLuint program = LoadShaders(shaders);
    if (program == 0)
    {
        cout << "Shader program failed to load\n";
        glfwTerminate();
        return -1;
    }

    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };
    // VAO stores how vertex data is laid out
    // VBO stores the data on the gpu
    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao); // Start recording vertex setup
    glBindBuffer(GL_ARRAY_BUFFER, vbo); // Select the buffer to fill
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.05f, 0.02f, 0.1f, 1.0f); //glClearColour takes floats
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(program);

    glfwTerminate();
    return 0;
}

