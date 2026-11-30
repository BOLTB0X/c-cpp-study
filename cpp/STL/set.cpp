#include <iostream>
#include <set>

int main() {
    std::set<int> numbers;

    numbers.insert(30);
    numbers.insert(10);
    numbers.insert(20);
    numbers.insert(20);

    for (int num : numbers) {
        std::cout << num << " ";
    }
    // 10 20 30

    // 검색
    if (numbers.find(20) != numbers.end()) {
        std::cout << "Found";
    }

    // 삭제
    numbers.erase(20);

    return 0;
}