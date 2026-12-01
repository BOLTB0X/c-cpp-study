#include <iostream>

class BaseRenderPass {
public:
    virtual void Render() {
        std::cout << "Base Render" << '\n';
    }
};

class GeometryPass : public BaseRenderPass {
public:
    void Render() override {
        std::cout << "Geometry Render\n";
    }
};

class ShadowPass : public BaseRenderPass {
public:
    void Render() override {
        std::cout << "Shadow Render\n";
    }
};

int main()
{
    GeometryPass geometry;
    ShadowPass shadow;

    BaseRenderPass* passes[] =
    {
        &geometry,
        &shadow
    };

    for (BaseRenderPass* pass : passes)
    {
        pass->Render();
    }

    return 0;
}