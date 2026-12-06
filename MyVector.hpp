#pragma once

template <typename T>
class MyVector {
public:
    MyVector() : capacity(1), vector_size(0), data(new T[capacity]) {}
    ~MyVector() { delete[] data; }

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