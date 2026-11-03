#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
int stock = 0;

void buyer(int id, int wanted) {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [&]{ return stock >= wanted; });
    stock -= wanted;
    std::cout << "Buyer " << id << " bought " << wanted
              << " (stock now " << stock << ")" << std::endl;
}

void restock() {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    {
        std::lock_guard<std::mutex> lock(mtx);
        stock = 10;
        std::cout << "Restocked: stock = " << stock << std::endl;
    }
    cv.notify_all();
}

int main() {
    std::thread b1(buyer, 1, 3);
    std::thread b2(buyer, 2, 4);
    std::thread b3(buyer, 3, 2);
    std::thread r(restock);
    b1.join(); b2.join(); b3.join(); r.join();
    return 0;
}