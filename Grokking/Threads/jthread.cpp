#include <iostream>
#include <thread>
#include <stdexcept>

void runInventorySync() {
    std::cout << "Inventory sync ran to completion" << std::endl;
}

int processOrders(bool invalidInput) {
    std::jthread syncJob(runInventorySync);

    if (invalidInput) {
        throw std::runtime_error("bad input");
    }
    return 0;
}

int main() {
    try {
        processOrders(true);
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }
    return 0;
}