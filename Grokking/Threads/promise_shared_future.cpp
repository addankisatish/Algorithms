// A plain std::future can only be read once, and only one thread can hold it at a time. 
// When several threads need to read the same result, convert the future to a std::shared_future. 
// A shared_future is copyable, and every copy can call get() independently. 
// They all see the same value (or the same exception).

// The conversion is f.share(), which returns a shared_future and invalidates the original future. 
// Alternatively, a shared_future can be constructed directly from a promise.get_future() result 
// by passing the future to shared_future's constructor.

#include <iostream>
#include <future>
#include <thread>
#include <vector>
#include <string>

void lookupDiscount(std::promise<double> result, std::string code) {
    if (code == "SAVE10") {
        result.set_value(10.0);
    } else if (code == "SAVE20") {
        result.set_value(20.0);
    } else {
        result.set_value(0.0);
    }
}

void applyDiscount(std::shared_future<double> percentFuture,
                   const std::string& cartName) {
    double percent = percentFuture.get();
    std::cout << cartName << " discount: " << percent << "%" << std::endl;
}

int main() {
    std::promise<double> discountPromise;
    std::shared_future<double> shared = discountPromise.get_future().share();

    std::thread lookup(lookupDiscount, std::move(discountPromise), "SAVE10");

    std::thread t1(applyDiscount, shared, "Cart A");
    std::thread t2(applyDiscount, shared, "Cart B");
    std::thread t3(applyDiscount, shared, "Cart C");

    lookup.join();
    t1.join();
    t2.join();
    t3.join();
    return 0;
}

// The exact order of the three cart lines depends on the scheduler. 
// All three threads block on the same shared_future. 
// When the discount lookup finishes and set_value(10.0) fires, 
// all three wake and each one's get() returns 10.0.

// shared_future is passed by value to each thread, 
// because each thread needs its own copy of the handle. 
// Internally, the copies share a reference-counted pointer to the same shared state, 
// so there's no value duplication.

// shared_future is the right pick for one-to-many fan-out of a single result. 
// It adds a layer of reference counting on the shared state, 
// so with only one consumer, future is the cheaper choice. 
// Use shared_future only when there are actually multiple readers.

