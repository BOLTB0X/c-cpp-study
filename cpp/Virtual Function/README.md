# Virtual

## 가상 함수(Virtual Function)와 다형성(Polymorphism)

> 먼저 [Abstract Class](https://github.com/BOLTB0X/c-cpp-study/tree/main/cpp/Classs03#abstract-class), [상속](https://github.com/BOLTB0X/c-cpp-study/blob/main/cpp/Classs03/README.md#inheritance) 을 알아야 함

### 상속과 함수 호출부터 이해하기

게임 엔진에서 모든 렌더링 패스가 공통적으로 `Render()`라는 함수를 가지고 있다고 가정

- **BaseRenderPass:** 부모 클래스
- **GeometryPass:** 지오메트리 렌더링
- **ShadowPass:** 그림자 렌더링

```cpp
#include <iostream>

class BaseRenderPass {
public:
    void Render() {
        std::cout << "Base Render" << '\n';
    }
};

class GeometryPass : public BaseRenderPass {
public:
    void Render() {
        std::cout << "Geometry Render" << '\n';
    }
};

class ShadowPass : public BaseRenderPass {
public:
    void Render() {
        std::cout << "Shadow Render" << '\n';
    }
};
```

중요한 점은 자식 클래스가 부모 클래스와 동일한 이름의 함수를 정의

이것을 함수 재정의와 관련된 개념으로 이해하면 됌

*아직* `virtual` *키워드를 사용하지 않음*

---

### 일반 함수의 호출: 정적 바인딩(Static Binding)

```cpp
int main() {
    GeometryPass geometry;

    geometry.Render();

    BaseRenderPass* pass = &geometry;

    pass->Render();

    return 0;
}
```

```text
// 실행결과
Geometry Render
Base Render
```

조금 이상한 포인트가 생김

- `pass`는 `GeometryPass` 객체의 주소를 가지고 있음

그런데 왜 `Geometry Render` 가 아니라 `Base Render`가 실행될까?

- 여기서 중요한 개념이 **정적 바인딩(Static Binding)**

- 정적 바인딩은 컴파일 시점에 호출할 함수가 결정되는 방식

```cpp
BaseRenderPass* pass;
```

따라서 컴파일러는 `pass->Render()`를 부모 클래스의 `Render()` 호출로 결정

- **포인터의 자료형:** `BaseRenderPass*`
- **실제 객체의 자료형:** `GeometryPass`
- **호출되는 함수:** `BaseRenderPass::Render()`

---

### 가상 함수(Virtual Function)

> 실제 객체의 자료형에 따라 함수를 호출하고 싶을 때, 사용하는 것이 `virtual` 키워드

```cpp
class BaseRenderPass {
public:
    virtual void Render() {
        std::cout << "Base Render" << '\n';
    }
};

// ...

int main() {
    GeometryPass geometry;

    geometry.Render();

    BaseRenderPass* pass = &geometry;

    pass->Render();

    return 0;
}
```

```
Geometry Render
Geometry Render
```

`BaseRenderPass*` 타입의 포인터로 호출했는데도 실제 객체인 `GeometryPass`의 함수가 실행

이것이 바로 **동적 바인딩(Dynamic Binding)**

동적 바인딩은 실행 시점에 실제 객체의 타입에 따라 호출할 함수를 결정하는 방식

| 구분 | 정적 바인딩 | 동적 바인딩 |
| :--- | :--- | :--- |
| **결정 시점** | 컴파일 시점 | 실행 시점 |
| **기준** | 표현식의 정적 타입 | 실제 객체의 동적 타입 |
| **대표적인 사용** | 일반 함수 | 가상 함수 |
| **virtual** | 불필요 | 필요 |

---

### 다형성(Polymorphism)

```cpp
class GeometryPass : public BaseRenderPass {
public:
    void Render() override {
        std::cout << "Geometry Render" << '\n';
    }
};

class ShadowPass : public BaseRenderPass {
public:
    void Render() override {
        std::cout << "Shadow Render" << '\n';
    }
};
```

부모 클래스인 `BaseRenderPass`의 `Render()`가`virtual`로 선언되어 있다고 가정

```cpp
int main() {
    GeometryPass geometry;
    ShadowPass shadow;

    BaseRenderPass* passes[] =
    {
        &geometry,
        &shadow
    };

    for (BaseRenderPass* pass : passes) {
        pass->Render();
    }

    return 0;
}
```

```
Geometry Render
Shadow Render
```

- 두 포인터 모두 `BaseRenderPass*` 타입
- 하지만 실제로 가리키는 객체는 서로 다름
- 같은 `Render()` 호출이 객체에 따라 다르게 동작

이처럼 하나의 인터페이스를 통해 서로 다른 객체가 각자의 방식으로 동작할 수 있는 특성을 **다형성(Polymorphism)이라고 함**

*cf.* `override` *는 부모 클래스의 가상 함수를 재정의한다는 것을 명시하는 키워드, 함수 시그니처가 잘못되면 컴파일 오류를 발생시켜 주기 때문에 사용하는 것이 좋음*

---

## vtable과 vptr

> 부모 클래스 포인터로 자식 객체를 가리키더라도, 가상 함수라면 실제 객체의 타입에 맞는 함수가 호출된다.

그렇다면 여기서 자연스럽게 의문이 생기는 데,

*컴파일러는 어떻게 실제 객체의 타입을 확인하고, 실행해야 할 함수를 찾아가는 걸까?*

이 동작을 이해하기 위한 대표적인 구현 방식이 바로 **vtable과 vptr**

---

## vtable이란?

**vtable(Virtual Function Table)은 이름 그대로 가상 함수 테이블**

간단히 말하면, 클래스의 가상 함수와 관련된 함수 주소 정보를 관리하는 테이블

```cpp
class Base {
public:
    virtual void FuncA() {
        std::cout << "Base::FuncA" << '\n';
    }

    virtual void FuncB() {
        std::cout << "Base::FuncB" << '\n';
    }
};

class Derived : public Base {
public:
    void FuncA() override {
        std::cout << "Derived::FuncA" << '\n';
    }

    void FuncB() override {
        std::cout << "Derived::FuncB" << '\n';
    }
};
```

```mermaid
flowchart TD
    subgraph DerivedSection["Derived 클래스의 가상 함수 테이블"]
        direction TB
        DerivedVT["DERIVED VTABLE"]
        DerivedVT --> DerivedFuncA["FuncA<br/>Derived::FuncA"]
        DerivedVT --> DerivedFuncB["FuncB<br/>Derived::FuncB"]
    end

    subgraph BaseSection["Base 클래스의 가상 함수 테이블"]
        direction TB
        BaseVT["BASE VTABLE"]
        BaseVT --> BaseFuncA["FuncA<br/>Base::FuncA"]
        BaseVT --> BaseFuncB["FuncB<br/>Base::FuncB"]
    end
```

- 부모 클래스의 가상 함수 테이블에는 부모 함수가 연결
- 자식 클래스가 가상 함수를 재정의하면 자식 클래스의 테이블에는 재정의된 함수가 연결
- 자식 클래스가 가상 함수를 재정의하지 않았다면 상속받은 구현이 사용

즉, **vtable은 가상 함수 호출 시 어떤 함수를 실행할지 찾는 데 사용되는 정보**

---

## vptr이란?

> *실제 객체는 자신이 어떤 vtable을 사용해야 하는지 어떻게 알 수 있을까?* -> 여기서 등장하는 것이 **vptr**

**vptr(Virtual Pointer)은 가상 함수 테이블을 가리키는 포인터**

가상 함수를 가진 객체에는 일반적으로 vptr이 포함되는 방식으로 구현

```cpp
int main() {
    Base base;
    Derived derived;

    return 0;
}
```

```mermaid
flowchart TD
    subgraph BaseObj["Base 객체"]
        direction TB
        B_Inst["base 객체<br/>Object"]
        B_Vptr["vptr"]
        B_Inst --> B_Vptr
        B_Vptr --> B_VT["Base VTable 참조"]
    end

    subgraph DerivedObj["Derived 객체"]
        direction TB
        D_Inst["derived 객체<br/>Object"]
        D_Vptr["vptr"]
        D_Inst --> D_Vptr
        D_Vptr --> D_VT["Derived VTable 참조"]
    end

    BaseObj --> DerivedObj
```

- **vtable:** 가상 함수 호출에 필요한 함수 정보 관리 *ex. 함수 목록이 적힌 전화번호부*
- **vptr:** 객체에서 해당 가상 함수 테이블을 찾아갈 수 있게 하는 포인터 *ex. 해당 전화번호부를 가리키는 주소*

---

### 가상 함수 호출 과정

```cpp
int main() {
    Derived derived;

    Base* ptr = &derived;

    ptr->FuncA();

    return 0;
}
```

실제 객체는 `Derived`인데 포인터의 자료형은 `Base*`

그런데 `Derived::FuncA()`가 실행

**vtable과 vptr을 이용하는 일반적인 구현에서는 다음과 같은 과정으로 동작(가상 함수 호출 흐름)**

```mermaid
flowchart TD
    Ptr["Base ptr*<br/>Derived 객체를 가리킴"] --> Vptr["Derived 객체의 vptr<br/>Derived VTable을 참조"]
    Vptr --> VTable["Derived VTable<br/>FuncA에 해당하는 함수 주소"]
    VTable --> Call["최종 호출<br/>Derived::FuncA()"]
```

---

## vtable과 vptr의 특징

| 항목 | 설명 |
| :--- | :--- |
| **vtable** | 클래스의 가상 함수 호출에 필요한 정보 |
| **vptr** | 객체에서 vtable을 참조하기 위한 포인터 |
| **생성** | 일반적인 구현에서 컴파일러가 관련 구조와 초기화 코드를 생성 |
| **사용** | 가상 함수 호출 시 올바른 함수 선택에 활용 |

1. **모든 클래스에 vptr이 존재하는 것은 아님**
    
    일반적으로 가상 함수가 없는 클래스에는 가상 함수 호출을 위한 vptr이 필요하지 않음

2. **모든 객체가 개별 vtable을 갖는 것은 아님**

    일반적인 구현에서는 같은 클래스의 객체들이 해당 클래스의 vtable을 공유, 각 객체에는 자신이 사용할 테이블을 참조하는 vptr이 존재하는 방식

3. **vtable과 vptr은 C++ 표준에서 강제하는 이름이나 구조가 아님**

    C++ 표준은 가상 함수의 동작을 규정하지만, 이를 반드시 vtable과 vptr로 구현하라고 요구하지는 않음

---

## Virtual Destructor(가상 소멸자)

> 소멸자는 객체의 수명이 끝날 때 호출되는 특별한 멤버 함수, 주로 객체가 사용하던 리소스를 정리하는 역할

```cpp
class Base {
public:
    ~Base() {
        std::cout << "Base Destructor" << '\n';
    }

    // ..
};

class Derived : public Base {
public:
    ~Derived() {
        std::cout << "Derived Destructor" << '\n';
    }

    // ..
};

int main()
{
    Derived* ptr = new Derived();
    // ...

    delete ptr;

    return 0;
}
```

```
Derived Destructor
Base Destructor
```

자식 객체가 소멸되고, 이어서 부모 객체 부분이 소멸되는 순서

---

### 1. 부모 클래스 포인터로 자식 객체 삭제하기

```cpp
int main() {
    Base* ptr = new Derived();
    // ...
    delete ptr;
    return 0;
}
```

- 실제 생성한 객체: `Derived`
- 포인터의 자료형: `Base*`

`Base`의 소멸자는 `virtual`로 선언되어 있지 않음

이 상태에서 기반 클래스 포인터를 통해 파생 클래스 객체를 `delete`하면 C++에서는 **정의되지 않은 동작(Undefined Behavior)**이 발생

흔히 파생 클래스의 소멸자가 호출되지 않는 문제로 설명하지만, 정확히는 호출 여부를 보장할 수 없는 잘못된 것

이 문제를 해결하려면 어떻게 해야 할까?

---

### virtual 소멸자 적용

```cpp
class Base {
public:
    virtual ~Base() {
        std::cout << "Base Destructor" << '\n';
    }
    
    // ...
};
```

```
Derived Destructor
Base Destructor
```

<p align="center">
  <img width="500" height="400" alt="" src="Virtual Destructor_Flow.png" />
  <br/> 내용을 바탕으로 AI 생성 이미지
</p>

---

### 3. 언제 가상 소멸자를 사용해야 할까?

기본 원칙은 다음과 같음

부모 클래스 포인터를 통해 자식 객체를 삭제할 가능성이 있다면 부모 클래스의 소멸자는 `virtual`로 선언해야 함

```cpp
class RenderPass {
public:
    virtual ~RenderPass() = default;

    virtual void Execute() = 0;
};

class GeometryPass : public RenderPass {
public:
    void Execute() override
    {
        std::cout << "Geometry Pass\n";
    }
};
```

```cpp
// 다음과 같이 관리 가능
#include <memory>

int main()
{
    std::unique_ptr<RenderPass> pass = std::make_unique<GeometryPass>();

    pass->Execute();

    return 0;
}
```

`unique_ptr`이 소멸하면서 `GeometryPass` 객체를 삭제하게 됌

부모 클래스인 `RenderPass`의 소멸자가 가상이기 때문에 올바른 소멸 과정이 보장

**기억할 규칙**

- 다형적으로 사용하는 부모 클래스: 일반적으로 가상 소멸자 사용
- 부모 포인터로 자식 객체를 삭제할 필요가 없는 클래스: 반드시 가상 소멸자를 사용할 필요는 없음
- 소멸자는 생성자와 달리 `virtual`로 선언 가능

---

## 다중 상속(Multiple Inheritance)과 vtable

> 다중 상속은 하나의 클래스가 두 개 이상의 부모 클래스를 상속받는 것을 의미

```cpp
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
```

`GameObject`는 다음 두 클래스를 동시에 상속받음
- `Camera`
- `Renderabl`

하나의 객체가 두 부모 클래스의 기능을 모두 가지는 구조

---

### 다중 상속에서 vtable은 어떻게 동작할까?

다중 상속에서는 부모 클래스가 두 개 이상이기 때문에 조금 복잡해짐

- 다중 상속에서는 하나의 객체가 여러 부모 클래스의 기반 클래스 부분을 포함

- 일반적인 구현에서는 부모 클래스 부분마다 별도의 `vptr`이 필요할 수 있음

- 가상 함수 호출은 어떤 부모 클래스 포인터로 접근하느냐에 따라 적절한 구현을 찾아가게 됌

```cpp
int main() {
    GameObject object;

    Camera* camera = &object;
    Renderable* renderable = &object;

    camera->Update();
    renderable->Render();

    return 0;
}
```

```
GameObject Update
GameObject Render
```

부모 클래스 포인터가 서로 달라도 실제 객체는 동일한 `GameObject`이므로 재정의된 함수가 실행

- 다중 상속에서 중요한 또 하나의 특징은 기반 클래스 포인터로 변환할 때 객체 내부의 주소가 조정될 수 있다는 것

 - ex. `Renderable*` 이 `GameObject*` 와 숫자상 동일한 주소를 갖는다고 보장할 수는 없음

컴파일러가 `Renderable` 기반 부분을 가리키도록 포인터를 조정할 수 있기 때문

다중 상속에서는 객체의 여러 기반 클래스 부분과 가상 함수 테이블 연결이 존재할 수 있음

그렇다고 모든 다중 상속 클래스에 `vptr`이 반드시 두 개 생기는 것은 아님

---

## 가상 함수 사용에 따른 메모리 및 성능 비용

> 가상 함수는 다형성을 제공하지만 비용이 전혀 없는 기능은 아님

### 1. 메모리 비용

일반적인 vtable 구현에서는 가상 함수를 가진 객체에 `vptr`이 추가

```cpp
class Normal {
public:
    int value;
};

class Virtual {
public:
    virtual void Execute() {}

    int value;
};
```

```
Normal 객체
value
4 bytes

Virtual 객체
vptr
포인터 크기

value
4 bytes
```

단순한 개념도야. 실제 `sizeof` 결과는 플랫폼, 컴파일러, 정렬 및 패딩에 따라 달라지는데, 일반적으로 64비트 환경에서 포인터 크기는 8바이트

| 클래스 | 예상 크기 |
| :--- | :--- |
| **Normal** | 4 bytes |
| **Virtual** | 16 bytes

*왜 16바이트일까?*
- vptr: 8 bytes
- int: 4 bytes
- 정렬을 위한 padding: 4 bytes

물론 이 값은 대표적인 64비트 구현을 가정한 예시야. C++ 표준이 객체 크기를 보장하는 것은 아님

또한 vtable 자체는 객체마다 복사되는 것이 아니라 일반적으로 클래스별로 공유되기 때문에,

객체 수가 많아질수록 중요한 것은 각 객체에 추가되는 vptr 공간

### 2. 성능 비용

가상 함수는 일반 함수와 호출 방식이 다를 수가 있음

일반 함수는 호출할 함수가 컴파일 시점에 결정되는 경우가 많으므로 반면 가상 함수는 일반적인 구현에서 다음 과정을 거침

```
객체
  ↓
vptr 접근
  ↓
vtable 접근
  ↓
함수 주소 확인
  ↓
함수 호출
```

따라서 **가상 함수는 간접 호출(Indirect Function Call)에 따른 비용이 발생할 수 있음**

또한 컴파일러가 호출 대상을 확실하게 알기 어려운 상황에서는 인라이닝(Inline Expansion)이 제한될 수도 있음

*cf. 가상 함수가 항상 느린 것은 아님*

    - *컴파일러가 실제 호출 대상을 알아내면 가상 호출을 최적화할 수도 있음*

    - *대부분의 프로그램에서 가상 함수 호출 자체보다 함수 내부에서 수행하는 작업이 훨씬 많은 비용을 차지할 수 있음*

---

### 3. EX)

```cpp
class RenderPass {
public:
    virtual ~RenderPass() = default;

    virtual void Execute() = 0;
};

class GeometryPass : public RenderPass {
public:
    void Execute() override {
        // Geometry Rendering
    }
};

class ShadowPass : public RenderPass {
public:
    void Execute() override {
        // Shadow Rendering
    }
};
```

```cpp
std::vector<std::unique_ptr<RenderPass>> passes;

passes.push_back(std::make_unique<GeometryPass>());
passes.push_back(std::make_unique<ShadowPass>());

for (auto& pass : passes) {
    pass->Execute();
}
```

**가상 함수가 제공하는 장점**

- 렌더링 패스마다 실행 코드를 분리 가능
- 공통 인터페이스로 관리 가능
- 새로운 렌더링 패스를 추가하기 용이