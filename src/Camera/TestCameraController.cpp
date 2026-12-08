#ifndef TEST_CAMERA_CONTROLLER_H
#define TEST_CAMERA_CONTROLLER_H

#include "VulkanRenderer/Camera/CameraController.h"

class TestCameraController : public CameraController {

public:
    TestCameraController(glm::vec3 camPos) : CameraController(camPos) {

    }

    void processInputs(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement) override {

        if (keyboard[GLFW_KEY_W]) {
            cameraPos += glm::vec3(0, 0, 1);
        }
        if (keyboard[GLFW_KEY_S]) {
            cameraPos -= glm::vec3(0, 0, 1);
        }
        if (keyboard[GLFW_KEY_A]) {
            cameraPos += glm::vec3(1, 0, 0);
        }
        if (keyboard[GLFW_KEY_D]) {
            cameraPos -= glm::vec3(1, 0, 0);
        }

        processMouseMovement();
    }

private:
    void processMouseMovement() override {

    }
};


#endif
