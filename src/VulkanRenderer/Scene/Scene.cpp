#include "Scene.h"

Scene::Scene(CameraController &camera) : camera(camera) {

}

void Scene::start() {
}

void Scene::render(double &interpolation) {
}

void Scene::update(double dt, std::map<int, bool> &keyboard, glm::vec2 mouseMovement) {
    camera.processInputs(dt, keyboard, mouseMovement);
}


