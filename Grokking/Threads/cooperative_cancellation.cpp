#include <iostream>
#include <thread>
#include <chrono>

void runPriceUpdate(std::stop_token stoken, int productCount) {
    for (int i = 0; i < productCount; ++i) {
        if (stoken.stop_requested()) {
            std::cout << "Price update cancelled at product " << i << std::endl;
            return;
        }
        std::cout << "Updating price for product " << i << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    std::cout << "Price update completed all " << productCount << " products" << std::endl;
}

int main() {
    std::jthread priceJob(runPriceUpdate, 100);

    std::this_thread::sleep_for(std::chrono::milliseconds(150));
    std::cout << "Main: requesting stop" << std::endl;
    priceJob.request_stop();
    // jthread destructor will join automatically
    return 0;
}

// Updating price for product 0
// Updating price for product 1
// Updating price for product 2
// Main: requesting stop
// Price update cancelled at product 3

// A few details. 
// The lambda's first parameter is a std::stop_token. 
// The caller did not pass it; std::jthread recognized that the first parameter type is std::stop_token 
// and injected one automatically. 
// Then priceJob.request_stop() set the flag, the worker checked it on the next iteration, 
// and bailed out cleanly. When main returns, the std::jthread destructor calls join() 
// (which is now a near-instant operation because the thread already exited).

// This is "cooperative" cancellation because the thread chooses where and when to check. 
// When a worker is stuck inside a blocking read() system call, request_stop() will not unstick it. 
// The worker has to be designed to check the token at points where it is safe to abandon work.