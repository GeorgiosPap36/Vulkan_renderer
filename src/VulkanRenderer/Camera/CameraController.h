#ifndef CAMERA_CONTROLLER_H
#define CAMERA_CONTROLLER_H

#include <map>

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

class CameraController {

public:
    glm::vec3 cameraPos;

    CameraController(glm::vec3 camPos);
    virtual ~CameraController() = default;

    virtual void processInputs(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement) = 0;

private:
    virtual void processMouseMovement() = 0;
};


#endif