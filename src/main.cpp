// Crystal Cavern.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
using namespace std;

int main()
{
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

    // Main loop: runs until the window is closed
    while (!glfwWindowShouldClose(window))
    {
        glClearColor(180, 0, 180, 255);
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

