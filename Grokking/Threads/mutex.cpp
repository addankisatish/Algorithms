#include <iostream>
#include <mutex>
#include <thread>
#include <stdexcept>

int stock = 100;
std::mutex stockMutex;

void buy(int quantity) {
    std::lock_guard<std::mutex> lock(stockMutex);
    if (stock < quantity) {
        throw std::runtime_error("Out of stock");
    }
    stock -= quantity;
    // lock_guard's destructor unlocks here, even if we threw
}

int main() {
    try {
        std::thread t1(buy, 30);
        std::thread t2(buy, 200);  // will throw
        t1.join();
        t2.join();
    } catch (...) {
        std::cout << "An order failed, but the mutex is still safe." << std::endl;
    }
    std::cout << "Final stock: " << stock << std::endl;
    return 0;
}