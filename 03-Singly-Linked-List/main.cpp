#include <iostream>
#include <stdexcept>
#include <string>
#include "SinglyLinkedList.h"

int main() {
    SinglyLinkedList<std::string> cart;

    std::cout << "=== 1. Initial State ===\n";
    std::cout << "isEmpty: " << std::boolalpha << cart.isEmpty() << "\n";
    cart.print();

    std::cout << "\n=== 2. Insertion ===\n";
    cart.pushBack("Milk");
    cart.pushFront("Bread");
    cart.pushBack("Eggs");
    cart.pushBack("Milk");
    cart.insertAt(2, "Cheese");
    cart.print();
    std::cout << "getSize: " << cart.getSize() << "\n";

    std::cout << "\n=== 3. Search & Replace ===\n";
    std::cout << "contains(Milk): " << cart.contains("Milk") << "\n";
    std::cout << "contains(Coffee): " << cart.contains("Coffee") << "\n";

    cart.replaceData("Cheese", "Butter");
    cart.print();

    size_t count = cart.replaceAll("Milk", "Juice");
    std::cout << "replaceAll count: " << count << "\n";
    cart.print();

    std::cout << "\n=== 4. Deletion ===\n";
    cart.removeByData("Eggs");
    cart.popFront();
    cart.popBack();
    cart.print();
    std::cout << "getSize: " << cart.getSize() << "\n";

    std::cout << "\n=== 5. Clear ===\n";
    cart.clear();
    cart.print();
    std::cout << "isEmpty: " << cart.isEmpty() << "\n";

    std::cout << "\n=== 6. Exception ===\n";
    try {
        cart.removeByData("Tea");
    } catch (const std::exception& e) {
        std::cout << "Caught exception: " << e.what() << "\n";
    }

    return 0;
}