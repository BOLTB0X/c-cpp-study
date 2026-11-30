#include <deque>
#include <iostream>

int main()
{
    std::deque<int> numbers = {10, 20, 30};

    numbers.push_front(5);
    numbers.push_back(40);

    // 5, 10, 20, 30, 40

    numbers.pop_front();
    numbers.pop_back();

    // 10, 20, 30

    for (int num : numbers)
        std::cout << num << " ";

    return 0;
}