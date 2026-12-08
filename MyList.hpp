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
    MyListNode<T>* tail;
    size_t list_size;
public:
    class Iterator {
        MyListNode<T>* current;

    public:
        Iterator(MyListNode<T>* node) : current(node) {}

        T& operator*() const {
            return current->value;
        }

        Iterator& operator++() {
            current = current->next;
            return *this;
        }

        Iterator& operator--() {
            current = current->prev;
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }
    };

    MyList() : head(nullptr), tail(nullptr), list_size(0) {};

    MyList(const MyList& other) : head(nullptr), tail(nullptr), list_size(0) {
        MyListNode<T>* current = other.head;
        while (current) {
            push_back(current->value);
            current = current->next;
        }
    }

    MyList& operator=(const MyList& other) {
        if (this != &other) {
            while (head) {
                MyListNode<T>* temp = head;
                head = head->next;
                delete temp;
            }
            list_size = 0;
            MyListNode<T>* current = other.head;
            while (current) {
                push_back(current->value);
                current = current->next;
            }
        }
        return *this;
    }

    MyList(MyList&& other) noexcept 
        : head(other.head), tail(other.tail), list_size(other.list_size) {
        other.head = nullptr;
        other.tail = nullptr;
        other.list_size = 0;
    }

    MyList& operator=(MyList&& other) noexcept {
        if (this != &other) {
            while (head) {
                MyListNode<T>* temp = head;
                head = head->next;
                delete temp;
            }
            head = other.head;
            tail = other.tail;
            list_size = other.list_size;

            other.head = nullptr;
            other.tail = nullptr;
            other.list_size = 0;
        }
        return *this;
    }

    ~MyList() {
        while (head) {
            MyListNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    Iterator begin() const {
        return Iterator(head);
    }

    Iterator end() const {
        return Iterator(tail);
    }

    void push_back(const T& value) {
        MyListNode<T>* newNode = new MyListNode<T>(value);
        if (!head) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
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
            } else {
                tail = newNode;
            }
            head = newNode;
        } else if (index == list_size) {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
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
        } else {
            tail = nodeToDelete->prev;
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