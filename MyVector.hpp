#pragma once

template <typename T>
class MyVector {
public:
    class Iterator {
        T* current;

    public:
        Iterator(T* ptr) : current(ptr) {}  

        T& operator*() const {
            return *current;
        }

        Iterator& operator++() {
            ++current;
            return *this;
        }

        Iterator& operator--() {
            --current;
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }
    };

    MyVector() : data(new T[capacity]), capacity(1), vector_size(0) {}

    MyVector(const MyVector& other) 
        : data(new T[capacity]), capacity(other.capacity), vector_size(other.vector_size) {
        for (size_t i = 0; i < vector_size; ++i) {
            data[i] = other.data[i];
        }
    }

    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            vector_size = other.vector_size;
            data = new T[capacity];
            for (size_t i = 0; i < vector_size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    MyVector(MyVector&& other) noexcept
        : data(other.data), capacity(other.capacity), vector_size(other.vector_size) {
        other.data = nullptr;
        other.vector_size = 0;
        other.capacity = 0;
    }

    MyVector& operator=(MyVector&& other) noexcept {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            vector_size = other.vector_size;
            data = other.data;

            other.data = nullptr;
            other.vector_size = 0;
            other.capacity = 0;
        }
        return *this;
    }

    ~MyVector() { delete[] data; }

    Iterator begin() const {
        return Iterator(data);
    }

    Iterator end() const {
        return Iterator(data + vector_size);
    }

    void push_back(const T& value) {
        if (vector_size == capacity) {
            resize(capacity * 2);
        }
        data[vector_size++] = value;
    }

    void insert(size_t index, const T& value) {
        if (index > vector_size) throw std::out_of_range("Index out of bounds");
        if (vector_size == capacity) {
            resize(capacity * 2);
        }
        for (size_t i = vector_size; i > index; --i) {
            data[i] = data[i - 1];
        }
        data[index] = value;
        ++vector_size;
    }

    void erase(size_t index) {
        if (index >= vector_size) throw std::out_of_range("Index out of bounds");
        for (size_t i = index; i < vector_size - 1; ++i) {
            data[i] = data[i + 1];
        }
        --vector_size;
    }

    size_t size() const { return vector_size; }

    T& operator[](size_t index) {
        if (index >= vector_size) throw std::out_of_range("Index out of bounds");
        return data[index];
    }

private:
    void resize(size_t new_capacity) {
        T* newData = new T[new_capacity];

        for (size_t i = 0; i < vector_size; ++i) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = new_capacity;
    }
    
    size_t capacity;
    size_t vector_size;
    T* data;
};