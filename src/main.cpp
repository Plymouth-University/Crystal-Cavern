// Crystal Cavern - main.cpp
// Draws a triangle with a first-person camera (WASD + mouse look).

#include <iostream>
#include <GL/glew.h>                    // Loads modern OpenGL functions 
#include <GLFW/glfw3.h>                 // Window, context and input
#include <glm/glm.hpp>                  // GLM vectors and matrices
#include <glm/gtc/matrix_transform.hpp> // translate, perspective, lookAt
#include <glm/gtc/type_ptr.hpp>         // value_ptr, to send matrices to shaders
#include "LoadShaders.h"                // Lab helper that compiles and links shaders
using namespace std;
using namespace glm;

// Camera state 
vec3 cameraPosition = vec3(0.0f, 0.0f, 3.0f);  // Where the camera is
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f); // Direction the camera faces
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);  // World up direction

float cameraYaw = -90.0f;       // Left/right rotation in degrees
float cameraPitch = 0.0f;       // Up/down rotation in degrees
bool mouseFirstEntry = true;    // True until the first mouse movement is seen
float lastX = 640.0f;           // Previous mouse x position
float lastY = 360.0f;           // Previous mouse y position

float deltaTime = 0.0f;         // Seconds taken by the last frame
float lastFrame = 0.0f;         // Time of the previous frame

// Keeps the viewport matching the window size when it is resized
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

// Turns mouse movement into camera rotation
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    // Avoid a big jump on the first mouse event
    if (mouseFirstEntry)
    {
        lastX = (float)xpos;
        lastY = (float)ypos;
        mouseFirstEntry = false;
    }

    // How far the mouse moved since the last event (y is flipped)
    float xOffset = (float)xpos - lastX;
    float yOffset = lastY - (float)ypos;
    lastX = (float)xpos;
    lastY = (float)ypos;

    // Scale the movement by the sensitivity
    const float sensitivity = 0.1f;
    cameraYaw += xOffset * sensitivity;
    cameraPitch += yOffset * sensitivity;

    // Stop the camera flipping over when looking straight up or down
    if (cameraPitch > 89.0f)  cameraPitch = 89.0f;
    if (cameraPitch < -89.0f) cameraPitch = -89.0f;

    // Convert yaw and pitch angles into a direction vector
    vec3 direction;
    direction.x = cos(radians(cameraYaw)) * cos(radians(cameraPitch));
    direction.y = sin(radians(cameraPitch));
    direction.z = sin(radians(cameraYaw)) * cos(radians(cameraPitch));
    cameraFront = normalize(direction);
}

// Handles keyboard input every frame
void ProcessUserInput(GLFWwindow* window)
{
    // Escape closes the game
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Move speed is scaled by deltaTime so it is the same on any frame rate
    const float speed = 2.0f * deltaTime;
    vec3 right = normalize(cross(cameraFront, cameraUp)); // Sideways direction

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPosition += speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPosition -= speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPosition -= right * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPosition += right * speed;
}

int main()
{
    // Start GLFW
    if (!glfwInit())
    {
        cout << "GLFW failed to initialise\n";
        return -1;
    }

    // Ask for an OpenGL 4.3 core profile 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create a 1280x720 window
    const int windowWidth = 1280;
    const int windowHeight = 720;
    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Crystal Cavern", NULL, NULL);
    if (window == NULL)
    {
        cout << "GLFW Window did not instantiate\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Hide the cursor and lock it to the window for mouse look
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Register the callbacks for resizing and mouse movement
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);

    // Load OpenGL function pointers; must happen after the context is current
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        cout << "GLEW failed to initialise\n";
        glfwTerminate();
        return -1;
    }

    cout << "OpenGL version: " << glGetString(GL_VERSION) << endl;

    // Make nearer objects hide farther ones
    glEnable(GL_DEPTH_TEST);

    // Load and link the shaders (GL_NONE ends the list)
    ShaderInfo shaders[] = {
        { GL_VERTEX_SHADER,   "shaders/basic.vert", 0 },
        { GL_FRAGMENT_SHADER, "shaders/basic.frag", 0 },
        { GL_NONE, NULL, 0 }
    };
    GLuint program = LoadShaders(shaders);
    if (program == 0)
    {
        cout << "Shader program failed to load\n";
        glfwTerminate();
        return -1;
    }

    // Find where the shader's mvpIn uniform lives
    GLint mvpLocation = glGetUniformLocation(program, "mvpIn");

    // Triangle corners (x, y, z)
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    // VAO stores the vertex layout; VBO stores the data on the GPU
    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Model matrix so the triangle stays at the origin
    mat4 model = mat4(1.0f);

    // Projection matrix: 45 degree field of view with perspective
    mat4 projection = perspective(radians(45.0f), (float)windowWidth / (float)windowHeight, 0.1f, 100.0f);

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        // Work out how long the last frame took
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        ProcessUserInput(window);

        // Clear the colour and depth buffers
        glClearColor(0.05f, 0.02f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // View matrix: camera position and the point it looks at
        mat4 view = lookAt(cameraPosition, cameraPosition + cameraFront, cameraUp);

        // Combine everything and send it to the shader
        mat4 mvp = projection * view * model;
        glUseProgram(program);
        glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, value_ptr(mvp));

        // Draw the triangle
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);    // Show the frame
        glfwPollEvents();           // Process input and window events
    }

    // Free GPU resources before exiting
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(program);

    glfwTerminate();
    return 0;
}