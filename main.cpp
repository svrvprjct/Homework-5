#include "MyList.hpp"
#include "MyVector.hpp"

#include <iostream>

int main() {
    std::cout << "List" << std::endl;
    MyList<int> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    for (size_t i = 0; i < list.size(); ++i) {
        std::cout << list[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "Size: " << list.size() << std::endl;
    list.erase(6); // List: 0, 1, 2, 3, 4, 5, 7, 8, 9
    list.erase(4); // List: 0, 1, 2, 3, 5, 7, 8, 9
    list.erase(2); // List: 0, 1, 3, 5, 7, 8, 9

    for (size_t i = 0; i < list.size(); ++i) {
        std::cout << list[i] << " ";
    }
    std::cout << std::endl;

    list.insert(0, 10); // List: 10, 0, 1, 3, 5, 7, 8, 9
    for (size_t i = 0; i < list.size(); ++i) {
        std::cout << list[i] << " ";
    }
    std::cout << std::endl;

    size_t mid = list.size() / 2;
    list.insert(mid, 20); // List: 10, 0, 1, 3, 20, 5, 7, 8, 9
    for (size_t i = 0; i < list.size(); ++i) {
        std::cout << list[i] << " ";
    }
    std::cout << std::endl;

    list.insert(list.size(), 30); // List: 10, 0, 1, 3, 20, 5, 7, 8, 9, 30
    for (size_t i = 0; i < list.size(); ++i) {
        std::cout << list[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "list address:        " << &list[0] << std::endl;
    MyList<int> copiedList = list;
    std::cout << "Copied list address: " << &copiedList[0] << std::endl;
    for (auto el : copiedList) {
        std::cout << el << " ";
    }
    std::cout << std::endl;

    std::cout << "list address:       " << &list[0] << std::endl;
    MyList<int> movedList = std::move(list);
    std::cout << "Moved list address: " << &movedList[0] << std::endl;
    for (auto el : movedList) {
        std::cout << el << " ";
    }
    std::cout << std::endl;

///////////////////////////////////////
    std::cout << "Vector" << std::endl;
    MyVector<int> vector;
    for (int i = 0; i < 10; ++i) {
        vector.push_back(i);
    }
    for (size_t i = 0; i < vector.size(); ++i) {
        std::cout << vector[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "Size: " << vector.size() << std::endl;

    vector.erase(6); // Vector: 0, 1, 2, 3, 4, 5, 7, 8, 9
    vector.erase(4); // Vector: 0, 1, 2, 3, 5, 7, 8, 9
    vector.erase(2); // Vector: 0, 1, 3, 5, 7, 8, 9

    for (size_t i = 0; i < vector.size(); ++i) {
        std::cout << vector[i] << " ";
    }
    std::cout << std::endl;

    vector.insert(0, 10); // Vector: 10, 0, 1, 3, 5, 7, 8, 9
    for (size_t i = 0; i < vector.size(); ++i) {
        std::cout << vector[i] << " ";
    }
    std::cout << std::endl;

    mid = vector.size() / 2;
    vector.insert(mid, 20); // Vector: 10, 0, 1, 3, 20, 5, 7, 8, 9
    for (size_t i = 0; i < vector.size(); ++i) {
        std::cout << vector[i] << " ";
    }
    std::cout << std::endl;

    vector.insert(vector.size(), 30); // Vector: 10, 0, 1, 3, 20, 5, 7, 8, 9, 30
    for (size_t i = 0; i < vector.size(); ++i) {
        std::cout << vector[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "vector address:        " << &vector[0] << std::endl;
    MyVector<int> copiedVector = vector;
    std::cout << "Copied vector address: " << &copiedVector[0] << std::endl;
    for (auto el : copiedVector) {
        std::cout << el << " ";
    }
    std::cout << std::endl;

    std::cout << "vector address:       " << &vector[0] << std::endl;
    MyVector<int> movedVector = std::move(vector);
    std::cout << "Moved vector address: " << &movedVector[0] << std::endl;
    for (auto el : movedVector) {
        std::cout << el << " ";
    }
    std::cout << std::endl;

    return 0;
}