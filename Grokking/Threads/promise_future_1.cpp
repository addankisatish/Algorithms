// wait(): Block Without Consuming
// wait() blocks the calling thread until the shared state is ready 
// but does not extract the value. 
// Use it to know the result is available without reading it yet, 
// or when the value type is void and there's nothing to extract.

#include <iostream>
#include <future>
#include <thread>
#include <chrono>

int main() {
    std::promise<void> shippingLabelReady;
    std::future<void> labelFuture = shippingLabelReady.get_future();

    std::thread printer([p = std::move(shippingLabelReady)]() mutable {
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
        std::cout << "[worker] Shipping label printed" << std::endl;
        p.set_value();
    });

    labelFuture.wait();
    std::cout << "[main] Label is ready, moving to next step" << std::endl;

    printer.join();
    return 0;
}

// A std::future<void> is the right pattern when the producer only needs to signal completion
// (the label was printed, the cache was warmed, the transaction was committed) 
// and there's no value to hand back. 
// set_value() with no argument signals the void future.