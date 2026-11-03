#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

std::atomic<int> orderId{0};

void placeOrders(int count) {
    for (int i = 0; i < count; i++) {
        orderId++;  // atomic increment
    }
}

int main() {
    std::vector<std::thread> workers;
    for (int i = 0; i < 8; i++) {
        workers.emplace_back(placeOrders, 100000);
    }
    for (auto& t : workers) {
        t.join();
    }
    std::cout << "Final orderId: " << orderId.load() << std::endl;
    return 0;
}