#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>
template <typename T, size_t Capacity>
class StaticArray {
private:
    T data_[Capacity];
    size_t size_;
public:
    StaticArray() : size_(0) {}

    void pushBack(const T& data) {
        if (size_ == Capacity) {
            throw std::overflow_error("StaticArray is full.");
        }
        data_[size_] = data;
        ++size_;
    }

    void popBack() {
        if (size_ == 0) {
            throw std::out_of_range("Cannot popBack from an empty StaticArray.");
        }
        --size_;
    }

    void insertAt(size_t index, const T& data) {
        if (index > size_) {
            throw std::out_of_range("Index out of range for insertAt.");
        }
        if (size_ == Capacity) {
            throw std::overflow_error("StaticArray is full.");       
        }

        for (size_t i = size_; i > index; --i) {
            data_[i] = data_[i - 1];
        }
        data_[index] = data;
        ++size_;
    }

    void removeFrom(size_t index){
        if (index >= size_) {
            throw std::out_of_range("Index out of range for removeFrom.");
        }
        for (size_t i = index; i < size_ - 1; ++i) {
            data_[i] = data_[i+1];
        }
        --size_;
    }

    T getData(size_t index) const {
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

    int find(const T& data) const {
        for (size_t i = 0; i < size_; ++i) {
            if (data_[i] == data) {
                return i;
            }
        }
        return -1;
    }

    size_t getSize() const {
        return size_;
    }

    size_t getCapacity() const {
        return Capacity;
    }

    bool isEmpty() const {
        return size_ == 0;
    }

    bool isFull() const {
        return size_ == Capacity;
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