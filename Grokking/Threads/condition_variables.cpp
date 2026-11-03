// std::condition_variable is the standard tool that lets a thread sleep until another thread wakes it, 
// atomically tied to a mutex so no notification is lost. 

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>

std::mutex mtx;
std::condition_variable cv;
bool orderReady = false;

void courier() {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, []{ return orderReady; });
    std::cout << "Courier: picking up the order" << std::endl;
}

void kitchen() {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    {
        std::lock_guard<std::mutex> lock(mtx);
        orderReady = true;
        std::cout << "Kitchen: order is ready" << std::endl;
    }
    cv.notify_one();
}

int main() {
    std::thread c(courier);
    std::thread k(kitchen);
    c.join();
    k.join();
    return 0;
}