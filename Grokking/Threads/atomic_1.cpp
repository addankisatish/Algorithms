#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

std::atomic<int> availableStock{50};

bool reserve(int quantity) {
    int current = availableStock.load();
    while (true) {
        if (current < quantity) {
            return false;  // not enough stock
        }
        int desired = current - quantity;
        if (availableStock.compare_exchange_weak(current, desired)) {
            return true;
        }
        // current was updated to the latest value by the CAS; loop and try again
    }
}

int main() {
    std::atomic<int> successCount{0};
    std::vector<std::thread> buyers;

    for (int i = 0; i < 30; i++) {
        buyers.emplace_back([&]() {
            if (reserve(2)) {
                successCount++;
            }
        });
    }
    for (auto& t : buyers) {
        t.join();
    }

    std::cout << "Successful reservations: " << successCount.load() << std::endl;
    std::cout << "Stock remaining: " << availableStock.load() << std::endl;
    return 0;
}