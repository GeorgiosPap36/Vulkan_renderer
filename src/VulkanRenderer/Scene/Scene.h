#ifndef SCENE_H
#define SCENE_H

#include <map>

#include "../Camera/CameraController.h"

class Scene {

public:
    CameraController& camera;

    Scene(CameraController& camera);

    void start();

    void render(double &interpolation);

    void update(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement);
};


#endif