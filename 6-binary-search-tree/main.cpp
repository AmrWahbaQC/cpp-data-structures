#include <iostream>
#include <string>
#include "BinarySearchTree.h"

int main() {
    // 1) Counted BST
    std::cout << "=== Counted BST (int) ===\n";
    BinarySearchTree<int, true> countedTree;

    countedTree.insert(10);
    countedTree.insert(5);
    countedTree.insert(15);
    countedTree.insert(10);
    countedTree.insert(10);
    countedTree.insert(5);

    std::cout << "Size (unique nodes): " << countedTree.getSize() << "\n";
    std::cout << "Count of 10: " << countedTree.nodeCount(10) << "\n"; // 3
    std::cout << "Count of 5: " << countedTree.nodeCount(5) << "\n";   // 2
    std::cout << "Count of 99: " << countedTree.nodeCount(99) << "\n"; // 0

    std::cout << "Inorder (right -> root -> left): ";
    countedTree.printInorder();
    std::cout << "Levelorder: ";
    countedTree.printLevelorder();

    countedTree.remove(10);
    std::cout << "After remove(10), count of 10: " << countedTree.nodeCount(10) << "\n"; // 2
    std::cout << "Size still: " << countedTree.getSize() << "\n"; // 3

    // 2) Unique BST
    std::cout << "\n=== Unique BST (std::string) ===\n";
    BinarySearchTree<std::string> uniqueTree;

    uniqueTree.insert("banana");
    uniqueTree.insert("apple");
    uniqueTree.insert("cherry");
    uniqueTree.insert("apple");
    uniqueTree.insert("banana");

    std::cout << "Size: " << uniqueTree.getSize() << "\n";
    std::cout << "Search 'apple': " << (uniqueTree.search("apple") ? "Found" : "Not found") << "\n";
    std::cout << "Count of 'apple': " << uniqueTree.nodeCount("apple") << "\n";

    std::cout << "Inorder: ";
    uniqueTree.printInorder();
    std::cout << "Preorder: ";
    uniqueTree.printPreorder();
    std::cout << "Postorder: ";
    uniqueTree.printPostorder();
    std::cout << "Levelorder: ";
    uniqueTree.printLevelorder();

    uniqueTree.remove("banana");
    std::cout << "After remove('banana'), Inorder: ";
    uniqueTree.printInorder();

    return 0;
}