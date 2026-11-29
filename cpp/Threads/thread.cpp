#include <iostream>
#include <thread>
#include <functional>

void Worker() {
    std::cout << "Worker Thread" << '\n';
}

void Worker2(int id, int count) {
    std::cout << "Worker ID: " << id << '\n';
    std::cout << "Count: " << count << '\n';
}

void Worker3(int& value) {
    value += 100;
}

int main() {
    std::thread worker(Worker);

    std::cout << "Main Thread" << '\n';

    worker.join();


    // 함수 전달
    std::thread t1(Worker);

    // 람다 전달
    std::thread t2([]() {
        std::cout << "Worker Thread\n";
    });

    int value = 100;

    std::thread worker2([value]() {
        std::cout << value << '\n';
    });

    worker2.join();

    std::thread worker3(Worker2, 1, 100);

    worker3.join();

    std::thread worker4(Worker3, std::ref(value));

    worker4.join();

    std::cout << value << '\n'; // 200

    return 0;
}
