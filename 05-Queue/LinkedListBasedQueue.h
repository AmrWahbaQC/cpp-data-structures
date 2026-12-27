#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename T>

class LinkedListBasedQueue {
   private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& value)
            : data(value), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    size_t size_;

   public:
    LinkedListBasedQueue()
        : head_(nullptr), tail_(nullptr), size_(0) {}
    ~LinkedListBasedQueue() { clear(); }

    void enqueue(const T& data) {
        Node* newNode = new Node(data);
        if (size_ == 0) {
            head_ = newNode;
            tail_ = newNode;
        } else {
            tail_->next = newNode;
            tail_ = tail_->next;
        }
        ++size_;
    }

    void dequeue() {
        if (size_ == 0) {
            throw std::underflow_error("dequeue: queue is empty");
        } else {
            Node* nodeToDelete = head_;
            head_ = head_->next;
            if (head_ == nullptr) {
                tail_ = nullptr;
            }
            delete nodeToDelete;
            --size_;
        }
    }

    size_t findPosition(const T& data) const {
        if (head_ == nullptr) {
            throw std::underflow_error("findPosition: queue is empty");
        }
        Node* temp = head_;
        size_t role = 1;
        while (temp != nullptr) {
            if (temp->data == data) {
                return role;
            }
            temp = temp->next;
            ++role;
        }
        throw std::runtime_error("findPosition: element not found");
    }

    T& getAt(size_t role) {
        if (head_ == nullptr) {
            throw std::underflow_error("getAt: queue is empty");
        }
        if (role == 0 || role > size_) {
            throw std::out_of_range("getAt: position out of range");
        }
        Node* temp = head_;
        for (size_t i = 1; i < role; ++i) {
            temp = temp->next;
        }
        return temp->data;
    }

    const T& getAt(size_t role) const {
        if (head_ == nullptr) {
            throw std::underflow_error("getAt: queue is empty");
        }
        if (role == 0 || role > size_) {
            throw std::out_of_range("getAt: position out of range");
        }
        Node* temp = head_;
        for (size_t i = 1; i < role; ++i) {
            temp = temp->next;
        }
        return temp->data;
    }

    const T& front() const {
        if (head_ == nullptr) {
            throw std::underflow_error("front: queue is empty");
        }
        return head_->data;
    }

    T& front() {
        if (head_ == nullptr) {
            throw std::underflow_error("front: queue is empty");
        }
        return head_->data;
    }

    const T& back() const {
        if (tail_ == nullptr) {
            throw std::underflow_error("back: queue is empty");
        }
        return tail_->data;
    }

    T& back() {
        if (tail_ == nullptr) {
            throw std::underflow_error("back: queue is empty");
        }
        return tail_->data;
    }

    bool isEmpty() const { return head_ == nullptr; }

    size_t getSize() const { return size_; }

    void clear() {
        while (head_ != nullptr) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    void print() const {
        std::cout << "[";
        Node* temp = head_;
        while (temp != nullptr) {
            std::cout << temp->data;
            if (temp->next != nullptr) {
                std::cout << ", ";
            }
            temp = temp->next;
        }
        std::cout << "]";
    }
};