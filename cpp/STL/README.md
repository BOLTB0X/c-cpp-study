# STL(Standard Template Library)

- *표준 템플릿 라이브러리(Standard Template Library, STL)**

- 재사용 가능한 일반화된 구성 요소들을 제공

---

## Container

C++ **표준 템플릿 라이브러리(Standard Template Library, STL)** 에서 컨테이너는 데이터를 저장하고 관리하는 객체

배열은 데이터를 연속된 메모리 공간에 저장하지만 실제 프로그램에서는 데이터 개수가 항상 고정되어 있지 않음

- 실행 중 데이터가 추가될 가능성
- 중간에 데이터가 삭제될 가능성
- 특정 조건에 따라 데이터를 검색해야 할 상황
- 데이터가 정렬된 상태로 유지되어야 할 상황

**다양한 요구사항을 해결하기 위해 STL 컨테이너를 사용**

1. **Sequence Containers(순차 컨테이너)**
    데이터를 순서에 따라 저장: `vector`, `list`, `deque`, `array`

2. **Associative Containers(연관 컨테이너)**
    데이터를 정렬된 기준에 따라 관리: `map`, `set`, `multimap`, `multiset`

3. **Unordered Containers(비순차 연관 컨테이너)**
    해시를 이용해 데이터를 관리: `unordered_map`, `unordered_set`, `unordered_multimap`, `unordered_multiset`

---

### `begin()` 과 `end()`

C++에서 컨테이너의 요소들을 순차적으로 접근하기 위해 사용되는 **반복자(Iterator)** 를 반환

- `begin()` : 순회의 시작점

- `end()` : 순회의 종료점

C++ 표준 라이브러리의 모든 순회는 **[begin, end)** 와 같은 반열린 구간(Half-Open Range)을 따름

```cpp
for (auto it = container.begin(); it != container.end(); ++it) {
    // 순회 조건: 반복자가 end()가 아닐 때까지
    // *it를 통해 현재 요소를 안전하게 사용
}
```

---

### `sort` 에서 활용

```cpp
std::vector<int> data = {30, 10, 40, 20};

std::sort(data.begin(), data.end());

for (int val : data) {
    std::cout << val << " "; // 10 20 30 40
}
```

---

### `find` 에서 활용

```cpp
void pra_find() {
    std::vector<int> numbers = {10, 15, 20, 25, 30};
    int target_found = 15;
    int target_not_found = 99;

    std::cout << "현재 컨테이너: {10, 15, 20, 25, 30}\n\n";

    // std::find(시작 반복자, 종료 반복자, 찾을 값)
    auto it_found = std::find(numbers.begin(), numbers.end(), target_found);

    if (it_found != numbers.end()) {
        // 성공: 찾았을 경우, 해당 요소를 가리키는 반복자를 반환
        
        // *it_found로 찾은 요소의 값을 역참조
        std::cout << "검색 성공: " << target_found << "를 찾았습니다. (값: " << *it_found << ")\n";
        
        // 반복자가 begin()에서 얼마나 떨어져 있는지 (인덱스) 계산
        // std::distance는 두 반복자 사이의 거리를 계산
        auto index = std::distance(numbers.begin(), it_found);
        std::cout << "   -> 인덱스: " << index << "\n";
    } else {
        // 실패
        std::cout << "검색 실패.\n";
    }

    auto it_not_found = std::find(numbers.begin(), numbers.end(), target_not_found);

    if (it_not_found != numbers.end()) {
        // 성공
        std::cout << "검색 성공.\n";
    } else {
        // 실패
        std::cout << "검색 실패: " << target_not_found << "를 찾지 못했습니다.\n";
        std::cout << "   -> 반환된 반복자는 numbers.end()와 같습니다.\n";
    }
}

int main() {
    pra_find();
    return 0;
}
```

---

## Iterator Invalidation

### Iterator란?

**컨테이너 내부의 원소를 가리키고 순회할 수 있도록 제공하는 객체**

쉽게 말하면 컨테이너의 원소에 접근하기 위한 일종의 포인터와 비슷한 역할

```cpp
std::vector<int>::iterator iter = v.begin();
std::cout << *iter << '\n'; // 10
```

`begin()`은 첫 번째 원소를 가리키는 **Iterator** 를 반환

`*iter`는 **Iterator** 가 **가리키는 원소에 접근하는 역참조(Dereference) 연산**

자주 사용하는 Iterator 함수

- `begin()`: 첫 번째 원소
- `end()`: 마지막 원소 다음 위치
- `rbegin()`: 역방향 순회의 첫 번째 위치
- `rend()`: 역방향 순회의 끝 위치

`end()`가 마지막 원소를 가리키는 것이 아니라 마지막 원소 다음 위치를 나타낸다는 것, 따라서 `*numbers.end()`처럼 역참조하면 안 됌

---

### Iterator의 종류

모든 컨테이너의 Iterator가 같은 기능을 제공하는 것은 아님

Iterator는 지원하는 이동 방식에 따라 여러 종류로 구분

| Iterator 종류 | 지원하는 기능 | 대표 컨테이너 |
| :--- | :--- | :--- |
| **Forward** | 앞으로 이동 | `unordered_map`, `unordered_set` |
| **Bidirectional** | 앞·뒤 이동 | `list`, `map`, `set` |
| **Random Access** | 임의 위치로 이동 | `vector`, `deque` |

---

### Iterator Invalidation 이란?

**컨테이너의 변경으로 기존 Iterator가 더 이상 유효하지 않게 되는 현상을 의미**

왜 이런 일이 발생할까?

`vector`의 메모리 구조를 다시 생각해 보면 `vector`는 연속된 메모리 공간을 사용

그런데 capacity가 부족해지면 새로운 메모리 공간을 확보하고 기존 원소를 이전해야 함

**이때 기존 Iterator는 이전 메모리 공간을 가리키고 있었기 때문에 더 이상 사용할 수 없음**

---

### 재할당으로 인한 Iterator 무효화

```cpp
v.reserve(3);
v = {10, 20, 30};
auto iter2 = v.begin();

v.push_back(40);

std::cout << *iter2 << '\n'; // 잘못된 접근
```

현재 `vector`의 상태는 
- size: 3
- capacity: 3

이 상태에서 `push_back(40)`을 실행하면 재할당이 발생

<div style="text-align: center;">
<img src="/cpp/Vector/vector_re.png" alt="Example Image" width="100%">
<br/> AI 이미지 생성
</div>

**무효화된 Iterator를 역참조하는 것은 정의되지 않은 동작**

다시 사용하려면 새로운 Iterator를 받아야 함

---

### 재할당이 발생하지 않아도 Iterator가 무효화되는 경우

```cpp
std::vector<int> numbers = {10, 20, 30, 40, 50};
auto iter3 = numbers.begin() + 2;

numbers.insert(numbers.begin() + 1, 15);
// 기존: 10 20 30 40 50
// 삽입: 10 15 20 30 40 50
```

재할당이 발생하지 않았더라도 삽입 위치와 그 이후를 가리키던 Iterator는 무효화 됌

이유는 삽입 위치 이후의 원소들이 이동하기 때문

**정확한 무효화 규칙**

| vector 연산 | Iterator 무효화 범위 |
| :--- | :--- |
| `push_back()` | 재할당 시 전체, 재할당이 없으면 기존 원소 Iterator는 유지되지만 `end()`는 무효화 |
| `insert()` | 재할당 시 전체, 재할당이 없으면 삽입 위치와 그 이후 |
| `erase()` | 삭제된 위치와 그 이후 |
| `clear()` | 모든 원소 Iterator |
| `reserve()` | 실제 capacity가 변경되면 모든 Iterator |
| `pop_back()` | 삭제된 원소와 기존 end() |

---

### 안전한 Iterator 사용법

```cpp
// 잘못된 상황
for (auto iter = numbers.begin();
     iter != numbers.end();
     ++iter) {
    if (*iter == 20) {
        numbers.erase(iter);
    }
}
```

`erase()`를 실행하면 해당 Iterator와 그 이후 Iterator가 무효화 됌

그런데 반복문에서 `++iter`를 실행하면 이미 무효화된 Iterator를 사용하게 될 수 있음

**올바른 방식은 `erase()`가 반환하는 새로운 Iterator를 사용**

```cpp
for (auto iter = numbers.begin();
     iter != numbers.end();) {
    if (*iter == 20) {
        iter = numbers.erase(iter);
    } else {
        ++iter;
    }
}
```

*cf. 단순히 특정 값들을 삭제하려는 목적이라면 C++20의* `std::erase()` *도 사용할 수 있음*

---

## Sequence Container

### [`std::vector`](https://github.com/BOLTB0X/c-cpp-study/tree/main/cpp/Vector) — 동적 배열

`std::vector`는 데이터를 메모리상 연속된 공간에 저장하는 동적 배열

```cpp
std::vector<int> numbers = {10, 20, 30, 40};
```

- 연속된 메모리 공간에 데이터 저장
- 인덱스를 이용한 빠른 접근: $O(1)$
- 마지막 위치에 데이터 추가: 평균 $O(1)$
- 중간 삽입 및 삭제: $O(N)$


---

### `std::list` — 이중 연결 리스트

**이중 연결 리스트(Doubly Linked List) 구조를 사용하는 컨테이너**

<div style="text-align: center;">
<img src="./DoublyLinkedList.png" alt="Example Image" width="90%">
<br/> AI 이미지 생성
</div>

각 원소가 독립적인 노드(Node)에 저장되고, 각 노드는 일반적으로 이전 노드와 다음 노드를 가리키는 연결 정보를 가짐

```cpp
std::list<int> numbers = {10, 20, 30};
// [10] <-> [20] <-> [30]
```

**특징**

- 데이터가 연속된 메모리에 저장되지 않음
- 임의 접근 불가능: $O(N)$
- 특정 위치를 알고 있다면 삽입 및 삭제: $O(1)$
- 양방향 순회 가능

여기서 중요한 것은 **삽입과 삭제가 $O(1)$ 이라는 조건**, **원하는 위치를 찾는 과정까지 포함하면 $O(N)$ 이 될 수 있음**

---

#### `insert()`

**Iterator가 가리키는 위치에 새로운 원소를 삽입**

```cpp
auto iter = numbers.begin();
++iter; // 20을 가리킴

numbers.insert(iter, 15);
// 10 <-> 15 <-> 20 <-> 30
```

기존 노드 사이의 연결을 조정해 새로운 노드를 삽입하는 방식
- 이미 위치를 알고 있다면 삽입은 $O(1)$
- 기존 원소들의 Iterator는 유지

#### `erase()`

**Iterator가 가리키는 원소를 삭제**

```cpp
auto iter = numbers.begin();
++iter; // 20을 가리킴

numbers.erase(iter);
// 10 <-> 30
```

삭제 대상 노드를 연결 구조에서 분리하고 해당 원소를 제거
- Iterator로 삭제 위치를 알고 있다면 $O(1)$
- 삭제된 원소의 Iterator만 무효화

#### `splice()`

**다른 list의 원소를 현재 list로 옮기는 기능**

```cpp
std::list<int> a = {10, 20, 30};
std::list<int> b = {100, 200};

auto iter2 = a.begin();
++iter2; // 20 위치

a.splice(iter2, b);
// a: 10 <-> 100 <-> 200 <-> 20 <-> 30
// b: (비어 있음)
```

중요한 점은 `splice()`가 일반적으로 원소를 복사하거나 이동 생성하는 방식이 아니라 노드의 연결 관계를 변경한다는 것

즉, 기존 노드를 다른 리스트에 연결하는 기능

---

#### std::list의 Iterator 특징과 Invalidation

`std::list`의 Iterator는 **Bidirectional Iterator(양방향 반복자)**

앞으로도(`++iter`), 뒤로도(`--iter`) 이동 가능

하지만 `vector`와 달리 임의 접근(`iter + 2`)은 지원 X

#### Iterator Invalidation 규칙

| 작업 | 기존 Iterator |
| :--- | :--- |
| `insert()` | 모두 유지 |
| `erase()` | 삭제된 원소만 무효화 |
| `splice()` | 옮겨진 원소의 Iterator도 유지 |
| `clear()` | 모든 원소 Iterator 무효화 |


---

### `std::deque` — 양방향 큐

`std::deque` *는 Double-Ended Queue의 약자*, **이름 그대로 앞과 뒤 양쪽에서 데이터를 추가하거나 삭제하기에 적합한 컨테이너**

<div style="text-align: center;">
<img src="./Deque.png" alt="Example Image" width="100%">
<br/> AI 이미지 생성
</div>

일반적으로 여러 개의 고정 크기 메모리 블록을 관리하는 구조를 사용

- 여러 개의 메모리 블록을 이용하는 구조
- 앞과 뒤에서 삽입 및 삭제: $O(1)$
- 인덱스를 이용한 접근: $O(1)$
- 전체 데이터가 하나의 연속된 메모리에 저장되지는 않음

---

#### `push_front()`, `push_back()`, `pop_front()`, `pop_back()`

```cpp
std::deque<int> numbers = {10, 20, 30};

numbers.push_front(5);
numbers.push_back(40);

// 5, 10, 20, 30, 40

numbers.pop_front();
numbers.pop_back();

// 10, 20, 30
```

| 함수 | 동작 |
| :--- | :--- |
| `push_front()` | 앞에 원소 추가 |
| `push_back()` | 뒤에 원소 추가 |
| `pop_front()` | 앞 원소 삭제 |
| `pop_back()` | 뒤 원소 삭제 |

모두 끝부분에서 수행하는 작업으로 시간복잡도는 $O(1)$

---

#### Iterator 특징과 Invalidation

`deque`는 `vector` 와 마찬가지로 **Random Access Iterator(임의 접근 반복자)**를 지원

```cpp
std::deque<int> numbers = {10, 20, 30, 40};

auto iter = numbers.begin();

std::cout << *(iter + 2); // 30
std::cout << numbers[2];  // 30
```

다만 메모리 구조는 vector와 다름

---

#### Iterator Invalidation

| 작업 | Iterator |
| :--- | :--- |
| **앞 또는 뒤 삽입** | 기존 Iterator 무효화 |
| **앞 또는 뒤 삭제** | 삭제된 원소 Iterator 무효화, 나머지는 일반적으로 유지 |
| **중간 삽입** | 모든 Iterator 무효화 |
| **중간 삭제** | 모든 Iterator 무효화 |

---

## Associative Containers

### 연관 컨테이너란?

**원소를 Key 기준으로 정렬된 상태로 관리하는 컨테이너**

| 컨테이너 | 저장 데이터 | 중복 Key |
| :--- | :--- | :--- |
| `std::map` | Key + Value | 불가능 |
| `std::set` | Key | 불가능 |
| `std::multimap` | Key + Value | 가능 |
| `std::multiset` | Key | 가능 |

**map은 Key와 Value를 함께 저장하고, set은 Key 자체를 저장한다는 점이 핵심**

---

### `std::map`

#### 기본 개념

**`std::map`은 Key와 Value를 하나의 데이터로 저장하는 컨테이너**

ex.
- Key: 리소스 이름
- Value: 리소스 객체

```cpp
std::map<std::string, int> resources;

resources["Texture"] = 100;
resources["Mesh"] = 200;
resources["Shader"] = 300;
std::cout << resources["Mesh"]; // 200
```

```
Key       Value
----------------
Mesh      200
Shader    300
Texture   100
```

**삽입 순서와 관계없이 Key 기준으로 정렬이 되는 것이 특징**

---

#### 내부 자료구조: Red Black Tree

`std::map`은 일반적으로 **Red-Black Tree(레드-블랙 트리)** 라는 균형 이진 탐색 트리로 구현

<div style="text-align: center;">
<img src="./redblackTree.jpeg" alt="Example Image" width="90%">
<br/> 이미지 출처: 위키피디아
</div>

이진 탐색 트리의 기본 원리는
- 왼쪽 자식 노드: 부모보다 작은 Key
- 오른쪽 자식 노드: 부모보다 큰 Key

**Red-Black Tree는 트리의 높이가 한쪽으로 지나치게 치우치지 않도록 균형을 유지**

다음 연산들이 일반적으로 $O(log N)$

| 연산 | 시간 복잡도 |
| :--- | :--- |
| **검색** | $O(log N)$ |
| **삽입** | $O(log N)$ |
| **삭제** | $O(log N)$ |

---

#### 자주 사용하는 함수

```cpp
resources["Texture"] = 100;
resources.insert({"Mesh", 200});

// 검색
auto iter = resources.find("Texture");

if (iter != resources.end()) {
    std::cout << iter->second;
}

// 삭제
resources.erase("Mesh");

// 존재 여부 확인
if (resources.contains("Texture")) {
    std::cout << "Found";
}
```

| 연산 | 설명 |
| :--- | :--- |
| `insert()` | Key-Value 삽입 |
| `find()` | Key 검색 |
| `erase()` | 원소 삭제 |
| `contains()` | Key 존재 여부 확인 (C++20) |
| `operator[]` | Key로 Value 접근 및 필요하면 삽입 |

`operator[]`는 존재하지 않는 Key를 사용하면 해당 Key와 기본 초기화된 Value를 새로 삽입

```cpp
std::map<std::string, int> data;

int value = data["Unknown"];
```

---

### `std::set`

Key 자체를 저장하는 컨테이너야, `map`과 달리 Key와 Value를 구분하지 않음

```cpp
std::set<int> numbers;

numbers.insert(30);
numbers.insert(10);
numbers.insert(20);
numbers.insert(20);

for (int num : numbers) {
    std::cout << num << " ";
}
// 10 20 30
```

두 가지 특징을 확인할 수 음
1. 자동으로 오름차순 정렬
2. 중복된 값은 저장하지 않음

---

#### 내부 자료구조

`std::set` 역시 일반적으로 Red-Black Tree를 사용

따라서 검색, 삽입, 삭제 모두 $O(log N)$

```cpp
// 검색
if (numbers.find(20) != numbers.end()) {
    std::cout << "Found";
}

// 삭제
numbers.erase(20);
```

---

## Unordered Containers

### Unordered Container란?

> `map`, `set`은 Red-Black Tree를 기반으로 Key를 정렬해서 관리

`unordered_map`, `unordered_set`은 **Hash Table(해시 테이블)** 을 기반으로 데이터를 관리

- *unordered는 정렬된 순서를 보장하지 않는다는 뜻*

| 구분 | map / set | unordered_map / unordered_set |
| :--- | :--- | :--- |
| **내부 구조** | 균형 이진 탐색 트리 | 해시 테이블 |
| **데이터 정렬** | Key 기준 정렬 | 정렬되지 않음 |
| **검색** | $O(log N)$ | 평균 $O(1)$ |
| **삽입** | $O(log N)$ | 평균 $O(1)$ |
| **삭제** | $O(log N)$ | 평균 $O(1)$ |
| **최악의 경우** | $O(log N)$ | $O(N)$ |

---

#### Hash Table의 기본 구조

<div style="text-align: center;">
<img src="https://thumb.wikimedia.org/wikipedia/commons/thumb/7/7d/Hash_table_3_1_1_0_1_0_0_SP.svg/1280px-Hash_table_3_1_1_0_1_0_0_SP.svg.png?utm_source=ko.wikipedia.org&utm_campaign=index&utm_content=thumbnail" alt="Example Image" width="90%">
<br/> 이미지 출처: 위키피디아(해시 테이블로 구현된 작은 전화번호부
)
</div>

**Key를 해시 함수(Hash Function)에 전달해서 저장 위치를 계산하는 자료구조**

```cpp
std::unordered_map<std::string, int> resources;

resources["Texture"] = 100;
resources["Mesh"] = 200;
resources["Shader"] = 300;
```

<div style="text-align: center;">
<img src="./hashtable.png" alt="Example Image" width="90%">
<br/> AI 생성 이미지 
</div>

**즉, 데이터를 찾을 때 모든 원소를 처음부터 순회하는 대신 해시값을 이용해 해당 `Bucket`을 찾아가는 것**

---

#### Collision(해시 충돌)

서로 다른 Key가 같은 Bucket을 가리킬 수 있는데  이를 **Collision(해시 충돌)** 이라 함

```
Key: "Texture" ──┐
                ├──> Bucket 2
Key: "Material" ┘
```

해시 함수가 서로 다른 Key에 동일한 해시값 또는 동일한 `Bucket Index`를 반환할 수 있기 때문

C++의 `unordered_map`, `unordered_set`은 일반적으로 충돌을 해결하기 위해 **Separate Chaining(분리 연결법) 계열의 방식**

<div style="text-align: center;">
<img src="./SeparateChaining.png" alt="Example Image" width="90%">
<br/> AI 생성 이미지 
</div>

**충돌이 많아지면 검색 성능이 저하될 수 있어, 해시 테이블은 적절한 Bucket 수와 분산이 중요**

---

#### `std::unordered_map`

**Key와 Value를 저장하는 해시 테이블 기반 컨테이너**

```cpp
std::unordered_map<std::string, int> resources;

// 삽입
resources["Texture"] = 100;
resources["Mesh"] = 200;
resources["Shader"] = 300;

// 검색
auto iter = resources.find("Mesh");

if (iter != resources.end()) {
    std::cout << iter->second << '\n'; // 200
}

// 삭제
resources.erase("Mesh");

// 존재 여부 확인
if (resources.find("Texture") != resources.end()) {
    std::cout << "Found" << '\n';
}
```

Key가 정렬되지 않고 해시 테이블을 통해 검색한다는 차이가 있음

---

#### `std::unordered_set`

```cpp
std::unordered_set<int> objectIDs;

objectIDs.insert(100);
objectIDs.insert(200);
objectIDs.insert(300);
objectIDs.insert(200);

for (int id : objectIDs) {
    std::cout << id << " ";
}
```

**Key 자체를 저장하는 컨테이너**, `set` 과 마찬가지로 중복 원소를 허용하지 않음

---

#### Rehash와 Load Factor

해시 테이블에서 알아야 할 개념이 두 가지 있음

1. **Load Factor (부하율)**

    현재 저장된 원소 수를 Bucket 수로 나눈 값

    $$
    \text{Load Factor} = \frac{\text{Number of Elements}}{\text{Number of Buckets}}
    $$

    부하율이 높아지면 Bucket 하나에 원소가 몰릴 가능성이 커짐

2. **Rehash (재해싱)**

    원소가 늘어나 부하율이 컨테이너의 최대 부하율을 초과하는 등 재해싱 조건이 발생하면 Bucket 구조를 다시 구성해

    이때 원소들의 해시값을 기준으로 새로운 Bucket에 배치하게 됌
    
    ```cpp
    std::unordered_map<int, int> data;

    data.max_load_factor(0.7f);
    data.reserve(1000);
    ```

    - `max_load_factor()`: 최대 부하율 설정 및 조회
    - `reserve()`: 지정한 원소 수를 수용할 수 있도록 Bucket 공간 확보

    참고로 재해싱이 발생하면 기존 Iterator가 무효화 하지만 원소 자체의 참조와 포인터는 유지

#### 비교

| 구분 | map | unordered_map |
| :--- | :--- | :--- |
| **자료구조** | Red-Black Tree | Hash Table |
| **정렬** | Key 기준 | 정렬 없음 |
| **검색** | $O(log N)$ | 평균 $O(1)$ |
| **최악 검색** | $O(log N)$ | $O(N)$ |
| **Iterator** | 양방향 | Forward |
| **Iterator 무효화** | 삽입 시 기존 원소 유지 | Rehash 시 전체 무효화 |

## 참고

- [블로그 참고 - c++ vector의 begin() 과 end() 함수(생귀맨)](https://sanguineman.tistory.com/7)

- [블로그 참고 - kim선달](https://cppmagister.tistory.com/30)