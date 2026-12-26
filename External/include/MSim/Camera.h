#ifndef CAMERA_H
#define CAMERA_H

#include <glad/gl.h> // include glad to get all the required OpenGL headers
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <bits/stdc++.h>

// Default camera values
const float YAW         = -90.0f;
const float PITCH       =  0.0f;
const float SPEED       =  2.5f;
const float SENSITIVITY =  0.1f;
const float ZOOM        =  45.0f;


class Camera{
    public:
    // camera Attributes
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;
    // euler Angles
    float Yaw;
    float Pitch;
    // camera options
    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;

    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM) {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    };
    glm::mat4 GetViewMatrix(){
        return glm::lookAt(Position, Position + Front, Up);
    };

    void ProcessKeyboard(int direction, float deltaTime){
        const float cameraSpeed = MovementSpeed * deltaTime;
        if (direction == 0)
            Position += cameraSpeed * Front;
        if (direction == 1)
            Position -= cameraSpeed * Front;
        if (direction == 2)
            Position -= cameraSpeed * Right;
        if (direction == 3)
            Position += cameraSpeed * Right;
    };
    void ProcessMouseMovement(float xoffset, float yoffset){
        xoffset *= SENSITIVITY;
        yoffset *= SENSITIVITY;

        Yaw   += xoffset;
        Pitch += yoffset;
        if(Pitch > 89.0f)
            Pitch =  89.0f;
        if(Pitch < -89.0f)
            Pitch = -89.0f;
        
        updateCameraVectors();
    };
    void ProcessMouseScroll(float yoffset){
        Zoom -= yoffset;
        if (Zoom < 1.0f)
            Zoom = 1.0f;
        if (Zoom > 45.0f)
            Zoom = 45.0f;
    };
    void updateCameraVectors(){
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);

        Right = glm::normalize(glm::cross(Front, WorldUp));
        Up    = glm::normalize(glm::cross(Right, Front));
    };



};





#endif
