#include "DynamicArray.h"
#include <iostream>
#include <stdexcept>

int main() {
    DynamicArray arr(4);

    std::cout << "Empty: " << (arr.isEmpty() ? "true" : "false") << "\n";

    for (int i = 1; i <= 10; ++i) {
        arr.pushBack(i * 10);
    }

    std::cout << "After pushBack (1..10): ";
    arr.print();
    std::cout << "\nSize: " << arr.getSize() << " | Capacity: " << arr.getCapacity() << "\n";

    arr.insertAt(0, 5);
    arr.insertAt(5, 45);
    arr.insertAt(arr.getSize(), 110);
    std::cout << "After insertAt: ";
    arr.print();
    std::cout << "\n";

    arr.removeFrom(5);
    arr.removeFrom(0);
    arr.popBack();
    std::cout << "After removeFrom & popBack: ";
    arr.print();
    std::cout << "\n";

    arr.setData(2, 999);
    std::cout << "getData(2): " << arr.getData(2) << "\n";
    std::cout << "find(999): " << arr.find(999) << "\n";
    std::cout << "find(1234): " << arr.find(1234) << "\n";

    std::cout << "After setData: ";
    arr.print();
    std::cout << "\n";

    try {
        arr.getData(100);
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception: " << e.what() << "\n";
    }

    return 0;
}