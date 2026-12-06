#include "CameraController.h"

CameraController::CameraController(glm::vec3 camPos) : cameraPos(camPos) {
}

void CameraController::processInputs(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement) {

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

void CameraController::processMouseMovement() {
}
