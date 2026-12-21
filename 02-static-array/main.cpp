#include "StaticArray.h"
#include <iostream>
#include <stdexcept>

int main() {
    StaticArray<int, 5> arr;

    std::cout << "Empty: " << (arr.isEmpty() ? "true" : "false") << "\n";
    std::cout << "Full: " << (arr.isFull() ? "true" : "false") << "\n";
    std::cout << "Capacity: " << arr.getCapacity() << "\n";

    try {
        arr.popBack();
    } catch (const std::out_of_range& e) {
        std::cout << "Empty popBack exception: " << e.what() << "\n";
    }

    arr.pushBack(10);
    arr.pushBack(20);
    arr.pushBack(30);
    arr.pushBack(40);
    arr.pushBack(50);

    std::cout << "After pushBack: ";
    arr.print();
    std::cout << "\nSize: " << arr.getSize() << " | Full: " << (arr.isFull() ? "true" : "false") << "\n";

    try {
        arr.pushBack(60);
    } catch (const std::overflow_error& e) {
        std::cout << "Overflow exception: " << e.what() << "\n";
    }

    arr.popBack();
    arr.insertAt(0, 5);
    std::cout << "After popBack & insertAt(0, 5): ";
    arr.print();
    std::cout << "\n";

    arr.removeFrom(2);
    std::cout << "After removeFrom(2): ";
    arr.print();
    std::cout << "\n";

    arr.setData(1, 99);
    std::cout << "getData(1): " << arr.getData(1) << "\n";
    std::cout << "find(99): " << arr.find(99) << "\n";
    std::cout << "find(777): " << arr.find(777) << "\n";

    std::cout << "Final array: ";
    arr.print();
    std::cout << "\nSize: " << arr.getSize() << " | Empty: " << (arr.isEmpty() ? "true" : "false") << "\n";

    try {
        arr.getData(10);
    } catch (const std::out_of_range& e) {
        std::cout << "getData exception: " << e.what() << "\n";
    }

    return 0;
}