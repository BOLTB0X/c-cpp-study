#include <iostream>
#include <unordered_map>
#include <string>

int main() {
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

    return 0;
}