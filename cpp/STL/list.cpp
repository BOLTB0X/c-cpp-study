#include <iostream>
#include <list>

int main() {
    std::list<int> numbers = {10, 20, 30};

    std::cout << "Elements in the list: ";
    for (const auto& element : numbers) {
        std::cout << element << " ";
    }

    auto iter = numbers.begin();
    ++iter; // 20을 가리킴

    numbers.insert(iter, 15);

    std::cout << "\nElements after inserting 15: ";
    for (const auto& element : numbers) {
        std::cout << element << " ";
    }

    numbers.erase(iter);
    std::cout << "\nElements after erasing 20: ";
    for (const auto& element : numbers) {
        std::cout << element << " ";
    }

    std::list<int> a = {10, 20, 30};
    std::list<int> b = {100, 200};

    auto iter2 = a.begin();
    ++iter2; // 20 위치

    a.splice(iter2, b);

    std::cout << "\nElements after splicing: ";
    for (const auto& element : a) {
        std::cout << element << " ";
    }

    return 0;
}