// The producer thread computes a shipping cost and stores it. The main thread waits for the result.

#include <iostream>
#include <future>
#include <thread>
#include <chrono>

void computeShippingCost(std::promise<double> cost) {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    double total = 4.99 + 0.50 * 3;  // base + per-item charge
    cost.set_value(total);
}

int main() {
    std::promise<double> costPromise;
    std::future<double> costFuture = costPromise.get_future();

    std::thread worker(computeShippingCost, std::move(costPromise));

    std::cout << "Main thread waiting for shipping cost..." << std::endl;
    double cost = costFuture.get();
    std::cout << "Shipping cost: $" << cost << std::endl;

    worker.join();
    return 0;
}

// Three details are worth pointing out. 

// First, costPromise.get_future() is what links the two ends. 
// Call it once on the promise and hand the returned future to whoever will be waiting. 

// Second, the promise is moved into the worker thread because std::promise is move-only 
// (it owns the shared state and shouldn't be copied). 

// Third, costFuture.get() blocks the main thread until the worker calls set_value, 
// then returns the stored value. The blocking happens inside the standard library; 
// the wait loop isn't written by hand.

// Without the std::move, the build won't compile because std::promise has its copy constructor deleted. 
// The compiler error from g++ looks like use of deleted function 
// 'std::promise<double>::promise(const std::promise<double>&)'.