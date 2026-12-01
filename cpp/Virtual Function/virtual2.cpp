#include <iostream>

class Base {
public:
    virtual ~Base() {
        std::cout << "Base Destructor" << '\n';
    }

    virtual void FuncA() {
        std::cout << "Base::FuncA" << '\n';
    }

    virtual void FuncB() {
        std::cout << "Base::FuncB"  << '\n';
    }
};

class Derived : public Base {
public:
    ~Derived() {
        std::cout << "Derived Destructor" << '\n';
    }
    void FuncA() override {
        std::cout << "Derived::FuncA" << '\n';
    }

    void FuncB() override
    {
        std::cout << "Derived::FuncB" << '\n';
    }
};

int main() {
    Derived derived;

    Base* ptr = &derived;

    //Derived* ptr = new Derived();

    ptr->FuncA();
    ptr->FuncB();

    delete ptr;
    return 0;
}