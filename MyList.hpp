#pragma once

#include <cstddef>
#include <stdexcept>

template <typename T>
class MyListNode {
public:
    T value;
    MyListNode* next;
    MyListNode* prev;
    MyListNode(const T& val, MyListNode* n = nullptr, MyListNode* p = nullptr) : value(val), next(n), prev(p) {}
};

template <typename T>
class MyList {
    MyListNode<T>* head;
    size_t list_size;
public:
    MyList() : head(nullptr), list_size(0) {};
    ~MyList() {
        while (head) {
            MyListNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void push_back(const T& value) {
        MyListNode<T>* newNode = new MyListNode<T>(value);
        if (!head) {
            head = newNode;
        } else {
            MyListNode<T>* current = head;
            while (current->next) {
                current = current->next;
            }
            current->next = newNode;
            newNode->prev = current;
        }
        list_size++;
    }

    void insert(size_t index, const T& value) {
        if (index > list_size) throw std::out_of_range("Index out of bounds");

        MyListNode<T>* newNode = new MyListNode<T>(value);
        if (index == 0) {
            newNode->next = head;
            if (head) {
                head->prev = newNode;
            }
            head = newNode;
        } else if (index == list_size) {
            MyListNode<T>* current = head;
            while (current->next) {
                current = current->next;
            }
            current->next = newNode;
            newNode->prev = current;
        } else {
            MyListNode<T>* current = head;
            for (size_t i = 0; i < index; i++) {
                current = current->next;
            }
            newNode->next = current;
            newNode->prev = current->prev;
            current->prev->next = newNode;
            current->prev = newNode;
        }
        list_size++;
    }

    void erase(size_t index) {
        if (index >= list_size) return;

        MyListNode<T>* nodeToDelete = head;
        for (size_t i = 0; i < index; i++) {
            nodeToDelete = nodeToDelete->next;
        }
        if (nodeToDelete->prev) {
            nodeToDelete->prev->next = nodeToDelete->next;
        } else {
            head = nodeToDelete->next;
        }
        if (nodeToDelete->next) {
            nodeToDelete->next->prev = nodeToDelete->prev;
        }
        delete nodeToDelete;
        list_size--;
    }

    size_t size() const {
        return list_size;
    }

    T& operator[](size_t index) {
        if (index >= list_size) throw std::out_of_range("Index out of bounds");

        MyListNode<T>* current = head;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
        return current->value;
    }
};