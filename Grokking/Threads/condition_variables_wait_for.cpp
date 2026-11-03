#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
bool paymentConfirmed = false;

void waitForPayment() {
    std::unique_lock<std::mutex> lock(mtx);
    bool ok = cv.wait_for(lock, std::chrono::milliseconds(300),
                          []{ return paymentConfirmed; });
    if (ok) {
        std::cout << "Order: payment confirmed, proceeding" << std::endl;
    } else {
        std::cout << "Order: payment timed out, cancelling" << std::endl;
    }
}

void paymentGateway() {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    {
        std::lock_guard<std::mutex> lock(mtx);
        paymentConfirmed = true;
    }
    cv.notify_one();
}

int main() {
    std::thread o(waitForPayment);
    std::thread p(paymentGateway);
    o.join();
    p.join();
    return 0;
}