#include <iostream>
#include <map>
#include <string>
#include <algorithm>

int main() {
    std::map<std::string, int> resources;

    resources["Texture"] = 100;
    resources["Mesh"] = 200;
    resources["Shader"] = 300;

    std::cout << resources["Mesh"] << '\n'; // 200

    // 검색
    auto iter = resources.find("Texture");

    if (iter != resources.end()) {
        std::cout << iter->second;
    }

    // 삭제
    resources.erase("Mesh");

    // 존재 여부 확인
    // if (resources.contains("Texture")) {
    //     std::cout << "Found";
    // }

    return 0;
}