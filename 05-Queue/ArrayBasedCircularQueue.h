#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename T>

class ArrayBasedCircularQueue {
   private:
    T* data_;
    size_t front_;
    size_t rear_;
    size_t size_;
    size_t capacity_;

    void resize(size_t NewCapacity) {
        T* newData = new T[NewCapacity];
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = data_[(front_ + i) % capacity_];
        }

        delete[] data_;
        data_ = newData;
        capacity_ = NewCapacity;
        front_ = 0;
        rear_ = size_;
    }

   public:
    explicit ArrayBasedCircularQueue(size_t defaultCapacity)
        : front_(0),
          rear_(0),
          size_(0),
          capacity_(defaultCapacity > 0 ? defaultCapacity : 1) {
        data_ = new T[capacity_];
    }

    ~ArrayBasedCircularQueue() { reset(); }

    void enqueue(const T& data) {
        if (isFull()) {
            resize(capacity_ * 2);
        }
        data_[rear_] = data;
        rear_ = (rear_ + 1) % capacity_;
        ++size_;
    }

    void dequeue() {
        if (isEmpty()) {
            throw std::underflow_error("dequeue: queue is empty");
        }
        data_[front_] = T{};
        front_ = (front_ + 1) % capacity_;
        --size_;
    }

    size_t findRole(const T& data) const {
        if (isEmpty()) {
            throw std::underflow_error("findRole: queue is empty");
        }
        size_t edx = front_;
        for (size_t i = 0; i < size_; ++i) {
            if (data_[edx] == data) {
                return i + 1;
            }
            edx = (edx + 1) % capacity_;
        }
        throw std::runtime_error("findRole: element not found");
    }

    const T& getAt(size_t role) const {
        if (isEmpty()) {
            throw std::underflow_error("getAt: queue is empty");
        }
        if (role == 0 || role > size_) {
            throw std::out_of_range("getAt: position out of range");
        }
        return data_[(front_ + role - 1) % capacity_];
    }

    T& getAt(size_t role) {
        if (isEmpty()) {
            throw std::underflow_error("getAt: queue is empty");
        }
        if (role == 0 || role > size_) {
            throw std::out_of_range("getAt: position out of range");
        }
        return data_[(front_ + role - 1) % capacity_];
    }

    const T& front() const {
        if (isEmpty()) {
            throw std::underflow_error("front: queue is empty");
        }
        return data_[front_];
    }

    T& front() {
        if (isEmpty()) {
            throw std::underflow_error("front: queue is empty");
        }
        return data_[front_];
    }

    const T& back() const {
        if (isEmpty()) {
            throw std::underflow_error("back: queue is empty");
        }
        return data_[(rear_ + capacity_ - 1) % capacity_];
    }

    T& back() {
        if (isEmpty()) {
            throw std::underflow_error("back: queue is empty");
        }
        return data_[(rear_ + capacity_ - 1) % capacity_];
    }

    bool isEmpty() const { return size_ == 0; }

    bool isFull() const { return size_ == capacity_; }

    size_t getSize() const { return size_; }

    void reset() {
        delete[] data_;
        data_ = nullptr;
        front_ = 0;
        rear_ = 0;
        size_ = 0;
        capacity_ = 0;
    }

    void clear(bool releaseMemory = true) {
        if (releaseMemory) {
            for (size_t i = 0; i < size_; ++i) {
                data_[(front_ + i) % capacity_] = T{};
            }
        }
        front_ = 0;
        rear_ = 0;
        size_ = 0;
    }

    void print() const {
        std::cout << "[";
        for (size_t i = 0; i < size_; ++i) {
            std::cout << data_[(front_ + i) % capacity_];
            if (i + 1 < size_) {
                std::cout << ", ";
            }
        }
        std::cout << "]";
    }
};