# Process & Thread

> `std::thread` 클래스를 사용하여 다룰 수 있으며, 이는 C++11부터 표준으로 도입

선수 README [Memory](https://github.com/BOLTB0X/c-cpp-study/tree/main/cpp/Memory), [OS](https://github.com/BOLTB0X/Swift_Study/tree/main/study/OS#readme) README

## Process(프로세스)란?

프로세스는 실행 중인 프로그램을 의미

*예를 들어 게임을 실행하면 운영체제는 해당 게임을 실행하기 위한 프로세스를 생성해.*

프로세스는 독립적인 실행 단위이며, 일반적으로 다음과 같은 자원을 관리
- 코드(Code)
- 데이터(Data)
- 힙(Heap)
- 스택(Stack)
- 운영체제가 관리하는 각종 자원

**중요한 점은 각각의 프로세스가 독립적인 가상 메모리 공간을 가진다는 것**

---

## Thread(스레드)란?

**프로세스 내부에서 실제 명령을 실행하는 작업 흐름**

- 하나의 프로세스에는 여러 스레드가 존재할 수 있음

예를 들어 게임 엔진을 생각해 보면

<img src="./thread_ex.png" alt="Example Image" width="60%">

같은 프로세스의 스레드들은 일부 자원을 공유

| 자원 | 프로세스 내 스레드 간 공유 |
| :--- | :--- |
| **Code** | 공유 |
| **Data** | 공유 |
| **Heap** | 공유 |
| **Stack** | 각 스레드가 독립적으로 보유 |
| **Register** | 각 스레드가 독립적으로 보유 |

**즉, 같은 프로세스의 스레드들은 같은 전역 변수나 동적 할당 객체에 접근할 수 있지만, 각자의 함수 호출 정보와 지역 변수는 별도의 스택에서 관리**

| 구분 | Process | Thread |
| :--- | :--- | :--- |
| **실행 단위** | 프로그램 실행 단위 | 프로세스 내부 실행 흐름 |
| **메모리 공간** | 독립적 | 프로세스 자원 공유 |
| **Code / Data / Heap** | 독립적인 공간 | 같은 프로세스 내에서 공유 |
| **Stack** | 독립 | 각자 보유 |
| **생성 및 전환 비용** | 상대적으로 큼 | 상대적으로 작음 |

## 왜 멀티스레드를 사용할까?

**핵심은 여러 작업을 동시에 진행하여 CPU 자원을 효율적으로 활용하기 위해서**

예를 들어 렌더링 엔진에서 다음 작업을 생각해 보면
- 메인 스레드: 게임 로직 계산
- 워커 스레드: 메시 데이터 처리
- 다른 워커 스레드: 텍스처 로딩
이 작업들이 서로 독립적이라면 병렬로 실행할 수 있음

다만 여기서 구분해야 할 개념이 있는데
- Concurrency(동시성): 여러 작업이 겹치는 시간 동안 진행되는 것.
- Parallelism(병렬성): 여러 작업이 실제로 동시에 실행되는 것.

멀티스레드를 사용한다고 모든 작업이 반드시 병렬로 실행되는 것은 아님

**CPU 코어 수나 스케줄링 상황에 따라 달라짐**

---

### 공유 자원에 대한 동기화 문제

> 게임 엔진에서 Main Thread가 `std::vector<Mesh>`에 원소를 추가하고 있는데, Worker Thread가 같은 벡터를 동시에 순회하고 있음

이 상황에서 어떤 문제가 발생할 수 있을까? 그리고 왜 그런 문제가 발생할 수 있을까?

**공유 자원에 대한 동기화 문제** 가 발생

```cpp
std::vector<Mesh> meshes;
```

<img src="./thread_stack.png" alt="Example Image" width="60%">

`push_back()`이 vector의 크기와 내부 상태를 변경하는 동안 Worker Thread가 동시에 읽으면 **Data Race(데이터 경쟁)** 가 발생할 수 있음

C++에서는 동기화되지 않은 동시 접근 중 하나 이상이 쓰기 작업이라면 데이터 레이스가 발생할 수 있고, 이는 Undefined Behavior

| 상황 | 문제 |
| :--- | :--- |
| **동시 읽기** | 일반적으로 안전 (다른 스레드가 수정하지 않는 경우) |
| **한쪽 읽기 + 한쪽 쓰기** | 동기화가 없다면 Data Race 가능 |
| **한쪽 삽입 + 한쪽 순회** | Data Race 및 Iterator Invalidation 가능 |
| **재할당 중 기존 원소 접근** | 무효화된 참조·Iterator 사용 가능 |

*cf. Data Race(데이터 경합): 둘 이상의 스레드가 동기화(뮤텍스, 원자적 연산 등) 없이 같은 메모리 위치에 동시에 접근할 때, 그중 적어도 하나가 쓰기 작업인 상황*

---

## `std::thread` — 스레드 생성과 관리

C++에서 스레드를 생성하고 관리할 때 사용하는 표준 라이브러리가 `std::thread`

### 스레드 생성

`<thread>` 헤더를 포함하고, 실행할 함수나 람다를 전달하면 됌

```cpp
void Worker() {
    std::cout << "Worker Thread" << '\n';
}

int main() {
    std::thread worker(Worker);

    std::cout << "Main Thread" << '\n';

    worker.join();

    return 0;
}
```

- `std::thread worker(Worker);` : 새로운 스레드를 생성하고 `Worker()` 실행
- `worker.join();` : **Worker Thread가 종료될 때까지 Main Thread가 대기**

### `join()`과 `detach()`

- `join()`: 스레드가 종료될 때까지 기다림
- `detach()`: 스레드를 현재 thread 객체의 관리에서 분리

`detach()`는 **실행 중인 스레드의 수명과 접근 데이터의 수명을 별도로 관리해야 하므로 잘못 사용하면 Dangling Reference나 메모리 접근 문제가 발생할 수 있음**

`std::thread` 객체가 소멸할 때 아직 `join()`이나 `detach()되지 않은 상태라면 std::terminate()`가 호출

---

### cf. GPU 병렬 처리와 CPU 멀티스레딩은 다름

<div align="center">

  <img src="./GPUvsCPU.png" alt="Example Image" width="80%">
  <br> 그래픽스 프로그래밍에는 크게 두 가지 병렬 처리 영역이 존재 <br/>
</div>

  - **CPU 멀티스레딩:** 여러 CPU 스레드가 서로 다른 작업을 동시에 수행하는 것
  - **GPU 병렬 처리:** GPU가 다수의 실행 유닛을 활용해 셰이더 등의 작업을 병렬 실행하는 것

GPU에서 병렬 처리를 한다고 해서 CPU의 멀티스레딩이 필요 없어지는 건 아님

#### DirectX 12에서는 CPU 멀티스레딩도 적극적으로 활용할 수 있음

> DX12는 CPU 멀티스레딩을 활용하기 좋은 API

대표적인 예가 **Command List** 를 여러 스레드에서 생성하는 것

예를 들어 Sponza 씬에 수많은 Mesh가 있다고 가정해 보면
- Main Thread: 카메라 및 프레임 데이터 준비
- Worker Thread 1: 일부 Mesh의 컬링 및 Draw 명령 기록
- Worker Thread 2: 다른 Mesh의 컬링 및 Draw 명령 기록
- Main Thread: 각 Command List를 GPU Command Queue에 제출

DX12에서는 여러 스레드가 각각 별도의 `ID3D12GraphicsCommandList`를 사용해 명령을 기록할 수 있음

**단, 동일한 Command List를 여러 스레드가 동시에 사용하는 것은 일반적인 사용 방식이 아님**

*각 스레드에 독립적인 Command Allocator와 Command List를 할당하는 식으로 구성*

#### [Rieux Renderer](https://github.com/BOLTB0X/Rieux-Renderer)에서는 왜 사용하지 않았을까?

`ExecuteCommandLists()`를 호출했다고 GPU 작업이 즉시 끝나는 것은 아님
- CPU: 명령을 기록하고 GPU에 제출
- GPU: 제출된 명령을 비동기적으로 실행
- Fence: CPU와 GPU 사이의 작업 완료 시점을 동기화

단일 CPU 스레드로 명령을 준비하고 GPU에 제출하는 구조였기 때문에 `std::thread` 를 직접 사용할 필요가 없었던 것

GPU 작업은 CPU와 비동기적으로 진행될 수 있으며, `Fence` 등으로 필요한 시점에 동기화함

**GPU 작업이 병렬적으로 실행되더라도 CPU가 반드시 여러 스레드를 사용해야 하는 것은 아님**

CPU 멀티스레딩이 필요한 상황은

| 작업 | 멀티스레딩 활용 |
| :--- | :--- |
| **대량 Mesh 컬링** | 여러 Worker가 분할 처리 |
| **Draw Command 기록** | 여러 Command List 병렬 생성 |
| **애니메이션 업데이트** | 여러 캐릭터 업데이트 분산 |
| **물리 연산** | 독립적인 물리 작업 분산 |
| **리소스 로딩** | 파일 읽기 및 데이터 준비 분산 |

*cf. 멀티스레딩을 적용한다고 무조건 빨라지는 것은 아님. 작업 분배 비용, 스레드 동기화 비용, 작업량 불균형 등을 고려*

----

## `std::thread` - 람다 전달하기

> 람다(Lambda)는 이름 없이 정의하는 함수 객체

`std::thread`에 람다를 전달하면 해당 람다를 새로운 스레드에서 실행할 수 있음

```cpp
void Worker() {
    std::cout << "Worker Thread" << '\n';
}

// 함수 전달
std::thread t1(Worker);

// 람다 전달
std::thread t2([]() {
    std::cout << "Worker Thread\n";
});
```

두 방식 모두 새로운 스레드에서 작업을 실행한다는 점은 같음

---

### 람다의 외부 변수 접근 — Capture

**람다에서 중요한 개념이 Capture(캡처)**

외부에 선언된 변수를 람다 내부에서 사용하려면 캡처해야 함

*cf. Capture(캡처): 함수가 생성되는 그 순간의 주변 환경(변수 상태)을 사진 찍듯 '포획'해서 함수 내부에 가두어 보관*

```cpp
int value = 100;

std::thread worker2([value]() {
    std::cout << value << '\n';
});

worker2.join();
```

`[value]`는 외부 변수 `value` 를 값으로 캡처한다는 뜻

| 캡처 방식 | 의미 |
| :--- | :--- |
| `[value]` | value를 값으로 캡처 |
| `[&value]` | value를 참조로 캡처 |
| `[=]` | 사용하는 외부 변수를 값으로 캡처 |
| `[&]` | 사용하는 외부 변수를 참조로 캡처 |

### 값 캡처와 참조 캡처의 차이

```cpp
int value = 100;

// 값 캡처
std::thread t1([value]() {
    // 복사된 value 사용
});

// 참조 캡처
std::thread t2([&value]() {
    // 원본 value 사용
});
```

- **값 캡처:** 람다가 외부 변수의 복사본을 사용
- **참조 캡처:** 람다가 외부 변수 자체를 참조

#### 참조 캡처는 특히 스레드에서 조심해야 함

```cpp
std::thread CreateWorker() {
    int value = 100;

    return std::thread([&value]() {
        std::cout << value << '\n';
    });
}
```

코드가 위험한 이유:

- `CreateWorker()`가 종료되면 지역 변수 `value`의 수명이 끝나는데, **Worker Thread는 여전히 해당 변수를 참조할 수 있기 때문**

- 이는 Dangling Reference로 이어질 수 있음

#### 스레드에 함수 인자 전달하기

**람다 캡처 외에도 `std::thread` 생성자에 인자를 직접 전달할 수 있음**

```cpp
void Worker2(int id, int count) {
    std::cout << "Worker ID: " << id << '\n';
    std::cout << "Count: " << count << '\n';
}

int main() {
    // ...

    std::thread worker3(Worker2, 1, 100);

    worker3.join();

    return 0;
}
```

```cpp
std::thread worker3(Worker2, 1, 100);
```

- `Worker2`: 실행할 함수
- 1: 첫 번째 인자
- 100: 두 번째 인자

기본적으로 전달한 인자들은 스레드 내부에서 사용할 수 있도록 값으로 저장 됌

#### 참조로 인자 전달하기 — `std::ref`

원본 변수를 직접 전달하고 싶다면

```cpp
#include <thread>
#include <functional>

void Worker3(int& value) {
    value += 100;
}

int main() {
    // ...

    std::thread worker4(Worker3, std::ref(value));

    worker4.join();

    std::cout << value << '\n'; // 200

    return 0;
}
```

- `std::ref()`는 일반적으로 값으로 전달되는 인자를 참조로 전달할 수 있도록 reference_wrapper로 감싸는 역할

- 참조로 전달된 변수를 여러 스레드가 동시에 수정한다면 **Data Race가 발생할 수 있으므로 동기화가 필요**

---

## Mutex와 Lock — 스레드 동기화

| 개념 | 핵심 |
| :--- | :--- |
| **Race Condition** | 실행 순서에 따라 결과가 달라지는 문제 |
| **Data Race** | 동기화되지 않은 충돌하는 메모리 접근 |
| **Mutex** | 한 번에 하나의 스레드만 접근하도록 제한 |
| **Critical Section** | 보호해야 하는 코드 영역 |
| `lock()` | Mutex 획득 |
| `unlock()` | Mutex 해제 |
| `lock_guard` | RAII를 이용한 자동 Mutex 관리 |
| `std::unique_lock` | 수동 unlock/재획득, 지연 잠금, 조건 변수 연동 등을 지원하는 유연한 RAII 래퍼 |
| `std::scoped_lock` | 여러 Mutex를 교착 상태 없이 한 번에 잠그고 해제하는 RAII 래퍼 (C++17) |
| **Deadlock** | 두 개 이상의 스레드가 서로 점유한 자원의 해제를 기다리며 무한 대기하는 교착 상태 |

*cf. 비즈니스 로직 결과가 달라지면 Race Condition이 될 수 있고, 반대로 동기화 없는 충돌 메모리 접근은 Data Race에 해당*

- *뮤텍스: 소유권 개념이 있으며, 자원에 동시 접근 가능한 스레드가 오직 1개*
- *세마포어: 소유권 개념이 없으며, 설정된 카운트 수만큼 여러 스레드가 동시에 접근할 수 있고 다른 스레드가 해제할 수도 있음*

### Race Condition (경쟁 상태)

**여러 스레드가 동일한 데이터나 리소스를 사용하면서 실행 순서에 따라 결과가 달라지는 상황을 의미**

```cpp
int count = 0;

void Worker() {
    count++;
}
```

두 개의 스레드가 각각 `Worker()`를 1000번 실행한다고 가정해 보면 실행하는 입장에서 기대하는 결과는 `count = 2000`

실제로는 2000보다 작은 값이 나올 수 있음 그 이유는

---

### Data Race (데이터 경쟁)

`count++`는 단순히 하나의 연산처럼 보이지만, 내부적으로는 다음과 같은 작업으로 이루어질 수 있음

1. `count` 값 읽기
2. 읽은 값에 1 더하기
3. 결과를 `count`에 저장하기

두 스레드가 동시에 이 작업을 수행하면 다음과 같은 상황이 발생할 수 있음

<div align="center">

  <img src="./DataRace.png" alt="Example Image" width="80%">
</div>

**이처럼 여러 스레드가 같은 데이터를 동시에 접근하고, 적어도 하나가 쓰기를 수행하며 적절한 동기화가 없다면 Data Race가 발생할 수 있음**

- **Race Condition:** 실행 순서에 따라 결과가 달라질 수 있는 문제
- **Data Race:** 동기화되지 않은 메모리 접근으로 발생하는 C++ 메모리 모델상의 문제

C++에서 Data Race가 발생하면 Undefined Behavior(정의되지 않은 동작)가 발생

Race Condition은 반드시 Data Race를 동반하는 것은 아닌데, 예를 들어 *원자적 연산만 사용하더라도 여러 작업의 실행 순서에 따라 논리적인 결과가 잘못될 수 있음*

---

### Mutex (Mutual Exclusion)

> 이러한 문제를 어떻게 해결할 대표적인 방법이 `std::mutex`

Mutex는 Mutual Exclusion의 약자로, 상호 배제를 의미

쉽게 말하면 **한 번에 하나의 스레드만 특정 코드 영역에 접근하도록 제한하는 객체**

```cpp
#include <iostream>
#include <thread>
#include <mutex>

int count = 0;

std::mutex mtx;

void Worker() {
    mtx.lock();

    count++;

    mtx.unlock();
}

int main() {
    std::thread t1(Worker);
    std::thread t2(Worker);

    t1.join();
    t2.join();

    std::cout << count << '\n';

    return 0;
}
```

이제 `count++`를 실행하는 동안 다른 스레드는 해당 Mutex를 획득할 수 없음

<div align="center">

  <img src="./Mutax_Flow.png" alt="Example Image" width="80%">
</div>

---

#### Critical Section (임계 영역)

**여러 스레드가 동시에 접근하면 문제가 발생할 수 있어 보호해야 하는 코드 영역을 의미**

위 코드에서는 `count++` 가 **임계 영역**

- `lock()`: Mutex를 획득. 다른 스레드가 사용 중이면 획득할 때까지 대기
- `unlock()`: Mutex 해제. 다른 스레드가 획득할 수 있도록 함

*단,* `std::mutex` *를 직접 사용할 때는 주의*

```cpp
mtx.lock();

DoSomething(); // 예외가 발생할 수 있음

mtx.unlock();
```

만약 `DoSomething()`에서 예외가 발생하면 `unlock()`이 실행되지 않을 수 있음

그러면 다른 스레드가 Mutex를 획득하지 못하고 계속 대기하는 문제가 발생할 가능성이 존재

**이런 문제를 해결하기 위해 RAII 기반의 Lock 객체를 사용**

---

### `std::lock_guard`: **Mutex를 자동으로 관리하는 RAII 객체**

생성될 때 Mutex를 획득하고, 객체가 소멸할 때 자동으로 해제

```cpp
int count = 0;

std::mutex mtx;

void Worker() {
    std::lock_guard<std::mutex> lock(mtx);

    count++;
}

int main() {
    std::thread t1(Worker);
    std::thread t2(Worker);

    t1.join();
    t2.join();

    std::cout << count << '\n';

    return 0;
}
```

이 코드에서는 동작과정

1. lock_guard 생성
2. Mutex 자동 획득
3. 임계 영역 실행
4. 함수 종료
5. lock_guard 소멸
6. Mutex 자동 해제

<div align="center">

  <img src="./RAII_Mutex.png" alt="Example Image" width="90%">
</div>

C++에서는 직접 `lock()`과 `unlock()`을 관리하기보다는 `std::lock_guard`를 사용하는 것이 일반적으로 더 안전

---

### `std::unique_lock` - 유연한 Mutex 관리

`std::unique_lock` 역시 RAII를 이용해 Mutex를 관리하지만, `lock_guard` 보다 유연한 기능을 제공

| 비교 | `lock_guard` | `unique_lock` |
| :--- | :--- | :--- |
| **RAII** | O | O |
| **자동 해제** | O | O |
| **수동 unlock/재획득** | X | O |
| **지연된 Lock 획득** | X | O |
| **조건 변수와 사용** | 제한적 | 적합 |

기본 사용법은 `lock_guard`와 비슷

```cpp
std::mutex mtx;

void Worker() {
    std::unique_lock<std::mutex> lock(mtx);

    std::cout << "Critical Section" << '\n';
} // 소멸하면서 Mutex 자동 해제
```

`unique_lock`도 생성될 때 기본적으로 Mutex를 획득하고, 소멸할 때 자동으로 해제한다는 것

그렇다면 왜 `lock_guard`와 별도로 존재

- **Mutex를 필요한 시점에 직접 해제하거나 다시 획득할 수 있기 때문**

#### `unlock()`과 `lock()` — 잠금 해제 및 재획득

```cpp
void Worker() {
    std::unique_lock<std::mutex> lock(mtx);

    // Mutex 획득
    DoSomething();

    lock.unlock();

    // Mutex 해제 상태
    DoOtherSomething();

    lock.lock();

    // Mutex 재획득
    DoSomethingElse();
}
```

<div align="center">

  <img src="./unique_lock.png" alt="Example Image" width="60%">
</div>

`unique_lock`은 **필요에 따라 Mutex를 해제하고 다시 획득할 수 있다는 점이 특징**

- Mutex의 잠금 상태만 변경된 것이고, 객체는 여전히 Mutex 관리 권한을 가지고 있음

*단,* `unlock()` *이후에는 보호되지 않는 상태이므로 공유 데이터에 접근할 때 주의*

---

### `defer_lock` — 잠금 획득 지연하기

```cpp
std::unique_lock<std::mutex> lock(mtx, std::defer_lock);
```

`std::defer_lock`은 객체를 생성할 때 Mutex를 즉시 획득하지 않도록 하는 옵션

```cpp
#include <mutex>

std::mutex mtx;

void Worker() {
    std::unique_lock<std::mutex> lock(mtx, std::defer_lock);

    // 아직 Mutex를 획득하지 않은 상태
    DoSomething();

    lock.lock();

    // 이제 Mutex 획득
    UpdateSharedData();
}
```

주의할 점은 `DoSomething()`이 공유 데이터에 접근한다면 Mutex를 획득하지 않은 상태이므로 동기화가 보장되지 않음

`defer_lock`은 잠금을 나중에 획득해야 할 때 사용하는 기능이지, 동기화를 생략하는 기능은 아님

| 옵션 | 동작 |
| :--- | :--- |
| **기본 생성** | 생성과 동시에 Mutex 획득 |
| `std::defer_lock` | 생성 시 획득하지 않음 |
| `std::try_to_lock` | 즉시 획득을 시도하고 실패하면 잠기지 않은 상태로 생성 |
| `std::adopt_lock` | 이미 획득한 Mutex의 소유권을 인수 |

---

### `lock_guard`와 `unique_lock`의 차이

| 기능 | lock_guard | unique_lock |
| :--- | :--- | :--- |
| **RAII** | O | O |
| **자동 Mutex 해제** | O | O |
| **수동 unlock()** | X | O |
| **재획득 lock()** | X | O |
| **지연 획득** | X | O |
| **소유권 이동** | X | O |
| **메모리 및 관리 비용** | 일반적으로 더 단순 | 추가 상태 관리 |

- 일반적인 임계 영역 보호에는 `lock_guard`가 간결하고 적합해

- 잠금 상태를 변경해야 하거나 조건 변수(Condition Variable)를 사용할 때는 `unique_lock`이 유용

*cf.* `unique_lock` *은 이름과 달리 Mutex 자체를 소유하는 것이 아니라, Mutex의 잠금 소유권을 관리하는 객체*

---

## Deadlock — 교착 상태

**두 개 이상의 스레드가 서로 상대방이 점유한 자원을 기다리면서 영원히 진행하지 못하는 상태를 의미**

두 개의 Mutex가 있다고 가정(Mutex A, Mutex B)

<div align="center">

  <img src="./deadLock.png" alt="Example Image" width="90%">
</div>

Thread A는 Mutex B를 기다리고 있고, Thread B는 Mutex A를 기다리고 있는데

**각 스레드는 자신이 점유한 Mutex를 해제할 수 있는 다음 작업으로 진행하지 못하므로 교착 상태에 빠지게 됌**

---

### Deadlock 발생의 4가지 조건

| 조건 | 의미 |
| :--- | :--- |
| **상호 배제** | 자원을 한 번에 하나의 스레드만 사용 |
| **점유 대기** | 자원을 가진 채 다른 자원을 기다림 |
| **비선점** | 자원을 강제로 빼앗을 수 없음 |
| **순환 대기** | 서로 순환적으로 자원을 기다림 |


Deadlock의 필요조건으로 설명하는 네 가지 조건이 있는데 이 네 조건이 동시에 성립하면 Deadlock이 발생할 수 있음

1. **상호 배제 (Mutual Exclusion):** 한 번에 하나의 스레드만 자원을 사용할 수 있어야 함

    *예를 들어* `std::mutex` *는 한 번에 하나의 스레드만 획득할 수 있음*

2. **점유 대기 (Hold and Wait)**: 스레드가 이미 하나의 자원을 점유한 상태에서 다른 자원을 기다려야 함

    *예를 들어 Thread A가 Mutex A를 획득한 상태에서 Mutex B를 기다리는 상황*

3. **비선점 (No Preemption):* 다른 스레드가 점유한 자원을 강제로 빼앗을 수 없어야 함

    *Mutex를 획득한 스레드가 직접 해제해야 다른 스레드가 사용할 수 있음*

4. **순환 대기 (Circular Wait):** 서로가 점유한 자원을 순환적으로 기다리는 관계가 형성되어야 함

    *예를 들어 *
    - *Thread A → Mutex B 대기*
    - *Thread B → Mutex A 대기*

---

### C++에서 Deadlock이 발생하는 코드

```cpp
std::mutex mutexA;
std::mutex mutexB;

void WorkerA() {
    std::lock_guard<std::mutex> lockA(mutexA);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    std::lock_guard<std::mutex> lockB(mutexB);

    std::cout << "Worker A" << '\n';
}

void WorkerB() {
    std::lock_guard<std::mutex> lockB(mutexB);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    std::lock_guard<std::mutex> lockA(mutexA);

    std::cout << "Worker B" << '\n';
}
```

두 스레드가 거의 동시에 실행되면 다음 상황이 발생할 수 있음

1. Worker A가 mutexA 획득
2. Worker B가 mutexB 획득
3. Worker A가 mutexB 획득을 기다림
4. Worker B가 mutexA 획득을 기다림

결과적으로 서로 기다리는 상태가 됌

*cf.* `sleep_for()` *는 Deadlock을 발생시키는 필수 요소가 아님* *위 코드에서는 두 스레드가 각각 다른 Mutex를 먼저 획득할 가능성을 높이기 위한 예시 장치*

---

### Deadlock을 방지하는 기본 방법

**가장 기초적인 방법은 Mutex 획득 순서를 통일하는 것**

*예를 들어 모든 스레드가 다음 순서로 Mutex를 획득하도록 규칙을 정하는 방법*

```cpp
void WorkerA() {
    std::lock_guard<std::mutex> lockA(mutexA);
    std::lock_guard<std::mutex> lockB(mutexB);
}

void WorkerB() {
    std::lock_guard<std::mutex> lockA(mutexA);
    std::lock_guard<std::mutex> lockB(mutexB);
}
```

스레드가 모두 A → B 순서로 접근하므로 위 예시의 순환 대기를 방지할 수 있음

C++에는 여러 Mutex를 교착 상태 없이 획득하도록 돕는 `std::scoped_lock` 도 있음

```cpp
void WorkerA() {
    // C++17 이상: 여러 뮤텍스를 한 번에 잠그고 스코프 종료 시 자동 해제
    std::scoped_lock lock(mutexA, mutexB);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "[std::scoped_lock] Worker A\n";
}

void WorkerB() {
    std::scoped_lock lock(mutexB, mutexA);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "[std::scoped_lock] Worker B\n";
}

void Run() {
    std::cout << "--- 3. std::scoped_lock Case ---\n";
    std::thread t1(WorkerA);
    std::thread t2(WorkerB);
    t1.join();
    t2.join();
}
```

---