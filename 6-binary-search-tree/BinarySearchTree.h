#pragma once
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include "../05-Queue/ArrayBasedCircularQueue.h"

template <typename T, bool TrackCount = false>

class BinarySearchTree {
   private:
    struct CountNode {
        T data;
        CountNode* right;
        CountNode* left;
        explicit CountNode(const T& value)
            : data(value), right(nullptr), left(nullptr) {}
    };

    struct UniqueNode {
        T data;
        size_t count;
        UniqueNode* right;
        UniqueNode* left;

        explicit UniqueNode(const T& value)
            : data(value), count(1), right(nullptr), left(nullptr) {}
    };

    using Node = std::conditional_t<TrackCount, UniqueNode, CountNode>;

    Node* root_;
    size_t size_;

    // Recursive Helpers
    void insert(Node*& node, const T& data) {
        if (node == nullptr) {
            Node* newNode = new Node(data);
            node = newNode;
            ++size_;
            return;
        }
        if (node->data == data) {
            if constexpr (TrackCount) {
                ++node->count;
            }
            return;
        } else if (data < node->data)
            insert(node->right, data);
        else if (data > node->data)
            insert(node->left, data);
    }

    const Node* search(const Node* node, const T& data) const {
        if (node == nullptr) {
            return nullptr;
        } else if (data == node->data) {
            return node;
        } else if (data < node->data) {
            return search(node->right, data);
        }
        return search(node->left, data);
    }

    void remove(Node*& node, const T& data) {
        if (node == nullptr) {
            return;
        }
        if (node->data > data) {
            remove(node->right, data);
        } else if (node->data < data) {
            remove(node->left, data);
        } else {
            if constexpr (TrackCount) {
                if (node->count > 1) {
                    --node->count;
                    return;
                }
            }

            if (node->right == nullptr && node->left == nullptr) {
                delete node;
                node = nullptr;
                --size_;
            } else if (node->right != nullptr && node->left == nullptr) {
                Node* temp = node;
                node = node->right;
                delete temp;
                --size_;
            } else if (node->right == nullptr && node->left != nullptr) {
                Node* temp = node;
                node = node->left;
                delete temp;
                --size_;
            } else {
                const Node* predecessor = findMax(node->right);
                node->data = predecessor->data;
                if constexpr (TrackCount) {
                    node->count = predecessor->count;
                    const_cast<Node*>(predecessor)->count = 1;
                }
                remove(node->right, predecessor->data);
            }
        }
    }

    const Node* findMax(const Node* node) const {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    void clear(Node*& node) {
        if (node == nullptr) {
            return;
        }
        clear(node->right);
        clear(node->left);
        delete node;
        node = nullptr;
    }

    // Traversals
    void levelorder(const Node* node) const { /*from right to left*/
        if (node == nullptr) {
            std::cout << "[]\n";
            return;
        }
        std::cout << "[";
        ArrayBasedCircularQueue<const Node*> levelQueue((size_ / 2) + 1);
        levelQueue.enqueue(node);
        while (!levelQueue.isEmpty()) {
            const Node* temp = levelQueue.front();
            levelQueue.dequeue();
            std::cout << temp->data;
            if (temp->right != nullptr) {
                levelQueue.enqueue(temp->right);
            }
            if (temp->left != nullptr) {
                levelQueue.enqueue(temp->left);
            }
            if (!levelQueue.isEmpty()) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }

    void inorder(const Node* node, bool& first) const { /*right root left*/
        if (node == nullptr) {
            return;
        }
        inorder(node->right, first);
        if (!first) std::cout << ", ";
        std::cout << node->data;
        first = false;
        inorder(node->left, first);
    }

    void preorder(const Node* node, bool& first) const { /*root right left*/
        if (node == nullptr) {
            return;
        }
        if (!first) std::cout << ", ";
        std::cout << node->data;
        first = false;
        preorder(node->right, first);
        preorder(node->left, first);
    }

    void postorder(const Node* node, bool& first) const { /*right left root*/
        if (node == nullptr) {
            return;
        }
        postorder(node->right, first);
        postorder(node->left, first);
        if (!first) std::cout << ", ";
        std::cout << node->data;
        first = false;
    }

    // Properties
    ptrdiff_t height(const Node* node) const {
        if (node == nullptr) {
            return -1;
        }
        return 1 + std::max(height(node->right), height(node->left));
    }

    size_t countLeaves(const Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        if (node->right == nullptr && node->left == nullptr) return 1;
        return countLeaves(node->right) + countLeaves(node->left);
    }

    size_t nodeCount(const Node* node, const T& data) const {
        const Node* targetNode = search(node, data);
        if (targetNode == nullptr) {
            return 0;
        }
        if constexpr (TrackCount) {
            return targetNode->count;
        } else
            return 1;
    }

   public:
    BinarySearchTree()
        : root_(nullptr), size_(0) {}
    ~BinarySearchTree() { clear(); }

    void insert(const T& data) { insert(root_, data); }
    bool search(const T& data) const { return search(root_, data) != nullptr; }
    void remove(const T& data) { remove(root_, data); }
    void clear() {
        clear(root_);
        size_ = 0;
    }

    void printLevelorder() const { levelorder(root_); }
    void printInorder() const {
        std::cout << "[";
        bool first = true;
        inorder(root_, first);
        std::cout << "]\n";
    }
    void printPreorder() const {
        std::cout << "[";
        bool first = true;
        preorder(root_, first);
        std::cout << "]\n";
    }
    void printPostorder() const {
        std::cout << "[";
        bool first = true;
        postorder(root_, first);
        std::cout << "]\n";
    }

    bool isEmpty() const { return root_ == nullptr; }
    size_t getSize() const { return size_; }
    size_t nodeCount(const T& data) const { return nodeCount(root_, data); }
    ptrdiff_t getHeight() const { return height(root_); }
    size_t getLeafCount() const { return countLeaves(root_); }
};