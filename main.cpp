#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <bits/stdc++.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "MSim/Shader.h"
#include "MSim/Camera.h"

using namespace std;

void error_callback_glfw(int error, const char* description);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);

float calcAttraction(float dist, float c1, float c2);
void calcVelocities();

Camera camera(glm::vec3(0.0f, 0.0f, 5.0f));

float deltaTime = 0.0f;	// Time between current frame and last frame
float lastFrame = 0.0f; // Time of last frame

float lastX = 400, lastY = 300;

bool firstMouse = true;

const int CircleVerticesAmount = 64;
const int instanceCount = 100;


float charges[instanceCount];
glm::vec3 velocities[instanceCount];
glm::vec3 positions[instanceCount];

glm::vec3 instanced[instanceCount*2];



int main( void ) {
    // Register the error callback function that we wrote earlier.


    glfwSetErrorCallback( error_callback_glfw );
    // Start OpenGL context and OS window using the GLFW helper library.
    if ( !glfwInit() ) {
        cout << "ERROR: could not start GLFW3.\n";
        return 1;
    }
    
    // Request an OpenGL 4.1, core, context from GLFW.
    glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 4 );
    glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 1 );
    glfwWindowHint( GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE );
    glfwWindowHint( GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE );


    int win_w = 800, win_h = 600; // Our window dimensions, in pixels.

    GLFWwindow *window = glfwCreateWindow(win_w, win_h, "OpenGL", NULL, NULL);
    
    if ( !window ) {
        cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent( window );
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSwapInterval(1);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED); 
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
                                    
    // Start Glad, so we can call OpenGL functions.
    int version_glad = gladLoadGL( glfwGetProcAddress );
    if ( version_glad == 0 ) {
        std::cout << "Failed to initialize GLAD\n";
        return 1;
    }


    Shader shader("vert.glsl","frag.glsl");

    // Define Vertex Attriutes format
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    
    /* float vertices[] = {
        -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,

        -0.5f, -0.5f,  0.5f,  1.0f, 0.5f, 0.5f,
        0.5f, -0.5f,  0.5f,  1.0f, 0.5f, 0.5f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.5f, 0.5f,
        0.5f,  0.5f,  0.5f,  1.0f, 0.5f, 0.5f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.5f, 0.5f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.5f, 0.5f,

        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,

        0.5f,  0.5f,  0.5f,  0.5f, 0.5f, 1.0f,
        0.5f,  0.5f, -0.5f,  0.5f, 0.5f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.5f, 0.5f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.5f, 0.5f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.5f, 0.5f, 1.0f,
        0.5f,  0.5f,  0.5f,  0.5f, 0.5f, 1.0f,

        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
        0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,

        -0.5f,  0.5f, -0.5f,  0.5f, 1.0f, 0.5f,
        0.5f,  0.5f, -0.5f,  0.5f, 1.0f, 0.5f,
        0.5f,  0.5f,  0.5f,  0.5f, 1.0f, 0.5f,
        0.5f,  0.5f,  0.5f,  0.5f, 1.0f, 0.5f,
        -0.5f,  0.5f,  0.5f,  0.5f, 1.0f, 0.5f,
        -0.5f,  0.5f, -0.5f,  0.5f, 1.0f, 0.5f,
    };
    */
    glm::vec3 cubePositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f), 
        glm::vec3( 2.0f,  5.0f, -15.0f), 
        glm::vec3(-1.5f, -2.2f, -2.5f),  
        glm::vec3(-3.8f, -2.0f, -12.3f),  
        glm::vec3( 2.4f, -0.4f, -3.5f),  
        glm::vec3(-1.7f,  3.0f, -7.5f),  
        glm::vec3( 1.3f, -2.0f, -2.5f),  
        glm::vec3( 1.5f,  2.0f, -2.5f), 
        glm::vec3( 1.5f,  0.2f, -1.5f), 
        glm::vec3(-1.3f,  1.0f, -1.5f)  
    };

    float vertices[(CircleVerticesAmount+1)*3];
    vertices[0] = 0.0f;
    vertices[1] = 0.0f;
    vertices[2] = 0.0f;

    for(int i=1; i<CircleVerticesAmount+1; i++){
        vertices[i*3+0] = sin(glm::radians((float)360/CircleVerticesAmount*(i-1)));
        vertices[i*3+1] = cos(glm::radians((float)360/CircleVerticesAmount*(i-1)));
        vertices[i*3+2] = 0.0f;
    }


    int index = 0;
    float offset = 0.1f;
    for(int y = -10; y < 10; y += 2)
    {
        for(int x = -10; x < 10; x += 2)
        {
            glm::vec3 translation;
            translation.x = (float)x / 1.0f + offset;
            translation.y = (float)y / 1.0f + offset;
            translation.z = 0.0f;
            positions[index] = translation; //glm::vec3(0.0f,0.0f,0.0f);//
            
            index++;
        }
    }  
    for(int i=0; i<instanceCount; i++){
        instanced[i*2+0] = (i%3==0) ? glm::vec3(1.0f, 0.0f, 0.0f):glm::vec3(1.0f, 1.0f, 1.0f);
        instanced[i*2+1] = (i%3==0) ? glm::vec3(1.0f, 1.0f, 1.0f):glm::vec3(0.5f, 0.5f, 0.5f);
    }
    
    GLuint indices[CircleVerticesAmount*3];
    indices[0] = 0;
    indices[1] = CircleVerticesAmount;
    indices[2] = 1;
    for(int i=1; i<CircleVerticesAmount; i++){
        indices[i*3+0] = 0;
        indices[i*3+1] = i;
        indices[i*3+2] = i+1;
    }

    
    // Create Vertex Buffer Object
    GLuint VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Instanced Positions Buffer
    GLuint InstancedPositionsBuffer;
    glGenBuffers(1, &InstancedPositionsBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, InstancedPositionsBuffer);  
    glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_DYNAMIC_DRAW);
    
    // Instanced Buffer
    GLuint InstancedBuffer;
    glGenBuffers(1, &InstancedBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, InstancedBuffer);  
    glBufferData(GL_ARRAY_BUFFER, sizeof(instanced), instanced, GL_STATIC_DRAW);

    // Create Vertex Attribute Object
    GLuint VAO;
    glGenVertexArrays(1, &VAO); 
    glBindVertexArray(VAO);


    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0); 

    // offset attribute (instanced)
    glBindBuffer(GL_ARRAY_BUFFER, InstancedPositionsBuffer);  
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 1 * sizeof(glm::vec3), (void*)(0* sizeof(glm::vec3)));
    glVertexAttribDivisor(1, 1); 
    glEnableVertexAttribArray(1);
    // color attribute (instanced)
    glBindBuffer(GL_ARRAY_BUFFER, InstancedBuffer);  
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 2 * sizeof(glm::vec3), (void*)(0* sizeof(glm::vec3)));
    glVertexAttribDivisor(2, 1); 
    glEnableVertexAttribArray(2);
    // scale attribute (instanced)
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 2 * sizeof(glm::vec3), (void*)(1* sizeof(glm::vec3)));
    glVertexAttribDivisor(3, 1); 
    glEnableVertexAttribArray(3);
    
    // Create Object Buffer
    GLuint EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);


    glEnable(GL_DEPTH_TEST);  

    shader.use();

    glm::mat4 view;


    for(int i=0; i<instanceCount; i++){
        charges[i] = (i%3==0) ? 1.0f:-0.5f;
        velocities[i] = glm::vec3(0.0f, 0.0f, 0.0f);
    }

    

    while(!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        // Input
        processInput(window);

        // Rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        
        view = camera.GetViewMatrix();
        
        glm::mat4 projection;
        projection = glm::perspective(glm::radians(camera.Zoom), 800.0f / 600.0f, 0.1f, 100.0f);

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::scale(model,glm::vec3(0.1f, 0.1f, 0.1f));
        shader.setMat4("model", model);
        shader.setMat4("view", view);
        shader.setMat4("projection", projection);
        /* for(unsigned int i = 0; i < 10; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            model = glm::translate(model, glm::vec3(sin((float)glfwGetTime()),0.0f,0.0f));
            float angle = 20.0f * i; 
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
            model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
            model = glm::scale(model, glm::vec3(sin((float)glfwGetTime()), sin((float)glfwGetTime()), sin((float)glfwGetTime())));
            
            shader.setMat4("model", model);
            //glDrawArrays(GL_TRIANGLES, 0, 36);
            glDrawElements(GL_TRIANGLES,CircleVerticesAmount*3,GL_UNSIGNED_INT,0);
        } */

        /* glm::mat4 trans = glm::mat4(1.0f);
        trans = glm::translate(trans, glm::vec3(0.5f, -0.5f, 0.0f));
        trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f)); */
        //trans = glm::scale(trans, glm::vec3(sin((float)glfwGetTime()), 1.0, 1.0));

        calcVelocities();
        glBindBuffer(GL_ARRAY_BUFFER, InstancedPositionsBuffer);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(positions), positions);

        glBindVertexArray(VAO);
        //glDrawArrays(GL_TRIANGLES, 0, N*3*6);
        //glDrawElements(GL_TRIANGLES,N*3,GL_UNSIGNED_INT,0);
        glDrawElementsInstanced(GL_TRIANGLES,CircleVerticesAmount*3,GL_UNSIGNED_INT,0,instanceCount);

        // check and call events and swap the buffers
        glfwSwapBuffers(window);
        glfwPollEvents();    
    }

    glfwTerminate();
    return 0;
}


void error_callback_glfw(int error, const char* description) {
    fprintf( stderr, "GLFW ERROR: code %i msg: %s.\n", error, description );
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
void mouse_callback(GLFWwindow* window, double xpos, double ypos){
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates range from bottom to top
    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset,yoffset);
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(yoffset);
    /* fov -= (float)yoffset;
    if (fov < 1.0f)
        fov = 1.0f;
    if (fov > 45.0f)
        fov = 45.0f;  */
}
void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
    //const float cameraSpeed = 2.5f * deltaTime; // adjust accordingly
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(0, deltaTime);
        //cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(1, deltaTime);
        //cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(2, deltaTime);
        //cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(3, deltaTime);
        //cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
}
float calcAttraction(float dist, float c1, float c2){
    return (c1 * c2)/(dist*dist);
}
void calcVelocities(){
    for(int i=0; i<instanceCount; i++){

        for(int j=0; j<instanceCount; j++){
            if(i==j) continue;

            glm::vec3 direction = glm::normalize(positions[i] - positions[j]);
            float distance = glm::distance(positions[i],positions[j]);

            if(distance < instanced[i*2+1].x+instanced[j*2+1].x) continue;
            velocities[i] += direction * calcAttraction(distance,charges[i],charges[j]);

        }
    }
    for(int i=0; i<instanceCount; i++){
        positions[i] += velocities[i] * deltaTime;
    }
}