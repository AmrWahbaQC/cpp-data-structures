#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename T>
class DynamicArray {
private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void resize(size_t newCapacity) {
        if (newCapacity < size_) {
            newCapacity = size_;
        }

        T* newData = new T[newCapacity];
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }

        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    explicit DynamicArray(size_t defaultCapacity = 4)
        : size_(0), capacity_(defaultCapacity > 0 ? defaultCapacity : 1) {
        data_ = new T[capacity_];
    }

    ~DynamicArray() {
        delete[] data_;
        data_ = nullptr;
    }

    void pushBack(const T& value) {
        if (capacity_ == size_) {
            size_t newCapacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            resize(newCapacity);
        }
        data_[size_] = value;
        ++size_;
    }

    void popBack() {
        if (size_ == 0) {
            throw std::out_of_range("Cannot popBack from an empty DynamicArray.");
        }
        --size_;
    }

    void insertAt(size_t index, const T& data) {
        if (index > size_) {
            throw std::out_of_range("Index out of range for insertAt.");
        }
        if (capacity_ == size_) {
            size_t newCapacity = (capacity_ == 0) ? 1 : capacity_ * 2;
            resize(newCapacity);
        }

        for (size_t i = size_; i > index; --i) {
            data_[i] = data_[i - 1];
        }
        data_[index] = data;
        ++size_;
    }

    void removeFrom(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range for removeFrom.");
        }

        for (size_t i = index; i < size_ - 1; ++i) {
            data_[i] = data_[i + 1];
        }
        --size_;
    }

    const T& getData(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range for getData.");
        }
        return data_[index];
    }

    void setData(size_t index, const T& data) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range for setData.");
        }
        data_[index] = data;
    }

    int find(const T& value) const {
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] == value) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    size_t getSize() const {
        return size_;
    }

    size_t getCapacity() const {
        return capacity_;
    }

    bool isEmpty() const {
        return size_ == 0;
    }

    void print() const {
        std::cout << "[";
        for (size_t i = 0; i < size_; ++i) {
            std::cout << data_[i];
            if (i < size_ - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "]";
    }
};