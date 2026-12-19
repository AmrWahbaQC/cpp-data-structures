#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>

//Constructor
DynamicArray::DynamicArray(size_t defaultCapacity)
    : size_(0), capacity_(defaultCapacity > 0 ? defaultCapacity : 1) {
    data_ = new int[capacity_];
}
//Deconstructor
DynamicArray::~DynamicArray() {
    delete[] data_;
    data_ = nullptr;
}

//Main functions
void DynamicArray::pushBack(int value) {
    if (capacity_ == size_) {
        size_t newCapacity = (capacity_ == 0) ? capacity_ = 1 : capacity_ * 2;
        resize(newCapacity);
    }
    data_[size_] = value;
    ++size_;
}

void DynamicArray::popBack() {
    if (size_ == 0) {
        throw std::out_of_range("Cannot popBack from an empty DynamicArray.");
    }
    --size_;
}

void DynamicArray::insertAt(size_t index, int data) {
    if (index > size_) {
        throw std::out_of_range("Index out of range for insertAt.");
    }
    if (capacity_ == size_) {
        size_t newCapacity = (capacity_ == 0) ? capacity_ = 1 : capacity_ * 2;
        resize(newCapacity);
    }

    for (size_t i = size_; i > index; --i) {
        data_[i] = data_[i - 1];
    }
    data_[index] = data;
    size_++;
}

void DynamicArray::removeFrom(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range for removeAt.");
    }

    for (size_t i = index; i < size_ - 1; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

int DynamicArray::getData(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range for getData.");
    }
    return data_[index];
}

void DynamicArray::setData(size_t index, int data) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range for setData.");
    }
    data_[index] = data;
}

//Seach
int DynamicArray::find(int data) const {
    for (size_t i = 0; i < size_; ++i) {
        if (data_[i] == data) {
            return static_cast<int>(i);
        }
    }
    return -1;

}
// Getters
size_t DynamicArray::getSize() const {
    return size_;
}

size_t DynamicArray::getCapacity() const {
    return capacity_;
}

bool DynamicArray::isEmpty() const {
    return size_ == 0;
}
void DynamicArray::print() const {
    std::cout << "[";
    for (size_t i = 0; i < size_; ++i) {
        std::cout << data_[i];
        if (i < size_ - 1) {
            std::cout << ",";
        }
    }
    std::cout << "]";
}