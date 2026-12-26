#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <bits/stdc++.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

void error_callback_glfw(int error, const char* description) {
    fprintf( stderr, "GLFW ERROR: code %i msg: %s.\n", error, description );
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}  
void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
        glfwSetWindowShouldClose(window, true);
    }
}

string getFileContent(string fileName){
    ifstream file(fileName);
    if (!file.is_open()) {
        cerr << "Error opening file!" << std::endl;
        return "";
    }

    stringstream buffer;
    buffer << file.rdbuf(); // Read entire file into buffer
    //cout << buffer.str(); // Print the content

    file.close();
    return buffer.str();
}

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
    glfwSwapInterval(2);
                                    
    // Start Glad, so we can call OpenGL functions.
    int version_glad = gladLoadGL( glfwGetProcAddress );
    if ( version_glad == 0 ) {
        std::cout << "Failed to initialize GLAD\n";
        return 1;
    }


    // Vertex Shader
    string vertexShaderSourceString = getFileContent("vert.glsl");
    const char* vertexShaderSource = vertexShaderSourceString.c_str();

    GLuint vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);


    // Fragment Shader
    string fragmentShaderSourceString = getFileContent("frag.glsl");
    const char* fragmentShaderSource = fragmentShaderSourceString.c_str();

    GLuint fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);


    // Check Compilation Success
    int success;
    char infoLog[512];
    // Vertex Shader
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << endl;
    }
    // Fragment Shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << endl;
    }

    // Shader Program
    GLuint shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // Check linking Success
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        cout << "ERROR::SHADER::PROGRAMM::LINKING_FAILED\n" << infoLog << endl;
    }
    glUseProgram(shaderProgram);

    // Delete no longer needed Shaders
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);  

    // Define Vertex Attriutes format
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    /* float vertices[] = {
        // positions         // colors
        0.5f, 0.5f, 0.0f,  1.0f, 0.0f, 0.0f,   // bottom right
        0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   // bottom left
        -0.5f,  -0.5f, 0.0f,  0.0f, 0.0f, 1.0f,    // top 
        -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,    // top 
    }; */
    float vertices[] = {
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

    GLuint indices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    }; 


    
    // Create Vertex Buffer Object
    GLuint VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    // Create Vertex Attribute Object
    GLuint VAO;
    glGenVertexArrays(1, &VAO); 
    glBindVertexArray(VAO);
    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);  
    // color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3* sizeof(float)));
    glEnableVertexAttribArray(1);
    
    // Create Object Buffer
    /* GLuint EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW); */

    /* glm::mat4 trans = glm::mat4(1.0f);
    trans = glm::translate(trans, glm::vec3(0.5,0.0,0.0));
    trans = glm::rotate(trans, glm::radians(90.0f), glm::vec3(0.0, 0.0, 1.0));
    trans = glm::scale(trans, glm::vec3(1.0, 1.0, 1.0)); */

    int modelLoc = glGetUniformLocation(shaderProgram, "model");
    int viewLoc = glGetUniformLocation(shaderProgram, "view");
    int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
    //glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));

    glEnable(GL_DEPTH_TEST);  


    while(!glfwWindowShouldClose(window))
    {
        // Input
        processInput(window);

        // Rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        /* glm::mat4 model = glm::mat4(1.0f);
        //model = glm::rotate(model, glm::radians(-55.0f), glm::vec3(1.0f, 0.0f, 0.0f)); 
        model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(sin((float)glfwGetTime()), sin((float)glfwGetTime()), sin((float)glfwGetTime()))); */
        glm::mat4 view = glm::mat4(1.0f);
        // note that we're translating the scene in the reverse direction of where we want to move
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f)); 
        glm::mat4 projection;
        projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        for(unsigned int i = 0; i < 10; i++)
            {
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, cubePositions[i]);
                model = glm::translate(model, glm::vec3(sin((float)glfwGetTime()),0.0f,0.0f));
                float angle = 20.0f * i; 
                model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));
                model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
                model = glm::scale(model, glm::vec3(sin((float)glfwGetTime()), sin((float)glfwGetTime()), sin((float)glfwGetTime())));

                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }

        /* glm::mat4 trans = glm::mat4(1.0f);
        trans = glm::translate(trans, glm::vec3(0.5f, -0.5f, 0.0f));
        trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f)); */
        //trans = glm::scale(trans, glm::vec3(sin((float)glfwGetTime()), 1.0, 1.0));



        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        //glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);

        // check and call events and swap the buffers
        glfwSwapBuffers(window);
        glfwPollEvents();    
    }

    glfwTerminate();
    return 0;
}