#include "GameObject.h"


GameObject::GameObject(Model model) : model(model) {
    transform = {
        glm::vec3(0.0),
        glm::vec3(0.0),
        glm::vec3(1.0)
    };
}

void GameObject::cleanUp() {

}

