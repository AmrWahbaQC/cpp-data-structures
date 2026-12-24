#include <iostream>
#include <stdexcept>
#include <string>
#include "DynamicArray.h"

int main() {
    std::cout << "=== DynamicArray<int> ===\n";
    DynamicArray<int> arr(2);

    std::cout << "isEmpty: " << std::boolalpha << arr.isEmpty() << "\n";
    std::cout << "size: " << arr.getSize() << ", capacity: " << arr.getCapacity() << "\n";

    arr.pushBack(10);
    arr.pushBack(20);
    arr.pushBack(30);
    std::cout << "After pushBack (resized): ";
    arr.print();
    std::cout << " | size: " << arr.getSize() << ", capacity: " << arr.getCapacity() << "\n";

    arr.insertAt(1, 15);
    std::cout << "After insertAt(1, 15): ";
    arr.print();
    std::cout << "\n";

    arr.setData(2, 25);
    std::cout << "After setData(2, 25): ";
    arr.print();
    std::cout << " | getData(2): " << arr.getData(2) << "\n";

    std::cout << "find(25): " << arr.find(25) << "\n";
    std::cout << "find(99): " << arr.find(99) << "\n";

    arr.removeFrom(1);
    std::cout << "After removeFrom(1): ";
    arr.print();
    std::cout << "\n";

    arr.popBack();
    std::cout << "After popBack(): ";
    arr.print();
    std::cout << "\n";

    try {
        arr.getData(10);
    } catch (const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << "\n";
    }

    std::cout << "\n=== DynamicArray<std::string> ===\n";
    DynamicArray<std::string> names(2);
    names.pushBack("Ali");
    names.pushBack("Omar");
    names.pushBack("Sara");
    names.insertAt(1, "Mona");
    names.print();
    std::cout << " | size: " << names.getSize() << ", capacity: " << names.getCapacity() << "\n";

    std::cout << "find(Omar): " << names.find("Omar") << "\n";
    names.removeFrom(2);
    names.print();
    std::cout << "\n";

    return 0;
}