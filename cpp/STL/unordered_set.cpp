#include <iostream>
#include <unordered_set>

int main()
{
    std::unordered_set<int> objectIDs;

    objectIDs.insert(100);
    objectIDs.insert(200);
    objectIDs.insert(300);
    objectIDs.insert(200);

    for (int id : objectIDs) {
        std::cout << id << " ";
    }
    return 0;
}