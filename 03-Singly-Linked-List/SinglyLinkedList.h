#pragma once
#include <cstddef>
#include <iostream>
#include <stdexcept>

template <typename T>
class SinglyLinkedList
{
private:
    struct Node
    {
        T data_;
        Node *next;

        Node(const T &data) : data_(data), next(nullptr) {}
    };

    Node *head_;
    size_t size_;

    Node *findNode(const T &data) const
    {
        Node *temp = head_;
        while (temp != nullptr)
        {
            if (temp->data_ == data)
            {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }

public:
    SinglyLinkedList() : head_(nullptr), size_(0) {}
    ~SinglyLinkedList()
    {
        clear();
    }

    SinglyLinkedList(const SinglyLinkedList &other) : head_(nullptr), size_(0)
    {
        Node *temp = other.head_;
        while (temp != nullptr)
        {
            pushBack(temp->data_);
            temp = temp->next;
        }
    }

    SinglyLinkedList &operator=(const SinglyLinkedList &other)
    {
        if (this == &other)
        {
            return *this;
        }
        clear();
        Node *temp = other.head_;
        while (temp != nullptr)
        {
            pushBack(temp->data_);
            temp = temp->next;
        }
        return *this;
    }

    SinglyLinkedList(SinglyLinkedList &&other) noexcept
        : head_(other.head_), size_(other.size_)
    {
        other.head_ = nullptr;
        other.size_ = 0;
    }

    SinglyLinkedList &operator=(SinglyLinkedList &&other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }
        clear();
        head_ = other.head_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    void pushFront(const T &data)
    {
        Node *newNode = new Node(data);
        newNode->next = head_;
        head_ = newNode;
        ++size_;
    }

    void pushBack(const T &data)
    {
        Node *newNode = new Node(data);
        if (head_ == nullptr)
        {
            head_ = newNode;
        }
        else
        {
            Node *temp = head_;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        size_++;
    }

    void insertAt(size_t index, const T &data)
    {
        if (index > size_)
        {
            throw std::out_of_range("insertAt: index out of range");
        }
        if (index == 0)
        {
            pushFront(data);
            return;
        }
        Node *temp = head_;
        for (size_t i = 0; i < index - 1; ++i)
        {
            temp = temp->next;
        }
        Node *newNode = new Node(data);
        newNode->next = temp->next;
        temp->next = newNode;
        ++size_;
    }

    void insertAfter(Node *place, const T &data)
    {
        if (place == nullptr)
        {
            throw std::invalid_argument("insertAfter: target node pointer cannot be null");
        }
        Node *newNode = new Node(data);
        newNode->next = place->next;
        place->next = newNode;
        ++size_;
    }

    void popFront()
    {
        if (head_ == nullptr)
        {
            throw std::underflow_error("popFront: cannot pop from an empty list");
        }
        Node *temp = head_;
        head_ = head_->next;
        delete temp;
        --size_;
    }

    void popBack()
    {
        if (head_ == nullptr)
        {
            throw std::underflow_error("popBack: cannot pop from an empty list");
        }
        else if (head_->next == nullptr)
        {
            delete head_;
            head_ = nullptr;
            --size_;
            return;
        }
        Node *temp = head_;
        while (temp->next->next != nullptr)
        {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = nullptr;
        --size_;
    }

    void replaceData(const T &targetData, const T &newData)
    {
        Node *targetNode = findNode(targetData);
        if (targetNode == nullptr)
        {
            throw std::invalid_argument("replaceData: target data not found in the list");
        }
        targetNode->data_ = newData;
    }

    size_t replaceAll(const T &targetData, const T &newData)
    {
        Node *temp = head_;
        size_t replaces = 0;
        while (temp != nullptr)
        {
            if (temp->data_ == targetData)
            {
                temp->data_ = newData;
                ++replaces;
            }
            temp = temp->next;
        }
        if (replaces == 0)
        {
            throw std::invalid_argument("replaceAll: target data not found in the list");
        }
        return replaces;
    }

    bool contains(const T &data) const
    {
        return findNode(data) != nullptr;
    }

    void print() const
    {
        std::cout << "[";
        Node *temp = head_;
        while (temp != nullptr)
        {
            std::cout << temp->data_;
            if (temp->next != nullptr) {
                std::cout << ", ";
            }
            temp = temp->next;
        }
        std::cout << "]\n";
    }
    void removeByData(const T &data)
    {
        if (head_ == nullptr)
        {
            throw std::underflow_error("removeByData: cannot remove from an empty list");
        }
        else if (head_->data_ == data)
        {
            popFront();
            return;
        }
        Node *temp = head_;
        while (temp->next != nullptr && temp->next->data_ != data)
        {
            temp = temp->next;
        }
        if (temp->next == nullptr)
        {
            throw std::invalid_argument("removeByData: target data not found in the list");
        }
        Node *nodeToDelete = temp->next;
        temp->next = nodeToDelete->next;
        delete nodeToDelete;
        --size_;
    }

    bool isEmpty() const {
        return head_ == nullptr;
    }

    size_t getSize() const {
        return size_;
    }

    void clear() {
        while (head_ != nullptr)
        {
            Node *temp = head_;
            head_ = head_->next;
            delete temp;
        }
        size_ = 0;
    }
};