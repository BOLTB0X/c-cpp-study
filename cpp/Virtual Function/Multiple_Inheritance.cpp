#include <iostream>

class Camera {
public:
    virtual void Update() {
        std::cout << "Camera Update" << '\n';
    }
};

class Renderable {
public:
    virtual void Render() {
        std::cout << "Renderable Render" << '\n';
    }
};

class GameObject : public Camera, public Renderable {
public:
    void Update() override {
        std::cout << "GameObject Update" << '\n';
    }

    void Render() override
    {
        std::cout << "GameObject Render" << '\n';
    }
};

int main() {
    GameObject object;

    Camera* camera = &object;
    Renderable* renderable = &object;

    camera->Update();
    renderable->Render();

    return 0;
}