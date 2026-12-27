#include <iostream>
#include <stdexcept>
#include <string>

#include "ArrayBasedCircularQueue.h"
#include "LinkedListBasedQueue.h"

int main() {
    std::cout << "========================================\n";
    std::cout << "  1. LinkedListBasedQueue<int> Tests\n";
    std::cout << "========================================\n";
    LinkedListBasedQueue<int> llq;
    std::cout << std::boolalpha;
    std::cout << "isEmpty: " << llq.isEmpty() << "\n";

    llq.enqueue(10);
    llq.enqueue(20);
    llq.enqueue(30);
    llq.enqueue(40);
    std::cout << "Queue: ";
    llq.print();
    std::cout << "\nSize: " << llq.getSize() << ", Front: " << llq.front()
              << ", Back: " << llq.back() << "\n";

    std::cout << "Position of 30: " << llq.findPosition(30) << "\n";
    std::cout << "Element at role 2: " << llq.getAt(2) << "\n";
    llq.getAt(2) = 200;
    std::cout << "After modifying role 2 -> ";
    llq.print();
    std::cout << "\n";

    llq.dequeue();
    std::cout << "After 1 dequeue -> ";
    llq.print();
    std::cout << " (Front: " << llq.front() << ", Size: " << llq.getSize()
              << ")\n";

    llq.clear();
    std::cout << "After clear -> isEmpty: " << llq.isEmpty()
              << ", Size: " << llq.getSize() << "\n";

    llq.enqueue(99);
    std::cout << "After re-enqueue -> ";
    llq.print();
    std::cout << " (Front: " << llq.front() << ", Back: " << llq.back() << ")\n";

    std::cout << "\n--- LinkedListBasedQueue Exceptions ---\n";
    try {
        llq.getAt(0);
    } catch (const std::exception& e) {
        std::cout << "getAt(0): " << e.what() << "\n";
    }
    try {
        llq.findPosition(500);
    } catch (const std::exception& e) {
        std::cout << "findPosition(500): " << e.what() << "\n";
    }
    llq.clear();
    try {
        llq.dequeue();
    } catch (const std::exception& e) {
        std::cout << "dequeue on empty: " << e.what() << "\n";
    }

    std::cout << "\n=== LinkedListBasedQueue<std::string> ===\n";
    LinkedListBasedQueue<std::string> llNames;
    llNames.enqueue("First");
    llNames.enqueue("Second");
    llNames.enqueue("Third");
    llNames.print();
    std::cout << "\nPosition of 'Second': " << llNames.findPosition("Second")
              << "\n";

    std::cout << "\n========================================\n";
    std::cout << "  2. ArrayBasedCircularQueue<int> Tests\n";
    std::cout << "========================================\n";
    ArrayBasedCircularQueue<int> arq(4);
    std::cout << "isEmpty: " << arq.isEmpty() << "\n";

    arq.enqueue(10);
    arq.enqueue(20);
    arq.enqueue(30);
    arq.enqueue(40);
    std::cout << "Full queue: ";
    arq.print();
    std::cout << " (Size: " << arq.getSize() << ", Front: " << arq.front()
              << ", Back: " << arq.back() << ")\n";

    arq.dequeue();
    arq.dequeue();
    arq.enqueue(50);
    arq.enqueue(60);
    std::cout << "After wrap-around: ";
    arq.print();
    std::cout << " (Front: " << arq.front() << ", Back: " << arq.back() << ")\n";

    arq.enqueue(70);
    std::cout << "After resize (enqueue 70): ";
    arq.print();
    std::cout << " (Size: " << arq.getSize() << ", Front: " << arq.front()
              << ", Back: " << arq.back() << ")\n";

    std::cout << "Role of 50: " << arq.findRole(50) << "\n";
    std::cout << "Element at role 3: " << arq.getAt(3) << "\n";
    arq.getAt(3) = 500;
    std::cout << "After modifying role 3 -> ";
    arq.print();
    std::cout << "\n";

    arq.clear(false);
    std::cout << "After clear(false) -> isEmpty: " << arq.isEmpty()
              << ", Size: " << arq.getSize() << "\n";
    arq.enqueue(99);
    std::cout << "After re-enqueue -> ";
    arq.print();
    std::cout << " (Front: " << arq.front() << ", Back: " << arq.back() << ")\n";

    std::cout << "\n--- ArrayBasedCircularQueue Exceptions ---\n";
    try {
        arq.getAt(0);
    } catch (const std::exception& e) {
        std::cout << "getAt(0): " << e.what() << "\n";
    }
    try {
        arq.findRole(999);
    } catch (const std::exception& e) {
        std::cout << "findRole(999): " << e.what() << "\n";
    }
    arq.clear();
    try {
        arq.dequeue();
    } catch (const std::exception& e) {
        std::cout << "dequeue on empty: " << e.what() << "\n";
    }

    std::cout << "\n=== ArrayBasedCircularQueue<std::string> ===\n";
    ArrayBasedCircularQueue<std::string> arNames(2);
    arNames.enqueue("First");
    arNames.enqueue("Second");
    arNames.enqueue("Third");  // triggers resize
    arNames.print();
    std::cout << "\nRole of 'Second': " << arNames.findRole("Second") << "\n";
    arNames.clear();  // releaseMemory = true

    return 0;
}