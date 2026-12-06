#ifndef TEST_SCENE_H
#define TEST_SCENE_H

#include "VulkanRenderer/Scene/Scene.h"

class TestScene : public Scene {

public:
    TestScene(CameraController &camera) : Scene(camera) {

    }

};

#endif
